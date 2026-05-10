// CFaceNdiPhAcqxj.cpp : implementation file
//

#include "pch.h"
#include "CFaceNdiPhAcqxj.h"
#include "DlgDigitDataAcquirePolhemus.h"

// CFaceNdiPhAcqxj

CFaceNdiPhAcqxj::CFaceNdiPhAcqxj()
{
}

CFaceNdiPhAcqxj::~CFaceNdiPhAcqxj()
{
}

CDialog* CFaceNdiPhAcqxj::showDigitDataAcquireDlg(CDigitTrackFacexj* pDtf, CWnd* pView, int (*updtCbk)(float x, float y, float z))
{
	ASSERT(pDtf);
	m_pDtf = pDtf;
	//check if there is record(s)
	if (!m_pDtf->m_ptrADigitDataxj.IsEmpty()) {
		if (IDYES == ::AfxMessageBox(_T("Would you   like to make a new DigitTrack record?"), MB_YESNO)) {
			if (m_pDtf->addNewDigitTrackRecords() < 0) return NULL;
		}
	}
	//Make sure this at least one data container;
	CDigitDataxj* pDD = m_pDtf->getCurrentDataset(-1, true);
	if (!pDD) return NULL;
	if (!this->m_pDigitalTrackADCxj) {
		this->m_pDigitalTrackADCxj = new CDigitTrackADCxj();
		ASSERT(this->m_pDigitalTrackADCxj);
	}
	this->m_pDigitalTrackADCxj->m_pDigitDataxj = pDD;

	//
	CDlgDigitDataAcquirePolhemus* pDDAP = NULL;
	if (NULL == this->m_pDlgDigitDataAcquirePolhemus) {
		pDDAP = new CDlgDigitDataAcquirePolhemus();
		pDDAP->Create(IDD_DIGITDATA_ACQUIRE);
		this->m_pDlgDigitDataAcquirePolhemus = pDDAP;
		pDD->m_nDigitStage = DIGIT_STAGE_OPENPH;
	} else {
		pDDAP = (CDlgDigitDataAcquirePolhemus*)this->m_pDlgDigitDataAcquirePolhemus;
	}
	ASSERT(pDDAP);
	pDDAP->m_pDigitTrackFace9File = m_pDtf;
	pDDAP->m_pDigitTrackADCxj = m_pDigitalTrackADCxj;
	pDDAP->m_pDigitData9File = pDD;
	pDDAP->m_updtCbk = updtCbk;
	pDD->m_pWnd3DView = pView;
	pDDAP->ShowWindow(SW_SHOWNORMAL);
	pDDAP->enableAllButtons(true);

	return pDDAP;
}

int CFaceNdiPhAcqxj::get3MainDigitTraceToolbars(CWnd** ppWnd3A)
{
	ASSERT(m_pDtf);

	if (!this->m_pDlgDigitDataAcquirePolhemus) return false;
	if (!m_pDtf->m_pDlgDigitDataTransform) return false;
	if (!m_pDtf->m_pDlgDigitCoordinate) return false;
	ppWnd3A[0] = this->m_pDlgDigitDataAcquirePolhemus;
	ppWnd3A[1] = m_pDtf->m_pDlgDigitDataTransform;
	ppWnd3A[2] = m_pDtf->m_pDlgDigitCoordinate;

	return true;
}


int CFaceNdiPhAcqxj::setCurntDigiTrackRecord2AllDlg(void)
{
	ASSERT(m_pDtf);

	CDigitDataxj* pDD = m_pDtf->getCurrentDataset(-1, true);
	if (!pDD) return NULL;
	m_pDtf->setCurntDigiTrackRecord2AllDlg();
 
	if (m_pDlgDigitDataAcquirePolhemus) {
		CDlgDigitDataAcquirePolhemus* pDDT = (CDlgDigitDataAcquirePolhemus*)this->m_pDlgDigitDataAcquirePolhemus;
		if (pDDT) {
			if (this->m_pDigitalTrackADCxj) {
				this->m_pDigitalTrackADCxj->m_pDigitDataxj = pDD;
			}
			pDDT->m_pDigitData9File = pDD;
		}
	}

	return true;
}
CDialog* CFaceNdiPhAcqxj::getDlgDigitDataAcquirePolhemus(void)
{
	return this->m_pDlgDigitDataAcquirePolhemus;
}

int CFaceNdiPhAcqxj::getSnsPosition(double* pdXyzOrn6)
{
	CDlgDigitDataAcquirePolhemus* pDDAP = NULL;
	if (NULL == this->m_pDlgDigitDataAcquirePolhemus) {
		return false;
	} else {
		pDDAP = (CDlgDigitDataAcquirePolhemus*)this->m_pDlgDigitDataAcquirePolhemus;
	}
	if (!pDDAP) return false;


	return true;
}