// MegMarkerxj.cpp: implementation of the CMarkerDataxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MarkerDataxj.h"
#include "QuickSortMkClTrg.h"

CMarkerDataxj::CMarkerDataxj()
{
	this->m_color = 0x00FF00FF;
	this->m_sName = "Mark1";
 }

CMarkerDataxj::~CMarkerDataxj()
{

}

CMarkerDataxj& CMarkerDataxj::operator =(const CMarkerDataxj &trigParm)
{
	this->cleanMarkedPts();

	this->m_uMainClass =  trigParm.m_uMainClass ;// group in the class;
	this->m_uSubType =  trigParm.m_uSubType ;
	this->m_nValue =  trigParm.m_nValue ;      //the value of the triger or mark;
	this->m_nRawValue =  trigParm.m_nRawValue ;   //it is usually changed;
	this->m_nValueRange =  trigParm.m_nValueRange ; //trigger differential range;

	this->m_nTotalTrlRead = trigParm.m_nTotalTrlRead;

	this->m_sName =  trigParm.m_sName ;
	this->m_sComment =  trigParm.m_sComment ;
	this->m_color =  trigParm.m_color ;
	this->m_sPolarity =  trigParm.m_sPolarity ;
	this->m_sSource =  trigParm.m_sSource ;
	this->m_sThreshold =  trigParm.m_sThreshold ;
	this->m_sRawName =  trigParm.m_sRawName ;
	this->m_bEditable =  trigParm.m_bEditable ;
	this->m_bSetTrigNameVlum =  trigParm.m_bSetTrigNameVlum ;
	this->m_nListID =  trigParm.m_nListID ; //index in the list;

	this->m_dWorkSampleRate = trigParm.m_dWorkSampleRate;
 	
	this->m_nPrePts =  trigParm.m_nPrePts ;
	this->m_nPrePtsRange =  trigParm.m_nPrePtsRange ;
	this->m_nPostPts =  trigParm.m_nPostPts ;
	this->m_nPostPtsRange =  trigParm.m_nPostPtsRange ;//

	this->m_nCrntMk = trigParm.m_nCrntMk;

	INT_PTR  nTotal =  trigParm.m_aMk.GetSize();//getTotalTrgMrkPts() ;
	for(INT_PTR tm=0; tm < nTotal; tm++){
		MarkTrigClass* pOld = (MarkTrigClass* )trigParm.m_aMk.GetAt(tm);
		if(!pOld) continue;
		MarkTrigClass* pTM = new MarkTrigClass();
		if(!pTM){
			::AfxMessageBox(_T("Is Memory enough?!"));
			return *this;
		}
		*pTM =  (*pOld);
		this-m_aMk.Add(pTM);
	} 

	//backup
 	this->m_nBKPrePts =  trigParm.m_nBKPrePts ;
	this->m_nBKPrePtsRange =  trigParm.m_nBKPrePtsRange ;
	this->m_nBKPostPts =  trigParm.m_nBKPostPts ;
	this->m_nBKPostPtsRange =  trigParm.m_nBKPostPtsRange ;//

	nTotal =  trigParm.m_aBkMk.GetSize();//getTotalTrgMrkPts() ;
	for(INT_PTR tm=0; tm < nTotal; tm++){
		MarkTrigClass* pOld = (MarkTrigClass* )trigParm.m_aBkMk.GetAt(tm);
		if(!pOld) continue;
		MarkTrigClass* pTM = new MarkTrigClass();
		if(!pTM){
			::AfxMessageBox(_T("Is Memory enough?!"));
			return *this;
		}
		*pTM =  (*pOld);
		this-m_aBkMk.Add(pTM);
	} 

	return *this;

}

__int64 CMarkerDataxj::getAiPatternMatchRange(int nMode, double& dMin, double& dMax)
{
	dMin = dMax = 0;
	__int64  nTotal = m_aMk.GetSize(); 
	if (nTotal <= 0) return false;
 
	BOOL bFirst = true;
	for (__int64 tm = 1; tm < nTotal; tm++){
		MarkTrigClass* pOld = (MarkTrigClass*)m_aMk.GetAt(tm);
		if (!pOld) continue;

		if (bFirst){
			switch (nMode){
			case AI_PATTERN_MATCH_Rr:
				dMin = dMax = pOld->dRr;
				break;
			case AI_PATTERN_MATCH_Mag:
				dMin = dMax = pOld->dMag;
				break;
			case AI_PATTERN_MATCH_Dev:
				dMin = dMax = pOld->dDeviat;
			default:
				dMin = dMax = pOld->dR;
			}
			bFirst = false;
		} else{
			switch (nMode){
			case AI_PATTERN_MATCH_Rr:
				if (pOld->dRr < dMin) dMin = pOld->dRr;
				if (pOld->dRr > dMax) dMax = pOld->dRr;
				break;
			case AI_PATTERN_MATCH_Mag:
				if (pOld->dMag < dMin) dMin = pOld->dMag;
				if (pOld->dMag > dMax) dMax = pOld->dMag;
				break;
			case AI_PATTERN_MATCH_Dev:
				if (pOld->dDeviat < dMin) dMin = pOld->dDeviat;
				if (pOld->dDeviat > dMax) dMax = pOld->dDeviat;
			default:
				if (pOld->dR < dMin) dMin = pOld->dR;
				if (pOld->dR > dMax) dMax = pOld->dR;
			}
		}
	}

	return nTotal;
}


MarkTrigClass* CMarkerDataxj::findSmallMk(int nMode, double dValue)
{
 	__int64  nTotal = m_aMk.GetSize();
	if (nTotal <= 0) return NULL;

	MarkTrigClass*  pMin=NULL;

	BOOL bFirst = true;
	for (__int64 tm = 1; tm < nTotal; tm++) {
		MarkTrigClass* pOld = (MarkTrigClass*)m_aMk.GetAt(tm);
		if (!pOld) continue;

	 
			switch (nMode) {
				case AI_PATTERN_MATCH_Rr:
					if (pOld->dRr < dValue) {
						if (pMin) {
							if (pOld->dRr < pMin->dRr) {
								pMin = pOld;
							}
						} else {
							pMin = pOld;
						}
					}
					break;
				case AI_PATTERN_MATCH_Mag:
					if (pOld->dMag < dValue) {
						if (pMin) {
							if (pOld->dMag < pMin->dMag) {
								pMin = pOld;
							}
						} else {
							pMin = pOld;
						}
					}
					break;
				case AI_PATTERN_MATCH_Dev:
					if (pOld->dDeviat < dValue) {
						if (pMin) {
							if (pOld->dDeviat < pMin->dDeviat) {
								pMin = pOld;
							}
						} else {
							pMin = pOld;
						}
					}
					break;
				default:
					if (pOld->dR < dValue) {
						if (pMin) {
							if (pOld->dR < pMin->dR) {
								pMin = pOld;
							}
						} else {
							pMin = pOld;
						}
					}
			}
	}

	return pMin;
}


int CMarkerDataxj::sort(int nSrtKey)
{
	CQuickSortMkClTrg st;
	st.sort(this, nSrtKey);

	return true;
}
