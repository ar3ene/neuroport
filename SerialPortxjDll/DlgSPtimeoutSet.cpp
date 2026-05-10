// DlgSPtimeoutSet.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgSPtimeoutSet.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgSPtimeoutSet dialog


CDlgSPtimeoutSet::CDlgSPtimeoutSet(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSPtimeoutSet::IDD, pParent)
	, m_pMegSerialPort06ReadOL(NULL)
	, m_bSerialPort4MegEeg(0)
{
	//{{AFX_DATA_INIT(CDlgSPtimeoutSet)
	m_dwW_TT_multipler = 0;
	m_dwW_TT_constant = 0;
	m_dwR_TT_multipler = 0;
	m_dwR_TT_constant = 0;
	m_dwR_interval_t = 0;
	m_dwReadBuff = 0;
	m_dwWriteBuff = 0;
	//}}AFX_DATA_INIT

	this->m_pSerialPortxj4Default = NULL;
}


void CDlgSPtimeoutSet::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgSPtimeoutSet)
	DDX_Text(pDX, IDC_EDIT_W_TT_MULTIPLER, m_dwW_TT_multipler);
	DDX_Text(pDX, IDC_EDIT_W_TT_CONSTANT, m_dwW_TT_constant);
	DDX_Text(pDX, IDC_EDIT_R_TT_MULTIPLER, m_dwR_TT_multipler);
	DDX_Text(pDX, IDC_EDIT_R_TT_CONSTANT, m_dwR_TT_constant);
	DDX_Text(pDX, IDC_EDIT_R_INTERVAL_T, m_dwR_interval_t);
	DDX_Text(pDX, IDC_EDIT_BUFF_IN, m_dwReadBuff);
	DDX_Text(pDX, IDC_EDIT_BUFF_OUT, m_dwWriteBuff);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgSPtimeoutSet, CDialog)
	//{{AFX_MSG_MAP(CDlgSPtimeoutSet)
	ON_BN_CLICKED(ID_BTN_SET_NEWTB, OnBtnSetNewtb)
	ON_BN_CLICKED(ID_BTN_GET_OLDTB, OnBtnGetOldtb)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgSPtimeoutSet message handlers

int CDlgSPtimeoutSet::getSPbuff()
{
	if (m_bSerialPort4MegEeg) {
		if (!this->m_pMegSerialPort06ReadOL) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->getSPbuff(this->m_dwReadBuff, this->m_dwWriteBuff)) {
			::AfxMessageBox(_T("Get serial port buffer size error"));
			return false;
		}
	} else {
		if (!this->m_pSerialPortxj4Default) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->getSPbuff(this->m_dwReadBuff, this->m_dwWriteBuff)) {
			::AfxMessageBox(_T("Get serial port buffer size error"));
			return false;
		}
	}


	return true;

}

int CDlgSPtimeoutSet::getSPtimeout()
{
	COMMTIMEOUTS cto;
	if (m_bSerialPort4MegEeg) {
		if (!this->m_pMegSerialPort06ReadOL) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->getComTimeOut(&cto)) {
			TRACE(_T("Get port communication time out error \n"));
			return false;
		}
	} else {
		if (!this->m_pSerialPortxj4Default) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->getComTimeOut(&cto)) {
			TRACE(_T("Get port communication time out error \n"));
			return false;
		}
	}

		this->m_dwR_interval_t = cto.ReadIntervalTimeout;
		this->m_dwR_TT_constant = cto.ReadTotalTimeoutConstant;
		this->m_dwR_TT_multipler = cto.ReadTotalTimeoutMultiplier;
		this->m_dwW_TT_constant = cto.WriteTotalTimeoutConstant;
		this->m_dwW_TT_multipler = cto.WriteTotalTimeoutMultiplier;
	 
	return true;
}

void CDlgSPtimeoutSet::OnBtnSetNewtb() 
{
	this->UpdateData(true);
	this->setSPtimeout();
	this->setSPbuff();	
}

void CDlgSPtimeoutSet::OnBtnGetOldtb() 
{
	this->getSPtimeout();
	this->getSPbuff();
	this->UpdateData(false);
}

void CDlgSPtimeoutSet::OnOK() 
{
	this->UpdateData();
	
	this->setSPbuff();
	this->setSPtimeout();
	
	CDialog::OnOK();
}

BOOL CDlgSPtimeoutSet::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	this->getSPtimeout();
	this->getSPbuff();

	this->UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

int CDlgSPtimeoutSet::setSPbuff()
{
	if (m_bSerialPort4MegEeg) {
		if (!this->m_pMegSerialPort06ReadOL) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->setSPBuff(this->m_dwReadBuff, this->m_dwWriteBuff)) {
			::AfxMessageBox(_T("Set serial port buffer error"));
			return false;
		}
	} else {
		if (!this->m_pSerialPortxj4Default) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->setSPBuff(this->m_dwReadBuff, this->m_dwWriteBuff)) {
			::AfxMessageBox(_T("Set serial port buffer error"));
			return false;
		}
	}
 
	return true;
}

int CDlgSPtimeoutSet::setSPtimeout()
{
	COMMTIMEOUTS cto;
	cto.ReadIntervalTimeout = this->m_dwR_interval_t;
	cto.ReadTotalTimeoutConstant = 	this->m_dwR_TT_constant;
	cto.ReadTotalTimeoutMultiplier = this->m_dwR_TT_multipler;
	cto.WriteTotalTimeoutConstant =	this->m_dwW_TT_constant;
	cto.WriteTotalTimeoutMultiplier = this->m_dwW_TT_multipler;

	if (m_bSerialPort4MegEeg) {
		if (!this->m_pMegSerialPort06ReadOL) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}


		if (!this->m_pMegSerialPort06ReadOL->setSPComTimeOuts(&cto)) {
			::AfxMessageBox(_T("Set serial port time parameters error"));
			return false;
		}
	} else {
		if (!this->m_pSerialPortxj4Default) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}


		if (!this->m_pSerialPortxj4Default->setSPComTimeOuts(&cto)) {
			::AfxMessageBox(_T("Set serial port time parameters error"));
			return false;
		}
	}


	return true;
}

void CDlgSPtimeoutSet::OnCancel() 
{
	
	CDialog::OnCancel();
}
