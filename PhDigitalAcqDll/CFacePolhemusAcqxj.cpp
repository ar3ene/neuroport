// CFacePolhemusAcqxj.cpp : implementation file
//

#include "pch.h"
#include "CFacePolhemusAcqxj.h"
#include "CDlgAcqPolhemusStd.h"
#include "CDlgAcqPolhemusPro.h"	// Added by ClassView

CFacePolhemusAcqxj::CFacePolhemusAcqxj()
{
	this->m_pDlgPhUsbFastrak = NULL;
	this->m_pDlgDigitDataAcquirePolhemus = NULL;

}

CFacePolhemusAcqxj::~CFacePolhemusAcqxj()
{
	if (this->m_pDlgDigitDataAcquirePolhemus) {
		delete this->m_pDlgDigitDataAcquirePolhemus;
		this->m_pDlgDigitDataAcquirePolhemus = NULL;
	}
	if (this->m_pDlgPhUsbFastrak) {
		delete this->m_pDlgPhUsbFastrak;
		this->m_pDlgPhUsbFastrak = NULL;
	}
}


CDialog* CFacePolhemusAcqxj::showDlgAcqPolhemusStd(CDigitTrackFacexj* pDtf, CWnd* pView, int (*updtCbk)(float x, float y, float z))
{

	if (this->m_pDlgDigitDataAcquirePolhemus) {
		delete this->m_pDlgDigitDataAcquirePolhemus;
		this->m_pDlgDigitDataAcquirePolhemus = NULL;
	}
	ASSERT(pDtf);
	m_pDtf = pDtf;
	m_nPhUsbFstrk = true;

	//check if there is record(s)
	if (!m_pDtf->m_ptrADigitDataxj.IsEmpty()) {
		if (IDYES == ::AfxMessageBox(_T("Would you   like to make a new DigitTrack record?"), MB_YESNO)) {
			if (m_pDtf->addNewDigitTrackRecords() < 0) return NULL;
		}
	}
	//Make sure this at least one data container;
	CDigitDataxj* pDD = m_pDtf->getCurrentDataset(-1, true);
	if (!pDD) return NULL;
	//if (!this->m_pPhUsb2Fstrk) {
	//	this->m_pPhUsb2Fstrk = new CAdcPhUsbComxj();
	//	ASSERT(this->m_pPhUsb2Fstrk);
	//}
	//this->m_pPhUsb2Fstrk->m_pDigitDataxj = pDD;

	//
	CDlgAcqPolhemusStd* pDDAP = NULL;
	if (NULL == this->m_pDlgPhUsbFastrak) {
		pDDAP = new CDlgAcqPolhemusStd();
		pDDAP->Create(IDD_ACQUIRE_POLHEMUS_STD);
		this->m_pDlgPhUsbFastrak = pDDAP;
		pDD->m_nDigitStage = DIGIT_STAGE_OPENPH;
	} else {
		pDDAP = (CDlgAcqPolhemusStd*)this->m_pDlgPhUsbFastrak;
	}
	ASSERT(pDDAP);
	CUsbComPhFastRakxj* pFstrk = pDDAP->checkInitPh(true);
	if (pFstrk) {
		pFstrk->m_pDlgParent = pDDAP;
		pFstrk->m_pEdtOutput = &pDDAP->m_editMsgOutput;
		pFstrk->m_pDigitDataxj = pDD;
	}
	//m_pPhUsb2Fstrk->m_pDlgAcqParent = pDDAP;
	//m_pPhUsb2Fstrk->m_pEdtOutput = &pDDAP->m_editMsgOutput;

	//pDDAP->m_pAdcPhFstrk = m_pPhUsb2Fstrk;
	pDDAP->m_pDigitTrackFace = pDtf;
	pDDAP->m_pDigitDataxj = pDD;
	pDDAP->m_updtCbk = updtCbk;
	pDD->m_pWnd3DView = pView;
	pDDAP->ShowWindow(SW_SHOWNORMAL);
	pDDAP->enableAllButtons(true);
	pDDAP->timerSetEvent();

	return pDDAP;
}


CDialog* CFacePolhemusAcqxj::showDlgAcqPolhemusPro(CDigitTrackFacexj* pDtf, CWnd* pView, int (*updtCbk)(float x, float y, float z))
{
	if (this->m_pDlgPhUsbFastrak) {
		delete this->m_pDlgPhUsbFastrak;
		this->m_pDlgPhUsbFastrak = NULL;
	}
	ASSERT(pDtf);
	m_pDtf = pDtf;

	m_nPhUsbFstrk = false;
	//check if there is record(s)
	if (!pDtf->m_ptrADigitDataxj.IsEmpty()) {
		if (IDYES == ::AfxMessageBox(_T("Would you like to make a new DigitTrack record?"), MB_YESNO)) {
			if (pDtf->addNewDigitTrackRecords() < 0) return NULL;
		}
	}
	//Make sure this at least one data container;
	CDigitDataxj* pDD = pDtf->getCurrentDataset(-1, true);
	if (!pDD) return NULL;
	if (!this->m_pDigitalTrackADCxj) {
		this->m_pDigitalTrackADCxj = new CAdcPhComxj();
		ASSERT(this->m_pDigitalTrackADCxj);
	}
	this->m_pDigitalTrackADCxj->m_pDigitDataxj = pDD;

	//
	CDlgAcqPolhemusPro* pDDAP = NULL;
	if (NULL == this->m_pDlgDigitDataAcquirePolhemus) {
		pDDAP = new CDlgAcqPolhemusPro();
		pDDAP->Create(IDD_ACQUIRE_POLHEMUS_PRO);
		this->m_pDlgDigitDataAcquirePolhemus = pDDAP;
		pDD->m_nDigitStage = DIGIT_STAGE_OPENPH;
	} else {
		pDDAP = (CDlgAcqPolhemusPro*)this->m_pDlgDigitDataAcquirePolhemus;
	}
	ASSERT(pDDAP);
	pDDAP->m_pDigitTrackFace9File = pDtf;
	pDDAP->m_pDigitTrackADCxj = m_pDigitalTrackADCxj;
	pDDAP->m_pDigitData9File = pDD;
	pDDAP->m_updtCbk = updtCbk;
	pDD->m_pWnd3DView = pView;
	pDDAP->ShowWindow(SW_SHOWNORMAL);
	pDDAP->enableAllButtons(true);
	return pDDAP;
}

int CFacePolhemusAcqxj::get3MainDigitTraceToolbars(CWnd** ppWnd3A)
{
	ASSERT(m_pDtf);
	if (!m_pDtf->m_pDlgDigitDataTransform) return false;
	if (!m_pDtf->m_pDlgDigitCoordinate) return false;
	if (m_nPhUsbFstrk) {
		if (!m_pDlgPhUsbFastrak) return false;
		ppWnd3A[0] = m_pDlgPhUsbFastrak;
		ppWnd3A[1] = m_pDtf->m_pDlgDigitDataTransform;
		ppWnd3A[2] = m_pDtf->m_pDlgDigitCoordinate;
	} else {
		if (!this->m_pDlgDigitDataAcquirePolhemus) return false;
		ppWnd3A[0] = this->m_pDlgDigitDataAcquirePolhemus;
		ppWnd3A[1] = m_pDtf->m_pDlgDigitDataTransform;
		ppWnd3A[2] = m_pDtf->m_pDlgDigitCoordinate;

	}
 
	return true;
}

int CFacePolhemusAcqxj::setCurntDigiTrackRecord2AllDlg(void)
{
	ASSERT(m_pDtf);

	CDigitDataxj* pDD = m_pDtf->getCurrentDataset(-1, true);
	if (!pDD) return NULL;
	m_pDtf->setCurntDigiTrackRecord2AllDlg();
	if (m_pDlgDigitDataAcquirePolhemus) {
		CDlgAcqPolhemusPro* pDDT = (CDlgAcqPolhemusPro*)this->m_pDlgDigitDataAcquirePolhemus;
		if (pDDT) {
			if (this->m_pDigitalTrackADCxj) {
				this->m_pDigitalTrackADCxj->m_pDigitDataxj = pDD;
			}
			pDDT->m_pDigitData9File = pDD;
		}
	}

	return true;
	//if (m_pDtf->m_pDlgDigitCoordinate) {
	//	CDlgDigitCoordinate* pDDC = (CDlgDigitCoordinate*)m_pDlgDigitCoordinate;;
	//	if (pDDC) {
	//		pDDC->m_pDigitData9File = pDD;
	//	}
	//}

	//if (m_pDlgDigitDisplayOption) {
	//	CDlgDigitDisplayOption* pDDO = (CDlgDigitDisplayOption*)this->m_pDlgDigitDisplayOption;
	//	if (pDDO) {
	//		pDDO->m_pDigitDataGL = pDD;
	//	}
	//}

	//if (m_pDlgDigitData2DViewer) {
	//	CDlgDigitData2DVeiwer* pD2DO = (CDlgDigitData2DVeiwer*)this->m_pDlgDigitData2DViewer;
	//	if (pD2DO) {
	//		pD2DO->m_pDigit9File = pDD;
	//	}
	//}
	//if (m_pDlgDigitDataTransform) {
	//	CDlgDigitDataTransform* pDDT = (CDlgDigitDataTransform*)this->m_pDlgDigitDataTransform;
	//	if (pDDT) {
	//		pDDT->m_pDigitData9File = pDD;
	//	}
	//}

}

CDialog* CFacePolhemusAcqxj::showDlgAcqPolhemusAct(int bPhUsbFstrk)
{
	if (-1 == bPhUsbFstrk) {
		bPhUsbFstrk = m_nPhUsbFstrk;
	}
	if (bPhUsbFstrk) {
		return m_pDlgPhUsbFastrak;
	} else {
		return this->m_pDlgDigitDataAcquirePolhemus;
	}
}


int CFacePolhemusAcqxj::getSnsPosition(double* pdXyzOrn6)
{
	CDlgAcqPolhemusPro* pDDAP = NULL;
	if (NULL == this->m_pDlgDigitDataAcquirePolhemus) {
		return false;
	} else {
		pDDAP = (CDlgAcqPolhemusPro*)this->m_pDlgDigitDataAcquirePolhemus;
	}
	if (!pDDAP) return false;


	return true;
}
