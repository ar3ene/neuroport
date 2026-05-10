#include "stdafx.h"
#include "MeNicDaq9171Driverxj.h"
#include "DlgNiSetupxj.h"

CMeNicDaq9171Driverxj::CMeNicDaq9171Driverxj()
	: m_pDlgSetupNiDaq(NULL)
{
}


CMeNicDaq9171Driverxj::~CMeNicDaq9171Driverxj()
{
	cleanDevice();
	if (m_pDlgSetupNiDaq) {
		delete m_pDlgSetupNiDaq;
		m_pDlgSetupNiDaq = NULL;
	}
}
int CMeNicDaq9171Driverxj::setupAcg(CWnd* pView, CDialog* pDlgParent)
{
	if (m_pDeviceNi) {
		return 	m_pDeviceNi->setup(pView, pDlgParent);
	}
	return false;
}

int CMeNicDaq9171Driverxj::setCombSamplingRate(CComboBox& cmbSr)
{
	return setupSampRate(cmbSr);
}


int CMeNicDaq9171Driverxj::showDlgNiDaqSetting(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData)
{
	m_aDeviceConfigUserSet = pHdwrCnfg;
	m_pMegData = pMegData;

	//show the dialoge;
	CDlgNiSetupxj *pSPmt;
	if (!this->m_pDlgSetupNiDaq) {
		pSPmt = new CDlgNiSetupxj();
		if (!pSPmt) return false;
		pSPmt->m_pMeNicDaq9171Driver = this;
		if (!pSPmt->Create(IDD_SETUP_NI9205CDAQ9171)) {
			return false;
		}
		this->m_pDlgSetupNiDaq = pSPmt;
	} else {
		pSPmt = (CDlgNiSetupxj *)this->m_pDlgSetupNiDaq;
	}
	pSPmt->m_pMeNicDaq9171Driver = this;
 	pSPmt->ShowWindow(SW_SHOWNORMAL);
	pSPmt->data2dlg();
 

	return true;
}
