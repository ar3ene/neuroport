#include "stdafx.h"
#include "FaceBoardShimxj.h"
#include "MeBoardxjStream.h"
#include "MeBoard06SerialCytonDaisy.h"
#include "DlgSetupOpenBciWifiShield.h"

CFaceBoardShimxj::CFaceBoardShimxj()
	: m_pDlgSetupOpenBciWifi(NULL)
{
}


CFaceBoardShimxj::~CFaceBoardShimxj()
{
	if (m_pDlgSetupOpenBciWifi) {
		delete m_pDlgSetupOpenBciWifi;
		m_pDlgSetupOpenBciWifi = NULL;
	}

}

int CFaceBoardShimxj::setCombSamplingRate(CComboBox& cmbSr)
{
	cmbSr.ResetContent();
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				cmbSr.AddString(_T("250 Hz"));
			}
			break;
		case   HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				cmbSr.AddString(_T("250 Hz"));
			}
			break;
		default:
				cmbSr.AddString(_T("No device?"));
			break;
	}
	cmbSr.SetCurSel(0);
	return true;
}


int CFaceBoardShimxj::showDlgOpenBciSetting(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData)
{

	m_aDeviceConfigUserSet = pHdwrCnfg;
 	m_pMegData = pMegData;
	if (!m_pWifiUtility) {
		m_pWifiUtility = new CWifiUtilityxj();
 	}

	//show the dialoge;
	CDlgSetupOpenBciWifiShield *pSPmt;
	if (!this->m_pDlgSetupOpenBciWifi) {
		pSPmt = new CDlgSetupOpenBciWifiShield();
		if (!pSPmt) return false;
		pSPmt->m_pFaceBoardShim = this;
		if (!pSPmt->Create(IDD_SETUPOPENBCIWIFISHIELD)) {
			return false;
		}
		this->m_pDlgSetupOpenBciWifi = pSPmt;
	} else {
		pSPmt = (CDlgSetupOpenBciWifiShield *)this->m_pDlgSetupOpenBciWifi;
	}
	pSPmt->m_pFaceBoardShim = this;
	pSPmt->m_pWifiUtility = m_pWifiUtility;
	pSPmt->ShowWindow(SW_SHOWNORMAL);
	pSPmt->data2dlg();
	return true;
	//pSPmt->m_listOpenBciElectrodes.m_pDrvOpbci = this;
	//pSPmt->m_listOpenBciElectrodes.updateListSrPortItem();

}

int CFaceBoardShimxj::wifiSetup(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData)
{
	m_aDeviceConfigUserSet = pHdwrCnfg;
	m_pMegData = pMegData;
	if (!m_pWifiUtility) {
		m_pWifiUtility = new CWifiUtilityxj();
	}

	//show the dialoge;
	CDlgSetupOpenBciWifiShield wifiSetup;
 	wifiSetup.m_pFaceBoardShim = this;
	wifiSetup.m_pWifiUtility = m_pWifiUtility;
	if (IDOK == wifiSetup.DoModal()) {
		return true;
	}
	return false;
	//pSPmt->ShowWindow(SW_SHOWNORMAL);
	//pSPmt->data2dlg();



}