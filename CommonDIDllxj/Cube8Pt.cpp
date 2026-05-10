// Cube8Pt.cpp: implementation of the CCube8Pt class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Cube8Pt.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CCube8Pt::CCube8Pt()
{
	this->reset();
}

CCube8Pt::~CCube8Pt()
{

}

int CCube8Pt::reset()
{
	this->m_x1 = 0;
	this->m_x2 = 0;
	this->m_y1 = 0;
	this->m_y2 = 0;
	this->m_z1 = 0;
	this->m_z2 = 0;
	return true;
}
