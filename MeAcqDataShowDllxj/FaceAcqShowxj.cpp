#include "stdafx.h"
#include "FaceAcqShowxj.h"
#include "DlgAcqShowSetting.h"
#include "DlgImpedanceShow.h"
CFaceAcqShowxj::CFaceAcqShowxj()
	: m_pDlgImpedanceTopograph(NULL)
{
	this->m_pDlgAcqShowSetting = NULL;

}


CFaceAcqShowxj::~CFaceAcqShowxj()
{
	if (this->m_pDlgAcqShowSetting) {
		delete this->m_pDlgAcqShowSetting;
		this->m_pDlgAcqShowSetting = NULL;
	}

	if (this->m_pDlgImpedanceTopograph) {
		delete this->m_pDlgImpedanceTopograph;
		this->m_pDlgImpedanceTopograph = NULL;
	}

}

int CFaceAcqShowxj::showDlgAcqShowSetting(CMeAcqDataxj* pMegData, CAcqDrawxj* pAcqDraw, CWnd* pView)
{
	//show the dialoge;
	CDlgAcqShowSetting *pSPmt;
	if (!this->m_pDlgAcqShowSetting) {
		pSPmt = new CDlgAcqShowSetting();
		pSPmt->Create(IDD_ACQ_SHOW_PARAMETERS);
		this->m_pDlgAcqShowSetting = pSPmt;
	} else {
		pSPmt = (CDlgAcqShowSetting *)this->m_pDlgAcqShowSetting;
	}
	pSPmt->m_pMegDrawxj = pAcqDraw;
	pSPmt->m_pMegData = pMegData;
	pSPmt->m_pView = pView;
	pSPmt->updateMEGData();
	pSPmt->ShowWindow(SW_SHOWNORMAL);
	pSPmt->data2dlg();

	return true;
}

int CFaceAcqShowxj::showDlgImpedanceTopograph(CMeAcqDataxj* pMegData, CMeAcqTrialxj* pTrial, CDialog* pDlgDeve, CWnd* pView)
{
	//show the dialoge;
	CDlgImpedanceShow *pSPmt;
	if (!this->m_pDlgImpedanceTopograph) {
		pSPmt = new CDlgImpedanceShow();
 		pSPmt->Create(IDD_EEG_IMPEDANCE_TOPOGRAPH);
		this->m_pDlgImpedanceTopograph = pSPmt;
	} else {
		pSPmt = (CDlgImpedanceShow *)this->m_pDlgImpedanceTopograph;
	}
	pSPmt->m_staticImpedanceMap.setMegData(pMegData, pTrial);
	pSPmt->m_staticImpedanceMap.m_pDlgDevice = pDlgDeve;
	pSPmt->m_staticImpedanceMap.m_pViewer = pView;
	pSPmt->ShowWindow(SW_SHOWNORMAL);
	if (pSPmt->m_bFirstShow) {
		pSPmt->data2dlg();	
		pSPmt->OnBnClickedBtnCntmapReset();
		pSPmt->m_bFirstShow = false;
	}
	pSPmt->SetForegroundWindow();

	return true;
}
