#pragma once
#include <math.h>

class AFX_EXT_CLASS CSphere  
{
public:
	CSphere();
	virtual ~CSphere();

public:
	double m_XYZR[4];//	x,y, z and radium;
	BOOL m_bShow;
	int  m_nID;
	CString m_sName;
public:
	int setSphere(double x, double y, double z, double r);
	int zeroSphere();
	double getNormal(void);
	int traceValue(void);
	int addXYZR(double x, double y, double z, double r);
};
//// Sphere.h: interface for the CSphere class.
////
////////////////////////////////////////////////////////////////////////
//
//#if !defined(AFX_SPHERE_H__61E05FFF_AD8D_46A0_B121_CA70BA611857__INCLUDED_)
//#define AFX_SPHERE_H__61E05FFF_AD8D_46A0_B121_CA70BA611857__INCLUDED_
//
//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000
//
//#endif // !defined(AFX_SPHERE_H__61E05FFF_AD8D_46A0_B121_CA70BA611857__INCLUDED_)
//	//double m_XYZR[0];
//	//double m_XYZR[1];
//	//double m_XYZR[2];
//	//double m_XYZR[3];//radium;