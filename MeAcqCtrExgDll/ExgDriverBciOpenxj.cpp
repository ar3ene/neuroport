#include "stdafx.h"
#include "ExgDriverBciOpenxj.h"
#include "DlgSetupOpenBciCytonDaisy.h"


CExgDriverBciOpenxj::CExgDriverBciOpenxj()
	: m_pDlgSetupOpenBci(NULL)
{
}


CExgDriverBciOpenxj::~CExgDriverBciOpenxj()
{
	cleanDevice();
	if (m_pDlgSetupOpenBci) {
		delete m_pDlgSetupOpenBci;
		m_pDlgSetupOpenBci = NULL;
	}
}


int CExgDriverBciOpenxj::showDlgOpenBciSetting(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData)
{
	m_aDeviceConfigUserSet = pHdwrCnfg;
	m_pFaceMegSerialPort = pFaceComs;
	m_pMegData = pMegData;



	//show the dialoge;
	CDlgSetupOpenBciCytonDaisy *pSPmt;
	if (!this->m_pDlgSetupOpenBci) {
		pSPmt = new CDlgSetupOpenBciCytonDaisy();
		if (!pSPmt) return false;
		pSPmt->m_pDriverBciOpen = this;
		if (!pSPmt->Create(IDD_SETUP_OPENBCI_CYTON_DAISY_BOARD)) {
			return false;
		}
		this->m_pDlgSetupOpenBci = pSPmt;
	} else {
		pSPmt = (CDlgSetupOpenBciCytonDaisy *)this->m_pDlgSetupOpenBci;
	}
	pSPmt->m_pDriverBciOpen = this;
	pSPmt->m_listOpenBciElectrodes.m_pDrvOpbci = this;
	pSPmt->ShowWindow(SW_SHOWNORMAL);
	pSPmt->data2dlg();
	pSPmt->m_listOpenBciElectrodes.updateListSrPortItem();

	return true;

}


int CExgDriverBciOpenxj::setCombSamplingRate(CComboBox& cmbSr)
{
	cmbSr.ResetContent();
	if (m_pDeviceBci) {
		switch (m_pDeviceBci->m_uDeviceType) {
			case HDWR_COM_OPENBCI_CYTON:
				cmbSr.AddString(_T("250 Hz"));
				break;
			case HDWR_COM_OPENBCI_DAISY:
				cmbSr.AddString(_T("125 Hz"));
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
