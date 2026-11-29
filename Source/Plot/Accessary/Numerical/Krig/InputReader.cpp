// InputReader.cpp: implementation of the InputReader class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "InputReader.h"
#include <fstream>
#include <sstream>
using namespace std;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

void InputReader::Read(string filename) throw()
{
	ifstream in(filename.c_str());
	if(!in) {
		::AfxMessageBox(_T("Failed to open..."));
		return;
	}

	m_vecPoints.clear();
	string line;
	while(getline(in, line)) {	/* [FIX G-13] no eof() probe / phantom last row */
		double x=0, y=0, z=0;	/* [FIX G-13] initialized per line */
		istringstream iss(line);
		if(!(iss >> x >> y >> z))continue;	/* [FIX G-13] skip malformed lines */
		m_vecPoints.push_back(Point3D(x, y, z));
	}
}

void InputReader::Dump(ostream& os) const throw()
{
	for(int i=0; i<m_vecPoints.size(); i++)
		os << m_vecPoints[i].x << "\t" << m_vecPoints[i].y << "\t" << m_vecPoints[i].z << endl;
}