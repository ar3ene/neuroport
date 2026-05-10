#include "stdafx.h"
#include "QuSpinDriverxj.h"
#include "DlgSetupQuSpinMagsns.h"

CQuSpinDriverxj::CQuSpinDriverxj()
	: m_DlgSetupQuSpinMag(NULL)
{
}


CQuSpinDriverxj::~CQuSpinDriverxj()
{
	cleanDevice();
	if (m_DlgSetupQuSpinMag) {
		delete m_DlgSetupQuSpinMag;
		m_DlgSetupQuSpinMag = NULL;
	}
}


int CQuSpinDriverxj::showDlgQuspinSetting(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData)
{
	//show the dialoge;
	CDlgSetupQuSpinMagsns *pSPmt;
	if (!this->m_DlgSetupQuSpinMag) {
		pSPmt = new CDlgSetupQuSpinMagsns();
		pSPmt->Create(IDD_DLG_QUSPIN_MEG_SETUP);
		this->m_DlgSetupQuSpinMag = pSPmt;
	} else {
		pSPmt = (CDlgSetupQuSpinMagsns *)this->m_DlgSetupQuSpinMag;
	}
	pSPmt->m_pQuSpinDriver = this;
	pSPmt->m_listMagsns.m_pQspnDriver = this;
	pSPmt->ShowWindow(SW_SHOWNORMAL);
	pSPmt->data2dlg();
	pSPmt->m_listMagsns.updateListSrPortItem();


	return true;

}


int CQuSpinDriverxj::setCombSamplingRate(CComboBox& cmbSr)
{
	cmbSr.ResetContent();
	if (m_pDeviceQuspin) {
		switch (m_pDeviceQuspin->m_uDeviceType) {
			case HDWR_COM_QUSPIN_MAGSNS:
				cmbSr.AddString(_T("200 Hz"));
				cmbSr.SetCurSel(0);//only one;
				break;
			default:
				cmbSr.AddString(_T("? Hz"));
		}
	} else {
		cmbSr.AddString(_T("No Device"));
	}
	cmbSr.SetCurSel(0);

	return true;
}
