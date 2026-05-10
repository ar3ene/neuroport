// MEMCxyzF.cpp: implementation of the CMEMCxyzF class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MEMCxyzF.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMEMCxyzF::CMEMCxyzF()
{
	this->m_fLX = 0;
	this->m_fLY = 0;
	this->m_fLZ = 0;

}

CMEMCxyzF::~CMEMCxyzF()
{

}

CMEMCxyzF& CMEMCxyzF::operator =(CMEMCxyzF &memc)
{
	this->m_fLX = memc.m_fLX;
	this->m_fLY = memc.m_fLY;
	this->m_fLZ = memc.m_fLZ;
	
	return *this;
}
