// SerialPortxjPolhemus.cpp: implementation of the CSerialPortxjx class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxjPolhemus.h"
#include "DlgDigitrackSettings.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxjx::CSerialPortxjx()
{
	this->m_pDlgSPset = NULL;
}

CSerialPortxjx::~CSerialPortxjx()
{
	//saveDigiTrackSetting();
}

int CSerialPortxjx::showSerialPortSetDlg()
{
	
/*	if(NULL == this->m_pDlgSPset){
		this->m_pDlgSPset = new CDlgSerialPortSetup();
		this->m_pDlgSPset->Create(IDD_SP_SET_DLG);
	}
	this->m_pDlgSPset->m_pSerialPortxj4Default = this;
	this->m_pDlgSPset->ShowWindow(SW_SHOWNORMAL);
	
	if(NULL == this->m_pDlgSPset){
		this->m_pDlgSPset = new CDlgSerialPortSetup();
	}
	this->m_pDlgSPset->m_pSerialPortxj4Default = this;
	if(IDOK == this->m_pDlgSPset->DoModal()){

	}
	this->m_p*/
	CDlgSerialPortSetup sp;
	sp.m_pSerialPortxj4Default = this;
	if(IDOK == sp.DoModal()){
		return true;
	}
	return false;
}

int CSerialPortxjx::initDigiTracker(void)
{
	switch(this->m_uDigitrackSystem){
		case AURORA_SYSTEM:
		case POLARIS_SYSTEM:
		case ACCEDO_SYSTEM:
			return this->initNdiParamDefault();
			break;
		case POLHEM_FASTRAK1999:
		//case STDSP_SYSTEM:
			return this->initializePolhemus();
 			break;
		default:
			::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
			return false;
	}

	return false;
}
