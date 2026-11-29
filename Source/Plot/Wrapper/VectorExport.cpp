/*============================================================================*/
/*  VectorExport.cpp - internal EMF recorder + SVG/PDF emitter                 */
/*  Zero third-party dependencies. GBK-safe (ASCII only in this file).         */
/*============================================================================*/
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS 1
#endif
#include "VectorExport.h"
#include <tchar.h>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <string>

namespace NsCChart
{
    static int g_veRecords = 0;
    static int g_veBitmaps = 0;

    int  VERecordCount() { return g_veRecords; }
    int  VEBitmapCount() { return g_veBitmaps; }
    void VEResetCounters() { g_veRecords = 0; g_veBitmaps = 0; }

    /* ---------------- EMF record stream model ---------------- */

    struct VESeg
    {
        int x1, y1, x2, y2;
    };
    struct VERec
    {
        int type;             /* 0=line 1=poly 2=rect 3=ellipse 4=text 5=bitmap */
        std::vector<VESeg> segs;   /* line/poly points chained as segments      */
        int x, y, w, h;       /* rect/ellipse bounds or bitmap box             */
        unsigned int color;   /* COLORREF (0x00BBGGRR)                         */
        std::wstring text;
        int fontHeight;
    };

    struct VEColorTok
    {
        unsigned int handle;
        unsigned int color;
    };

    static void VEParse(const std::vector<BYTE> &buf, std::vector<VERec> &out)
    {
        const BYTE *p = buf.data();
        const BYTE *end = p + buf.size();
        unsigned int penColor = 0x00000000;    /* black */
        unsigned int brColor  = 0x00FFFFFF;    /* white */
        unsigned int txColor  = 0x00000000;
        int curFontH = 12;
        std::vector<VEColorTok> pens, brushes;

        while(p + (long)sizeof(ENHMETARECORD) <= end)
        {
            const ENHMETARECORD *r = (const ENHMETARECORD *)p;
            DWORD sz = r->nSize;
            if(sz < 8 || p + sz > end) break;
            const DWORD *d = r->dParm;

            switch(r->iType)
            {
            case EMR_SETTEXTCOLOR:
                txColor = d[0];
                break;
            case EMR_CREATEPEN:
            {
                /* EMRCREATEPEN: d0=ihPen d1=style d2=width.x d3=width.y d4=color */
                VEColorTok t; t.handle = d[0]; t.color = d[4]; pens.push_back(t);
                break;
            }
            case EMR_CREATEBRUSHINDIRECT:
            {
                VEColorTok t; t.handle = d[0]; t.color = d[2]; brushes.push_back(t);
                break;
            }
            case EMR_SELECTOBJECT:
            {
                unsigned int h = d[0];
                for(size_t i = 0; i < pens.size(); ++i)
                    if(pens[i].handle == h) { penColor = pens[i].color; break; }
                for(size_t i = 0; i < brushes.size(); ++i)
                    if(brushes[i].handle == h) { brColor = brushes[i].color; break; }
                break;
            }
            case EMR_MOVETOEX:
            {
                VERec rec; rec.type = 0; rec.color = penColor;
                VESeg s = { (int)d[0], (int)d[1], (int)d[0], (int)d[1] };
                rec.segs.push_back(s); out.push_back(rec);
                break;
            }
            case EMR_LINETO:
            {
                VERec rec; rec.type = 0; rec.color = penColor;
                VESeg s = { (int)d[0], (int)d[1], (int)d[0], (int)d[1] };
                rec.segs.push_back(s); out.push_back(rec);
                break;
            }
            case EMR_POLYLINE:
            case EMR_POLYLINE16:
            {
                int n = (int)d[4];
                if(n > 0 && n < 100000)
                {
                    VERec rec; rec.type = 1; rec.color = penColor;
                    int px = 0, py = 0, prevx = 0, prevy = 0;
                    for(int i = 0; i < n; ++i)
                    {
                        int cx, cy;
                        if(r->iType == EMR_POLYLINE) { cx = (int)d[5+i*2]; cy = (int)d[6+i*2]; }
                        else
                        {
                            DWORD v = d[5+i];
                            cx = (short)(v & 0xFFFF); cy = (short)((v >> 16) & 0xFFFF);
                        }
                        if(i > 0)
                        {
                            VESeg s = { prevx, prevy, cx, cy };
                            rec.segs.push_back(s);
                        }
                        px = cx; py = cy; prevx = cx; prevy = cy;
                    }
                    (void)px; (void)py;
                    if(!rec.segs.empty()) out.push_back(rec);
                }
                break;
            }
            case EMR_RECTANGLE:
            {
                VERec rec; rec.type = 2; rec.color = brColor;
                rec.x = (int)d[0]; rec.y = (int)d[1];
                rec.w = (int)d[2] - (int)d[0]; rec.h = (int)d[3] - (int)d[1];
                rec.segs.push_back(VESeg()); /* reserve: outline uses penColor via g */
                out.push_back(rec);
                break;
            }
            case EMR_ELLIPSE:
            {
                VERec rec; rec.type = 3; rec.color = brColor;
                rec.x = (int)d[0]; rec.y = (int)d[1];
                rec.w = (int)d[2] - (int)d[0]; rec.h = (int)d[3] - (int)d[1];
                out.push_back(rec);
                break;
            }
            case EMR_EXTTEXTOUTW:
            {
                /* EMREXTTEXTOUTW: emr(8) + rclBounds(16) + iGraphicsMode(4)
                   + exScale(4) + eyScale(4) + EMRTEXT at +36:
                   ptlReference(+36,+40), nChars(+44), offString(+48). */
                if(sz >= 52)
                {
                    int nChars = (int)*(const DWORD *)(p + 44);
                    DWORD offString = *(const DWORD *)(p + 48);
                    if(nChars > 0 && nChars < 4096 && offString >= 36 &&
                       offString + (DWORD)nChars*2 <= sz)
                    {
                        VERec rec; rec.type = 4; rec.color = txColor;
                        rec.x = (int)*(const LONG *)(p + 36);
                        rec.y = (int)*(const LONG *)(p + 40);
                        /* [VE-F1] use the record's rendered text height when present.
                           EMR_EXTTEXTOUTW.rclBounds: top=p+12, bottom=p+20 (LONG). */
                        int boxH = (int)*(const LONG *)(p + 20) - (int)*(const LONG *)(p + 12);
                        rec.fontHeight = (boxH >= 6 && boxH <= 200) ? boxH : curFontH;
                        const wchar_t *s = (const wchar_t *)(p + offString);
                        rec.text.assign(s, (size_t)nChars);
                        out.push_back(rec);
                    }
                }
                break;
            }
            case EMR_BITBLT:
            case EMR_STRETCHBLT:
            case EMR_STRETCHDIBITS:
            {
                VERec rec; rec.type = 5; rec.color = 0;
                rec.x = (int)d[0]; rec.y = (int)d[1];
                rec.w = (int)d[2] - (int)d[0]; rec.h = (int)d[3] - (int)d[1];
                out.push_back(rec);
                break;
            }
            default:
                break;
            }
            p += sz;
        }
    }

    static void VEColorHex(unsigned int c, char *out9)
    {
        int r = c & 0xFF, g = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF;
        std::snprintf(out9, 9, "#%02X%02X%02X", r, g, b);
    }

    static std::string VEWideToUtf8(const std::wstring &w)
    {
        std::string s;
        for(size_t i = 0; i < w.size(); ++i)
        {
            unsigned int cp = (unsigned int)w[i];
            if(cp < 0x80) s.push_back((char)cp);
            else if(cp < 0x800)
            {
                s.push_back((char)(0xC0 | (cp >> 6)));
                s.push_back((char)(0x80 | (cp & 0x3F)));
            }
            else
            {
                s.push_back((char)(0xE0 | (cp >> 12)));
                s.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
                s.push_back((char)(0x80 | (cp & 0x3F)));
            }
        }
        return s;
    }

    static std::string VEXmlEscape(const std::string &s)
    {
        std::string o;
        for(size_t i = 0; i < s.size(); ++i)
        {
            char c = s[i];
            if(c == '<') o += "&lt;";
            else if(c == '>') o += "&gt;";
            else if(c == '&') o += "&amp;";
            else o.push_back(c);
        }
        return o;
    }

    /* ---------------- EMF capture ---------------- */

    static bool VECapture(int width, int height, VEDrawFn draw, void *user,
                          std::vector<VERec> &out, int &bitmapCount)
    {
        HDC scr = GetDC(0);
        if(!scr) return false;
        RECT rect = { 0, 0, width, height };
        HDC emf = CreateEnhMetaFile(scr, 0, &rect, 0);
        ReleaseDC(0, scr);
        if(!emf) return false;

        bool ok = draw ? draw(emf, rect, user) : false;
        HENHMETAFILE h = CloseEnhMetaFile(emf);
        if(!ok || !h) { if(h) DeleteEnhMetaFile(h); return false; }

        UINT n = GetEnhMetaFileBits(h, 0, 0);
        std::vector<BYTE> buf(n ? n : 1);
        if(n) GetEnhMetaFileBits(h, n, buf.data());
        DeleteEnhMetaFile(h);

        VEParse(buf, out);
        bitmapCount = 0;
        for(size_t i = 0; i < out.size(); ++i) if(out[i].type == 5) ++bitmapCount;
        g_veRecords = (int)out.size();
        g_veBitmaps = bitmapCount;
        return true;
    }

    /* ---------------- SVG emitter ---------------- */

    static bool VEEmitSVG(TCHAR *fileName, int width, int height,
                          const std::vector<VERec> &recs)
    {
        FILE *f = _tfopen(fileName, _T("wb"));
        if(!f) return false;
        fprintf(f, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
        fprintf(f, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">\n",
                width, height, width, height);
        fprintf(f, "<rect x=\"0\" y=\"0\" width=\"%d\" height=\"%d\" fill=\"#FFFFFF\"/>\n", width, height);
        for(size_t i = 0; i < recs.size(); ++i)
        {
            const VERec &r = recs[i];
            char col[16]; VEColorHex(r.color, col);
            if(r.type == 0)
            {
                for(size_t k = 0; k < r.segs.size(); ++k)
                    fprintf(f, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"%s\" stroke-width=\"1\"/>\n",
                            r.segs[k].x1, r.segs[k].y1, r.segs[k].x2, r.segs[k].y2, col);
            }
            else if(r.type == 1)
            {
                for(size_t k = 0; k < r.segs.size(); ++k)
                    fprintf(f, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"%s\" stroke-width=\"1\"/>\n",
                            r.segs[k].x1, r.segs[k].y1, r.segs[k].x2, r.segs[k].y2, col);
            }
            else if(r.type == 2)
                fprintf(f, "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\" stroke=\"none\"/>\n",
                        r.x, r.y, r.w, r.h, col);
            else if(r.type == 3)
            {
                int cx = r.x + r.w/2, cy = r.y + r.h/2;
                fprintf(f, "<ellipse cx=\"%d\" cy=\"%d\" rx=\"%d\" ry=\"%d\" fill=\"%s\" stroke=\"none\"/>\n",
                        cx, cy, r.w/2, r.h/2, col);
            }
            else if(r.type == 4)
            {
                std::string u8 = VEXmlEscape(VEWideToUtf8(r.text));
                fprintf(f, "<text x=\"%d\" y=\"%d\" font-size=\"%d\" fill=\"%s\">%s</text>\n",
                        r.x, r.y, r.fontHeight, col, u8.c_str());
            }
            /* type 5 bitmap: skipped - background fills are already white */
        }
        fprintf(f, "</svg>\n");
        fclose(f);
        return true;
    }

    /* ---------------- PDF emitter ---------------- */

    static std::string VEPdfEsc(const std::string &s)
    {
        std::string o;
        for(size_t i = 0; i < s.size(); ++i)
        {
            char c = s[i];
            if(c == '\\' || c == '(' || c == ')') o.push_back('\\');
            o.push_back(c);
        }
        return o;
    }

    static bool VEEmitPDF(TCHAR *fileName, int width, int height,
                          const std::vector<VERec> &recs)
    {
        FILE *f = _tfopen(fileName, _T("wb"));
        if(!f) return false;
        std::string content;
        char line[256];
        /* White background + coordinate flip (EMF top-left -> PDF bottom-left). */
        std::snprintf(line, sizeof(line), "q 1 1 1 rg 0 0 %d %d re f Q\n", width, height);
        content += line;
        content += "q\n";
        for(size_t i = 0; i < recs.size(); ++i)
        {
            const VERec &r = recs[i];
            int R = r.color & 0xFF, G = (r.color >> 8) & 0xFF, B = (r.color >> 16) & 0xFF;
            double rr = R/255.0, gg = G/255.0, bb = B/255.0;
            if(r.type == 0 || r.type == 1)
            {
                for(size_t k = 0; k < r.segs.size(); ++k)
                {
                    std::snprintf(line, sizeof(line),
                        "%.3f %.3f %.3f RG 0.6 w %d %d m %d %d l S\n",
                        rr, gg, bb, r.segs[k].x1, height - r.segs[k].y1,
                        r.segs[k].x2, height - r.segs[k].y2);
                    content += line;
                }
            }
            else if(r.type == 2)
            {
                std::snprintf(line, sizeof(line),
                    "%.3f %.3f %.3f rg %d %d %d %d re f\n",
                    rr, gg, bb, r.x, height - r.y - r.h, r.w, r.h);
                content += line;
            }
            else if(r.type == 3)
            {
                /* ellipse approximated with 4 bezier arcs */
                double cx = r.x + r.w/2.0, cy = height - (r.y + r.h/2.0);
                double rx = r.w/2.0, ry = r.h/2.0, k = 0.5522847498;
                std::snprintf(line, sizeof(line),
                    "%.3f %.3f %.3f rg %.2f %.2f m %.2f %.2f %.2f %.2f %.2f %.2f c "
                    "%.2f %.2f %.2f %.2f %.2f %.2f c %.2f %.2f %.2f %.2f %.2f %.2f c "
                    "%.2f %.2f %.2f %.2f %.2f %.2f c f\n",
                    rr, gg, bb, cx+rx, cy, cx+rx, cy+k*ry, cx+k*rx, cy+ry, cx, cy+ry,
                    cx-k*rx, cy+ry, cx-rx, cy+k*ry, cx-rx, cy,
                    cx-rx, cy-k*ry, cx-k*rx, cy-ry, cx, cy-ry,
                    cx+k*rx, cy-ry, cx+rx, cy-k*ry, cx+rx, cy);
                content += line;
            }
            else if(r.type == 4)
            {
                std::string u8 = VEPdfEsc(VEWideToUtf8(r.text));
                std::snprintf(line, sizeof(line),
                    "BT /F1 %d Tf %.3f %.3f %.3f rg %d %d Td (%s) Tj ET\n",
                    r.fontHeight, rr, gg, bb, r.x, height - r.y - r.fontHeight, u8.c_str());
                content += line;
            }
        }
        content += "Q\n";

        /* minimal one-page PDF with base-14 Helvetica */
        std::string pdf;
        char buf[512];
        pdf += "%PDF-1.4\n";
        size_t off[7] = {0};
        off[1] = pdf.size();
        pdf += "1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n";
        off[2] = pdf.size();
        pdf += "2 0 obj\n<< /Type /Pages /Kids [3 0 R] /Count 1 >>\nendobj\n";
        off[3] = pdf.size();
        std::snprintf(buf, sizeof(buf),
            "3 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %d %d] "
            "/Resources << /Font << /F1 5 0 R >> >> /Contents 4 0 R >>\nendobj\n",
            width, height);
        pdf += buf;
        off[4] = pdf.size();
        std::snprintf(buf, sizeof(buf), "4 0 obj\n<< /Length %d >>\nstream\n", (int)content.size());
        pdf += buf; pdf += content; pdf += "endstream\nendobj\n";
        off[5] = pdf.size();
        pdf += "5 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica /Encoding /WinAnsiEncoding >>\nendobj\n";
        off[6] = pdf.size();
        std::snprintf(buf, sizeof(buf),
            "6 0 obj\n<< /Producer (CChart VectorExport) /CreationDate (D:20261120000000Z) >>\nendobj\n");
        pdf += buf;
        size_t xref = pdf.size();
        std::snprintf(buf, sizeof(buf), "xref\n0 7\n0000000000 65535 f \n");
        pdf += buf;
        for(int i = 1; i <= 6; ++i)
        {
            std::snprintf(buf, sizeof(buf), "%010d 00000 n \n", (int)off[i]);
            pdf += buf;
        }
        std::snprintf(buf, sizeof(buf),
            "trailer\n<< /Size 7 /Root 1 0 R /Info 6 0 R >>\nstartxref\n%d\n%%%%EOF\n", (int)xref);
        pdf += buf;
        fwrite(pdf.data(), 1, pdf.size(), f);
        fclose(f);
        return true;
    }

    /* ---------------- public internal API ---------------- */

    bool VEWriteSVG(TCHAR *fileName, int width, int height, VEDrawFn draw, void *user)
    {
        std::vector<VERec> recs; int bm = 0;
        if(!VECapture(width, height, draw, user, recs, bm)) return false;
        return VEEmitSVG(fileName, width, height, recs);
    }

    bool VEWritePDF(TCHAR *fileName, int width, int height, VEDrawFn draw, void *user)
    {
        std::vector<VERec> recs; int bm = 0;
        if(!VECapture(width, height, draw, user, recs, bm)) return false;
        return VEEmitPDF(fileName, width, height, recs);
    }
}
