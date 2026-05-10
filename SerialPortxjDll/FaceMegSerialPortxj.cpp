#include "stdafx.h"
#include "FaceMegSerialPortxj.h"
#include "DlgSerialPortManag4Me.h"

CFaceMegSerialPortxj::CFaceMegSerialPortxj()
{
}


CFaceMegSerialPortxj::~CFaceMegSerialPortxj()
{
}


CMegSerialPortxj* CFaceMegSerialPortxj::showDlgSerialPortManagerMC(CDialog* pDlgParent)
{

	CDlgSerialPortManag4Me dsp;
	dsp.m_bSelectConnect = true;
	dsp.m_pFaceMegSerialPort = this;
	dsp.m_listCom4me.m_pFaceMegSerialPort = this;
	if (IDOK == dsp.DoModal()) {
		if (dsp.m_pComAct) {
			return dsp.m_pComAct;
		} else {
			return getSerialPort4Id(-1, true);
		}
	}

	return NULL;
}


CDialog* CFaceMegSerialPortxj::showDlgSerialPortManagerS(CDialog* pDlgParent)
{

	CDlgSerialPortManag4Me *pDlgVM = NULL;
	if (NULL == this->m_pDlgSerialPortManager) {
		pDlgVM = new CDlgSerialPortManag4Me();
		pDlgVM->Create(IDD_SERIALPORT_MANAGER4ME);
		this->m_pDlgSerialPortManager = pDlgVM;
	} else {
		pDlgVM = (CDlgSerialPortManag4Me *)this->m_pDlgSerialPortManager;
	}
	ASSERT(pDlgVM);
	pDlgVM->m_bSelectConnect = false;
	pDlgVM->m_pFaceMegSerialPort = this;
	pDlgVM->m_listCom4me.m_pFaceMegSerialPort = this;
	pDlgVM->ShowWindow(SW_SHOWNORMAL);
	pDlgVM->m_btnOkConnect.SetWindowTextW(_T("Exit"));
 	pDlgVM->SetForegroundWindow();
	pDlgVM->data2dlg();

	return pDlgVM;
}
