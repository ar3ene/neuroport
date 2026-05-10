// Transformxj.cpp: implementation of the CTransformxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Transformxj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CTransformxj::CTransformxj()
{
	this->m_bFlipX2Y = false;
	this->m_bFlipX2Z = false;
	this->m_bFlipY2Z = false;
	this->m_bReverseX = false;
	this->m_bReverseY = false;
	this->m_bReverseZ = false;
}

CTransformxj::~CTransformxj()
{

}

int CTransformxj::reset(BOOL bSet)
{
	this->m_bFlipX2Y = bSet;
	this->m_bFlipX2Z = bSet;
	this->m_bFlipY2Z = bSet;
	this->m_bReverseX = bSet;
	this->m_bReverseY = bSet;
	this->m_bReverseZ = bSet;

	return true;
}
