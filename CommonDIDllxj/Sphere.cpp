// Sphere.cpp: implementation of the CSphere class.
//
//////////////////////////////////////////////////////////////////////


#include "stdafx.h"
#include "Sphere.h"
#include <math.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSphere::CSphere()
: m_bShow(TRUE)
{
	this->m_XYZR[0] = 0;
	this->m_XYZR[1] = 0;
	this->m_XYZR[2] = 0;
	this->m_XYZR[3] = 0;
	this->m_sName = _T("Sphere");
	this->m_nID = 0;
}

CSphere::~CSphere()
{

}

int CSphere::zeroSphere()
{
	this->m_XYZR[0] = 0;
	this->m_XYZR[1] = 0;
	this->m_XYZR[2] = 0;
	this->m_XYZR[3] = 0;
	return true;
}

int CSphere::setSphere(double x, double y, double z, double r)
{
	this->m_XYZR[0] = x;
	this->m_XYZR[1] = y;
	this->m_XYZR[2] = z;
	this->m_XYZR[3] = r;

	return true;
}

double CSphere::getNormal(void)
{
	return  sqrt(m_XYZR[0]*m_XYZR[0]+m_XYZR[1]*m_XYZR[1]+m_XYZR[2]*m_XYZR[2]);
}

int CSphere::traceValue(void)
{
	TRACE(_T("sphere:%f %f %f %f \n"),m_XYZR[0],m_XYZR[1], m_XYZR[2],m_XYZR[3]);
	return true;
}

int CSphere::addXYZR(double x, double y, double z, double r)
{
	this->m_XYZR[0] += x;
	this->m_XYZR[1] += y;
	this->m_XYZR[2] += z;
	this->m_XYZR[3] += r;

	return true;
}
