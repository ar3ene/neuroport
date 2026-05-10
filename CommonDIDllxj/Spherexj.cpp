// Spherexj.cpp: implementation of the CSpherexj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Spherexj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSpherexj::CSpherexj()
{

}

CSpherexj::~CSpherexj()
{

}


CSpherexj& CSpherexj::operator =(const CSpherexj &s)
{
	this->m_XYZR[3] = s.m_XYZR[3];
	this->m_XYZR[0] = s.m_XYZR[0];
	this->m_XYZR[1] = s.m_XYZR[1];
	this->m_XYZR[2] = s.m_XYZR[2];
	this->m_sName = s.m_sName;
	this->m_bShow = s.m_bShow;

	return *this;
}
 
int CSpherexj::isSame0001(CSpherexj* pSpherexj)
{
	if(!pSpherexj) return false;
	double epison = 1.0e-16;
	if(fabs(pSpherexj->m_XYZR[0] - m_XYZR[0]) > epison) return false;
	if(fabs(pSpherexj->m_XYZR[1] - m_XYZR[1]) > epison) return false;
	if(fabs(pSpherexj->m_XYZR[2] - m_XYZR[2]) > epison) return false;

	return true;
}
