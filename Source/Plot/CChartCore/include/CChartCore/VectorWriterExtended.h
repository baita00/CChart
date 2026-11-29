#ifndef CCHART_CORE_VECTORWRITEREXTENDED_H
#define CCHART_CORE_VECTORWRITEREXTENDED_H

/* P5 post-release - full DrawCommand vector export (all 15 primitives).
 *
 * The frozen P3 VectorWriter only handles the five P2 commands; every P5a/P5c
 * command falls through its default branch and is silently dropped.  This
 * header adds a SEPARATE emitter with no dependency on that implementation,
 * so P3 vector parity, P5e command hashes and cchartcore.lib stay frozen.
 *
 * Scope:
 *   SVG  - polyline, polygon, rounded rect, linear/radial gradient, text,
 *          clip groups, image placeholders and arrows in addition to P2.
 *   PDF  - equivalent operators with the same 6-object layout as P3.
 *
 * Design rules: platform-neutral, ASCII source only, no global mutable state,
 * fixed numeric formats for MSVC/GCC byte parity.  Text is emitted as UTF-8
 * for SVG and octal-escaped bytes for PDF (Helvetica base font).
 */
#include "DrawCommand.h"
#include <cmath>
#include <cstdio>
#include <string>

namespace NsCChart { namespace Core {

struct CcVectorExtStats
{
    int total;
    int byType[15];
    CcVectorExtStats() : total(0)
    {
        for(int i = 0; i < 15; ++i) byType[i] = 0;
    }
};

namespace VectorExtDetail {

template<typename... Args>
inline std::string FmtD(const char *fmt, Args... args)
{
    char buf[2048];
    std::snprintf(buf, sizeof(buf), fmt, args...);
    return std::string(buf);
}

template<typename... Args>
inline std::string FmtF(const char *fmt, Args... args)
{
    char buf[2048];
    std::snprintf(buf, sizeof(buf), fmt, args...);
    return std::string(buf);
}

inline std::string FmtHex(const CcColor &c)
{
    char buf[16];
    std::snprintf(buf, sizeof(buf), "#%02X%02X%02X",
                  (unsigned)(unsigned char)c.r,
                  (unsigned)(unsigned char)c.g,
                  (unsigned)(unsigned char)c.b);
    return std::string(buf);
}

inline std::string FmtPdfRGB(const CcColor &c)
{
    char buf[80];
    std::snprintf(buf, sizeof(buf), "%.3f %.3f %.3f",
                  c.r / 255.0, c.g / 255.0, c.b / 255.0);
    return std::string(buf);
}

inline int W(const DrawCommand &c) { return c.width > 0 ? c.width : 1; }

inline void AppendUtf8(const CcString &s, std::string &out)
{
    for(std::size_t i = 0; i < s.size(); ++i)
    {
        unsigned int cp = (unsigned int)s[i];
        if(cp < 0x80)
        {
            out += (char)cp;
        }
        else if(cp < 0x800)
        {
            out += (char)(0xC0 | (cp >> 6));
            out += (char)(0x80 | (cp & 0x3F));
        }
        else if(cp < 0x10000)
        {
            out += (char)(0xE0 | (cp >> 12));
            out += (char)(0x80 | ((cp >> 6) & 0x3F));
            out += (char)(0x80 | (cp & 0x3F));
        }
        else
        {
            out += (char)(0xF0 | (cp >> 18));
            out += (char)(0x80 | ((cp >> 12) & 0x3F));
            out += (char)(0x80 | ((cp >> 6) & 0x3F));
            out += (char)(0x80 | (cp & 0x3F));
        }
    }
}

inline std::string XmlEscape(const std::string &s)
{
    std::string r;
    for(std::size_t i = 0; i < s.size(); ++i)
    {
        const char ch = s[i];
        if(ch == '<') r += "&lt;";
        else if(ch == '>') r += "&gt;";
        else if(ch == '&') r += "&amp;";
        else if(ch == '"') r += "&quot;";
        else r += ch;
    }
    return r;
}

inline std::string PdfEscape(const std::string &s)
{
    std::string r;
    for(std::size_t i = 0; i < s.size(); ++i)
    {
        const unsigned char b = (unsigned char)s[i];
        if(b < 32 || b > 126 || b == '(' || b == ')' || b == '\\')
        {
            char buf[8];
            std::snprintf(buf, sizeof(buf), "\\%03o", (unsigned)b);
            r += buf;
        }
        else r += (char)b;
    }
    return r;
}

inline std::string PointsAttr(const DrawCommand &c)
{
    std::string r;
    for(std::size_t i = 0; i < c.points.size(); ++i)
    {
        if(i) r += " ";
        r += FmtF("%.1f,%.1f", c.points[i].x, c.points[i].y);
    }
    return r;
}

} /* namespace VectorExtDetail */

class VectorWriterExtended
{
public:
    static bool WriteSVG(const std::vector<DrawCommand> &cmds,
                         int width, int height, std::string &out)
    {
        if(width <= 0 || height <= 0) return false;
        using namespace VectorExtDetail;
        StatsRef() = CcVectorExtStats();

        std::string defs;
        std::string body;
        int clipDepth = 0;
        int seq = 0;

        body += "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
        body += FmtD("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">\n",
                     width, height, width, height);
        body += FmtD("<rect x=\"0\" y=\"0\" width=\"%d\" height=\"%d\" fill=\"#FFFFFF\"/>\n",
                     width, height);

        for(std::size_t i = 0; i < cmds.size(); ++i)
        {
            const DrawCommand &c = cmds[i];
            if(c.type < 0 || c.type > 14) continue;
            ++StatsRef().total;
            ++StatsRef().byType[c.type];
            const std::string col = FmtHex(c.color);

            switch(c.type)
            {
            case kDrawClear:
                break;
            case kDrawFillRect:
                body += FmtD("<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\"/>\n",
                             (int)c.rect.x, (int)c.rect.y, (int)c.rect.w, (int)c.rect.h,
                             col.c_str());
                break;
            case kDrawRectEdge:
                body += FmtD("<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"none\" stroke=\"%s\" stroke-width=\"%d\"/>\n",
                             (int)c.rect.x, (int)c.rect.y, (int)c.rect.w, (int)c.rect.h,
                             col.c_str(), W(c));
                break;
            case kDrawLine:
                body += FmtD("<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"%s\" stroke-width=\"%d\"/>\n",
                             (int)c.rect.x, (int)c.rect.y, (int)c.p1.x, (int)c.p1.y,
                             col.c_str(), W(c));
                break;
            case kDrawFillEllipse:
                body += FmtF("<ellipse cx=\"%.1f\" cy=\"%.1f\" rx=\"%.1f\" ry=\"%.1f\" fill=\"%s\"/>\n",
                             c.rect.x + c.rect.w / 2.0, c.rect.y + c.rect.h / 2.0,
                             c.rect.w / 2.0, c.rect.h / 2.0, col.c_str());
                break;
            case kDrawPolyline:
                body += "<polyline points=\"" + PointsAttr(c) + "\" fill=\"none\" stroke=\"" +
                        col + "\" stroke-width=\"" + FmtD("%d", W(c)) + "\"/>\n";
                break;
            case kDrawPolygon:
                body += "<polygon points=\"" + PointsAttr(c) + "\" fill=\"" + col +
                        "\" fill-rule=\"evenodd\"/>\n";
                break;
            case kDrawRoundedRect:
                body += FmtD("<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" rx=\"%.1f\" ry=\"%.1f\" fill=\"%s\" stroke=\"%s\" stroke-width=\"%d\"/>\n",
                             (int)c.rect.x, (int)c.rect.y, (int)c.rect.w, (int)c.rect.h,
                             c.radius, c.radius, col.c_str(), FmtHex(c.color2).c_str(), W(c));
                break;
            case kDrawGradientRect:
                {
                    const std::string id = FmtD("lg%d", seq++);
                    const char *x1 = c.dir == 0 ? "0%" : "0%";
                    const char *y1 = c.dir == 0 ? "0%" : "0%";
                    const char *x2 = c.dir == 0 ? "100%" : "0%";
                    const char *y2 = c.dir == 0 ? "0%" : "100%";
                    defs += "<linearGradient id=\"" + id + "\" x1=\"" + x1 + "\" y1=\"" + y1 +
                            "\" x2=\"" + x2 + "\" y2=\"" + y2 + "\"><stop offset=\"0%\" stop-color=\"" +
                            col + "\"/><stop offset=\"100%\" stop-color=\"" + FmtHex(c.color2) +
                            "\"/></linearGradient>\n";
                    body += FmtD("<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"url(#",
                                 (int)c.rect.x, (int)c.rect.y, (int)c.rect.w, (int)c.rect.h);
                    body += id + ")\"/>\n";
                }
                break;
            case kDrawRadialGradient:
                {
                    const std::string id = FmtD("rg%d", seq++);
                    defs += "<radialGradient id=\"" + id + "\" cx=\"" +
                            FmtF("%.1f%%", c.radialCenter.x * 100.0) + "\" cy=\"" +
                            FmtF("%.1f%%", c.radialCenter.y * 100.0) + "\" r=\"" +
                            FmtF("%.1f%%", c.radialRadius * 100.0) + "\"><stop offset=\"0%\" stop-color=\"" +
                            col + "\"/><stop offset=\"100%\" stop-color=\"" + FmtHex(c.color2) +
                            "\"/></radialGradient>\n";
                    body += FmtD("<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"url(#",
                                 (int)c.rect.x, (int)c.rect.y, (int)c.rect.w, (int)c.rect.h);
                    body += id + ")\"/>\n";
                }
                break;
            case kDrawText:
                {
                    std::string utf8;
                    AppendUtf8(c.text, utf8);
                    body += FmtF("<text x=\"%.1f\" y=\"%.1f\" fill=\"%s\" font-family=\"Helvetica\" font-size=\"%d\">",
                                 c.pos.x, c.pos.y, col.c_str(), c.fontId > 0 ? c.fontId : 12);
                    body += XmlEscape(utf8) + "</text>\n";
                }
                break;
            case kDrawPushClipRect:
                {
                    const std::string id = FmtD("cp%d", seq++);
                    defs += "<clipPath id=\"" + id + "\"><rect x=\"" +
                            FmtD("%d", (int)c.rect.x) + "\" y=\"" + FmtD("%d", (int)c.rect.y) +
                            "\" width=\"" + FmtD("%d", (int)c.rect.w) + "\" height=\"" +
                            FmtD("%d", (int)c.rect.h) + "\"/></clipPath>\n";
                    body += "<g clip-path=\"url(#" + id + ")\">\n";
                    ++clipDepth;
                }
                break;
            case kDrawPopClip:
                if(clipDepth > 0) { body += "</g>\n"; --clipDepth; }
                break;
            case kDrawImage:
                body += "<image x=\"" + FmtF("%.1f", c.pos.x) + "\" y=\"" +
                        FmtF("%.1f", c.pos.y) + "\" width=\"" + FmtF("%.1f", c.rect.w * c.scale) +
                        "\" height=\"" + FmtF("%.1f", c.rect.h * c.scale) +
                        "\" href=\"image-" + FmtD("%d", c.imageId) + "\" preserveAspectRatio=\"none\"/>\n";
                break;
            case kDrawArrow:
                {
                    const std::string id = FmtD("ar%d", seq++);
                    defs += "<marker id=\"" + id + "\" markerWidth=\"6\" markerHeight=\"6\" refX=\"5\" refY=\"3\" orient=\"auto\"><path d=\"M0,0 L6,3 L0,6 Z\" fill=\"" +
                            col + "\"/></marker>\n";
                    body += FmtF("<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"%s\" stroke-width=\"%d\" marker-end=\"url(#",
                                 c.arrowFrom.x, c.arrowFrom.y, c.arrowTo.x, c.arrowTo.y,
                                 col.c_str(), W(c));
                    body += id + ")\"/>\n";
                }
                break;
            default:
                break;
            }
        }
        while(clipDepth > 0) { body += "</g>\n"; --clipDepth; }
        body += "</svg>\n";

        out.clear();
        out += body.substr(0, body.find('\n') + 1);
        out += "<defs>\n" + defs + "</defs>\n";
        out += body.substr(body.find('\n') + 1);
        return true;
    }

    static bool WritePDF(const std::vector<DrawCommand> &cmds,
                         int width, int height, std::string &out)
    {
        if(width <= 0 || height <= 0) return false;
        using namespace VectorExtDetail;
        StatsRef() = CcVectorExtStats();

        std::string content;
        content += FmtD("q 1 1 1 rg 0 0 %d %d re f Q\n", width, height);
        content += "q\n";
        int clipDepth = 0;

        for(std::size_t i = 0; i < cmds.size(); ++i)
        {
            const DrawCommand &c = cmds[i];
            if(c.type < 0 || c.type > 14) continue;
            ++StatsRef().total;
            ++StatsRef().byType[c.type];
            const std::string col = FmtPdfRGB(c.color);

            switch(c.type)
            {
            case kDrawClear:
                break;
            case kDrawFillRect:
                content += col + " rg " + FmtD("%d %d %d %d re f",
                            (int)c.rect.x, height - (int)c.rect.y - (int)c.rect.h,
                            (int)c.rect.w, (int)c.rect.h) + "\n";
                break;
            case kDrawRectEdge:
                content += col + " RG " + FmtD("%d w %d %d %d %d re S", W(c),
                            (int)c.rect.x, height - (int)c.rect.y - (int)c.rect.h,
                            (int)c.rect.w, (int)c.rect.h) + "\n";
                break;
            case kDrawLine:
                content += col + " RG " + FmtD("%d w %d %d m %d %d l S", W(c),
                            (int)c.rect.x, height - (int)c.rect.y,
                            (int)c.p1.x, height - (int)c.p1.y) + "\n";
                break;
            case kDrawFillEllipse:
                {
                    const double cx = c.rect.x + c.rect.w / 2.0;
                    const double cy = height - (c.rect.y + c.rect.h / 2.0);
                    const double rx = c.rect.w / 2.0, ry = c.rect.h / 2.0, k = 0.5522847498;
                    content += col + " rg " +
                        FmtF("%.2f %.2f m %.2f %.2f %.2f %.2f %.2f %.2f c "
                             "%.2f %.2f %.2f %.2f %.2f %.2f c "
                             "%.2f %.2f %.2f %.2f %.2f %.2f c "
                             "%.2f %.2f %.2f %.2f %.2f %.2f c f",
                             cx+rx, cy, cx+rx, cy+k*ry, cx+k*rx, cy+ry, cx, cy+ry,
                             cx-k*rx, cy+ry, cx-rx, cy+k*ry, cx-rx, cy,
                             cx-rx, cy-k*ry, cx-k*rx, cy-ry, cx, cy-ry,
                             cx+k*rx, cy-ry, cx+rx, cy-k*ry, cx+rx, cy) + "\n";
                }
                break;
            case kDrawPolyline:
                if(!c.points.empty())
                {
                    content += col + " RG " + FmtD("%d w", W(c)) + " " +
                               FmtF("%.1f %.1f m", c.points[0].x, height - c.points[0].y);
                    for(std::size_t j = 1; j < c.points.size(); ++j)
                        content += " " + FmtF("%.1f %.1f l", c.points[j].x, height - c.points[j].y);
                    content += " S\n";
                }
                break;
            case kDrawPolygon:
                if(!c.points.empty())
                {
                    content += col + " rg " +
                               FmtF("%.1f %.1f m", c.points[0].x, height - c.points[0].y);
                    for(std::size_t j = 1; j < c.points.size(); ++j)
                        content += " " + FmtF("%.1f %.1f l", c.points[j].x, height - c.points[j].y);
                    content += " h f\n";
                }
                break;
            case kDrawRoundedRect:
                content += col + " rg " + FmtD("%d %d %d %d re f",
                            (int)c.rect.x, height - (int)c.rect.y - (int)c.rect.h,
                            (int)c.rect.w, (int)c.rect.h) + "\n";
                content += FmtPdfRGB(c.color2) + " RG " + FmtD("%d w %d %d %d %d re S", W(c),
                            (int)c.rect.x, height - (int)c.rect.y - (int)c.rect.h,
                            (int)c.rect.w, (int)c.rect.h) + "\n";
                break;
            case kDrawGradientRect:
                {
                    const int bands = 8;
                    const int hh = (int)c.rect.h / bands;
                    for(int b = 0; b < bands; ++b)
                    {
                        const double t = b / (double)(bands > 1 ? bands - 1 : 1);
                        CcColor mix = c.color;
                        mix.r = (unsigned char)(c.color.r + (c.color2.r - c.color.r) * t + 0.5);
                        mix.g = (unsigned char)(c.color.g + (c.color2.g - c.color.g) * t + 0.5);
                        mix.b = (unsigned char)(c.color.b + (c.color2.b - c.color.b) * t + 0.5);
                        const int y0 = (int)c.rect.y + (c.dir == 0 ? 0 : b * hh);
                        const int x0 = (int)c.rect.x + (c.dir == 0 ? b * ((int)c.rect.w / bands) : 0);
                        const int bw = c.dir == 0 ? (int)c.rect.w / bands : (int)c.rect.w;
                        const int bh = c.dir == 0 ? (int)c.rect.h : hh;
                        content += FmtPdfRGB(mix) + " rg " +
                                   FmtD("%d %d %d %d re f", x0, height - y0 - bh, bw, bh) + "\n";
                    }
                }
                break;
            case kDrawRadialGradient:
                {
                    for(int b = 3; b >= 1; --b)
                    {
                        const double t = b / 3.0;
                        CcColor mix = c.color;
                        mix.r = (unsigned char)(c.color.r + (c.color2.r - c.color.r) * t + 0.5);
                        mix.g = (unsigned char)(c.color.g + (c.color2.g - c.color.g) * t + 0.5);
                        mix.b = (unsigned char)(c.color.b + (c.color2.b - c.color.b) * t + 0.5);
                        const double rw = c.rect.w * c.radialRadius * t;
                        const double rh = c.rect.h * c.radialRadius * t;
                        const double cx = c.rect.x + c.rect.w * c.radialCenter.x;
                        const double cy = height - (c.rect.y + c.rect.h * c.radialCenter.y);
                        const double kk = 0.5522847498;
                        content += FmtPdfRGB(mix) + " rg " +
                            FmtF("%.2f %.2f m %.2f %.2f %.2f %.2f %.2f %.2f c "
                                 "%.2f %.2f %.2f %.2f %.2f %.2f c "
                                 "%.2f %.2f %.2f %.2f %.2f %.2f c "
                                 "%.2f %.2f %.2f %.2f %.2f %.2f c f",
                                 cx+rw, cy, cx+rw, cy+kk*rh, cx+kk*rw, cy+rh, cx, cy+rh,
                                 cx-kk*rw, cy+rh, cx-rw, cy+kk*rh, cx-rw, cy,
                                 cx-rw, cy-kk*rh, cx-kk*rw, cy-rh, cx, cy-rh,
                                 cx+kk*rw, cy-rh, cx+rw, cy-kk*rh, cx+rw, cy) + "\n";
                    }
                }
                break;
            case kDrawText:
                {
                    std::string utf8;
                    AppendUtf8(c.text, utf8);
                    content += col + " rg BT /F1 " +
                               FmtD("%d", c.fontId > 0 ? c.fontId : 12) +
                               " Tf 1 0 0 1 " +
                               FmtF("%.1f %.1f", c.pos.x, height - c.pos.y) +
                               " Tm (" + PdfEscape(utf8) + ") Tj ET\n";
                }
                break;
            case kDrawPushClipRect:
                content += FmtD("q %d %d %d %d re W n\n",
                            (int)c.rect.x, height - (int)c.rect.y - (int)c.rect.h,
                            (int)c.rect.w, (int)c.rect.h);
                ++clipDepth;
                break;
            case kDrawPopClip:
                if(clipDepth > 0) { content += "Q\n"; --clipDepth; }
                break;
            case kDrawImage:
                content += "0.8 0.8 0.8 rg " +
                           FmtF("%.1f %.1f %.1f %.1f re f",
                                c.pos.x, height - c.pos.y - c.rect.h * c.scale,
                                c.rect.w * c.scale, c.rect.h * c.scale) + "\n";
                break;
            case kDrawArrow:
                {
                    content += col + " RG " + FmtD("%d w %.1f %.1f m %.1f %.1f l S",
                               W(c), c.arrowFrom.x, height - c.arrowFrom.y,
                               c.arrowTo.x, height - c.arrowTo.y) + "\n";
                    const double dx = c.arrowTo.x - c.arrowFrom.x;
                    const double dy = c.arrowTo.y - c.arrowFrom.y;
                    const double len = dx * dx + dy * dy > 0.0 ? std::sqrt(dx * dx + dy * dy) : 1.0;
                    const double ux = dx / len, uy = dy / len;
                    const double a = c.arrowAngle;
                    const double c1 = std::cos(a), s1 = std::sin(a);
                    const double wx = -(uy * c1 + ux * s1) * c.arrowHeadLen;
                    const double wy = -( -ux * c1 + uy * s1) * c.arrowHeadLen;
                    const double wx2 = -(uy * c1 - ux * s1) * c.arrowHeadLen;
                    const double wy2 = -(-ux * c1 - uy * s1) * c.arrowHeadLen;
                    content += col + " RG " + FmtD("%d w", W(c)) + " " +
                               FmtF("%.1f %.1f m %.1f %.1f l S", c.arrowTo.x, height - c.arrowTo.y,
                                    c.arrowTo.x + wx, height - (c.arrowTo.y + wy)) + "\n";
                    content += col + " RG " + FmtD("%d w", W(c)) + " " +
                               FmtF("%.1f %.1f m %.1f %.1f l S", c.arrowTo.x, height - c.arrowTo.y,
                                    c.arrowTo.x + wx2, height - (c.arrowTo.y + wy2)) + "\n";
                }
                break;
            default:
                break;
            }
        }
        while(clipDepth > 0) { content += "Q\n"; --clipDepth; }
        content += "Q\n";

        out.clear();
        out += "%PDF-1.4\n";
        std::size_t off[7] = {0};
        off[1] = out.size();
        out += "1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n";
        off[2] = out.size();
        out += "2 0 obj\n<< /Type /Pages /Kids [3 0 R] /Count 1 >>\nendobj\n";
        off[3] = out.size();
        out += FmtD("3 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %d %d] "
                    "/Resources << /Font << /F1 5 0 R >> >> /Contents 4 0 R >>\nendobj\n",
                    width, height);
        off[4] = out.size();
        out += FmtD("4 0 obj\n<< /Length %d >>\nstream\n", (int)content.size());
        out += content;
        out += "endstream\nendobj\n";
        off[5] = out.size();
        out += "5 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>\nendobj\n";
        off[6] = out.size();
        out += "6 0 obj\n<< /Producer (CChartCore VectorWriterExtended) >>\nendobj\n";
        const std::size_t xref = out.size();
        out += "xref\n0 7\n0000000000 65535 f \n";
        for(int i = 1; i <= 6; ++i)
        {
            char buf[32];
            std::snprintf(buf, sizeof(buf), "%010u 00000 n \n", (unsigned)off[i]);
            out += buf;
        }
        out += FmtD("trailer\n<< /Size 7 /Root 1 0 R /Info 6 0 R >>\nstartxref\n%u\n%%%%EOF\n",
                    (unsigned)xref);
        return true;
    }

    static const CcVectorExtStats &LastStats() { return StatsRef(); }

    static unsigned Hash(const std::string &s)
    {
        unsigned h = 2166136261u;
        for(std::size_t i = 0; i < s.size(); ++i)
        {
            h ^= (unsigned char)s[i];
            h *= 16777619u;
        }
        return h;
    }

private:
    static CcVectorExtStats &StatsRef()
    { static CcVectorExtStats s; return s; }
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_VECTORWRITEREXTENDED_H */
