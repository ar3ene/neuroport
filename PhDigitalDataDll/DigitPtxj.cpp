#include "stdafx.h"
#include "digitptxj.h"

CDigitPtxj::CDigitPtxj(void)
{
}

CDigitPtxj::~CDigitPtxj(void)
{
}

int CDigitPtxj::serialize(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << this->m_bShow;
		ar << this->m_sLabel;
	}else{
		ar >> this->m_bShow;
		ar >> this->m_sLabel;
	}
	//
	this->m_RxxFloatSet.serialize(ar);
	this->m_ptARaw.serialize(ar);
	this->m_ptA.serialize(ar);

	return true;
}

CDigitPtxj& CDigitPtxj::operator =(CDigitPtxj& digitPtxj)
{
	this->m_bShow = digitPtxj.m_bShow;
	this->m_color = digitPtxj.m_color;
	this->m_nListID = digitPtxj.m_nListID;
	//
	this->m_ptA = digitPtxj.m_ptA;

	this->m_ptARaw = digitPtxj.m_ptARaw;

	this->m_RxxFloatSet = digitPtxj.m_RxxFloatSet;

	this->m_sLabel = this->m_sLabel;

	return *this;
}
