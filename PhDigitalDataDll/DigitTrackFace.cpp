#include "stdafx.h"
#include "digittrackface.h"



CDigitTrackFace::CDigitTrackFace(void)
: m_nCurntDataset(-1)
, m_bGenerallShow(false)
{
}

CDigitTrackFace::~CDigitTrackFace(void)
{
	this->cleanAllData();
}

int CDigitTrackFace::cleanAllData(void)
{
	int nTotal = this->m_ptrADigitDataxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CDigitDataxj* pDD = (CDigitDataxj* )this->m_ptrADigitDataxj.GetAt(i);
		if(pDD){
			delete pDD;
			pDD = NULL;
		}
	}
	this->m_ptrADigitDataxj.RemoveAll();
	this->m_nCurntDataset = -1;
	return true;
}

CDigitDataxj* CDigitTrackFace::getCurrentDataset(int i, bool bEmptyInit)
{

	int nTotal = 0;
	if(!this->m_ptrADigitDataxj.IsEmpty()){
		nTotal = this->m_ptrADigitDataxj.GetSize();
	}
	if(nTotal <= 0){
		if(bEmptyInit){
			CDigitDataxj* pDD = new CDigitDataxj();
			if(!pDD){
				::AfxMessageBox(_T("Not enough memory!"));
				return NULL;
			}
			pDD->m_sDate = pDD->getDateTime();
			pDD->m_sOperator = pDD->getComputerUserName();
			pDD->m_sNotes.Format(_T("DigTrack%d"),nTotal+1);
			this->m_ptrADigitDataxj.Add(pDD);
			this->m_nCurntDataset = 0;
			return pDD;
		}else{
			return NULL;
		}
	}else{
		if(-1 == i){
			i = this->m_nCurntDataset;
		}
		if(i < 0) i = 0;
		if(i >= nTotal) i = nTotal-1;
		CDigitDataxj* pDD = (CDigitDataxj* )this->m_ptrADigitDataxj.GetAt(i);

		ASSERT(pDD);
		return pDD;
	}
}

double CDigitTrackFace::getDigitDataMaxRange(bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			return pDD->getDigitDataMaxRange();
		}
	}

	return 1;
}

int CDigitTrackFace::addNewDigitTrackRecords(void)
{
	CDigitDataxj* pDD = new CDigitDataxj();
	if(!pDD){
		::AfxMessageBox(_T("Not enough memory!"));
		return -1;
	}
	pDD->m_sDate = pDD->getDateTime();
	pDD->m_sOperator = pDD->getComputerUserName();
	pDD->m_sNotes.Format(_T("DigTrack%d"),m_ptrADigitDataxj.GetSize()+1);

	this->m_ptrADigitDataxj.Add(pDD);
	this->m_nCurntDataset = this->m_ptrADigitDataxj.GetUpperBound();

	return this->m_nCurntDataset;
}

int CDigitTrackFace::setAllDigitDataSetOffLine(void)
{
	int nTotal = 0;
	if(!this->m_ptrADigitDataxj.IsEmpty()){
		nTotal = this->m_ptrADigitDataxj.GetSize();
	}
	for(int i=0; i < nTotal; i++){
		CDigitDataxj* pDD = (CDigitDataxj* )this->m_ptrADigitDataxj.GetAt(i);
		if(pDD){
			pDD->m_bReadingData = false;
		}
	}
	return nTotal;
}

int CDigitTrackFace::deleteDigitTrackRecords(void)
{
	if(this->m_ptrADigitDataxj.IsEmpty()) return false;

	CDigitDataxj* pDD = (CDigitDataxj* )this->m_ptrADigitDataxj.GetAt(this->m_nCurntDataset);
	if(pDD){
		if(pDD->m_bReadingData){
			::AfxMessageBox(_T("This dataset is under recording, please stop it first!"));
			return false;
		}else{
			delete pDD;
			pDD = NULL;
			this->m_ptrADigitDataxj.RemoveAt(this->m_nCurntDataset);
		}
	}

	return true;
}

int CDigitTrackFace::getTotalDigitTrackRecords(void)
{
	if(this->m_ptrADigitDataxj.IsEmpty()) return 0;
	return this->m_ptrADigitDataxj.GetSize();
}
