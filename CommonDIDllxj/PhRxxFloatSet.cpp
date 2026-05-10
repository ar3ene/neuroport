// PhRxxFloatSet.cpp: implementation of the CPhRxxFloatSet class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "PhRxxFloatSet.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CPhRxxFloatSet::CPhRxxFloatSet()
{

	this->m_Rstylus.m_nRxID = 1;
	this->m_Rfixed.m_nRxID  = 2;

}

CPhRxxFloatSet::~CPhRxxFloatSet()
{

}

CPhRxxFloatSet& CPhRxxFloatSet::operator =(CPhRxxFloatSet &ph)
{
	this->m_Rfixed = ph.m_Rfixed;
	this->m_Rstylus = ph.m_Rstylus;

	return *this;
}

int CPhRxxFloatSet::serialize(CArchive& ar)
{
	if(ar.IsStoring()){

	}else{

	}
	//
	this->m_Rfixed.serialize(ar);
	this->m_Rstylus.serialize(ar);

	return true;
}

int CPhRxxFloatSet::zeroPts(void)
{
	this->m_Rfixed.zeroPt();
	this->m_Rstylus.zeroPt();
	return 0;
}
