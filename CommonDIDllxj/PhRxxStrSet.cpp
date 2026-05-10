// PhRxxStrSet.cpp: implementation of the CPhRxxStrSet class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "PhRxxStrSet.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CPhRxxStrSet::CPhRxxStrSet()
{
	this->m_strFixed.Empty();
	this->m_strStylus.Empty();

}

CPhRxxStrSet::~CPhRxxStrSet()
{

}

CPhRxxStrSet& CPhRxxStrSet::operator =(CPhRxxStrSet &strset)
{
	this->m_strFixed = strset.m_strFixed;
	this->m_strStylus = strset.m_strStylus;
	
	return *this;
}

int CPhRxxStrSet::emptyStr()
{
	this->m_strFixed.Empty();
	this->m_strStylus.Empty();

	return true;
}
