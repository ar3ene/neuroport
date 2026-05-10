// DlgSPevtMask.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgSPevtMask.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgSPevtMask dialog


CDlgSPevtMask::CDlgSPevtMask(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSPevtMask::IDD, pParent)
	, m_pMegSerialPort06ReadOL(NULL)
	, m_bSerialPort4MegEeg(0)
{
 

	this->m_pSerialPortxj4Default = NULL;
}


void CDlgSPevtMask::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgSPevtMask)
	DDX_Control(pDX, IDC_CK_TXBUFF_EMPTY, m_ckSendAll);
	DDX_Control(pDX, IDC_CK_RLSD_CHANGES, m_ckRLSDchange);
	DDX_Control(pDX, IDC_CK_RING_INDICATOR, m_ckRingDectected);
	DDX_Control(pDX, IDC_CK_PRINT_ERR, m_ckPrintErr);
	DDX_Control(pDX, IDC_CK_FULL_80P, m_ckFull80percent);
	DDX_Control(pDX, IDC_CK_EVT_CHAR_RECEIVED, m_ckEvtCharReceived);
	DDX_Control(pDX, IDC_CK_EVT_2, m_ckEvt2);
	DDX_Control(pDX, IDC_CK_EVT_1, m_ckEvt1);
	DDX_Control(pDX, IDC_CK_ERROR, m_ckErrOccured);
	DDX_Control(pDX, IDC_CK_DSR_CHANGE, m_ckDSRchanged);
	DDX_Control(pDX, IDC_CK_CTS_CHANGE, m_ckCTSchanged);
	DDX_Control(pDX, IDC_CK_CHAR_RECEIVED, m_ckCharReceived);
	DDX_Control(pDX, IDC_CK_BREAK, m_ckBreak);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgSPevtMask, CDialog)
	//{{AFX_MSG_MAP(CDlgSPevtMask)
	ON_BN_CLICKED(ID_BTN_SET_EVT_MASK, OnBtnSetEvtMask)
	ON_BN_CLICKED(ID_BTN_GET_EVT_MASK, OnBtnGetEvtMask)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgSPevtMask message handlers

void CDlgSPevtMask::OnBtnSetEvtMask() 
{
	this->DlgCtl2SpEvtMask();	
	
}

void CDlgSPevtMask::OnBtnGetEvtMask() 
{
	this->spEvtMask2DlgCtl();	
}

void CDlgSPevtMask::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

int CDlgSPevtMask::spEvtMask2DlgCtl()
{
 
	DWORD evtMask;	
	if (m_bSerialPort4MegEeg) {
		//check condition;
		if (!this->m_pMegSerialPort06ReadOL) {
			return false;
		}
		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			return false;
		}

		this->m_pMegSerialPort06ReadOL->getEvtMask(&evtMask);
	} else {
		//check condition;
		if (!this->m_pSerialPortxj4Default) {
			return false;
		}
		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			return false;
		}

		this->m_pSerialPortxj4Default->getEvtMask(&evtMask);
	}


	this->m_ckBreak.SetCheck((evtMask&EV_BREAK) == EV_BREAK);
	this->m_ckCharReceived.SetCheck((evtMask&EV_RXCHAR)==EV_RXCHAR);
	this->m_ckCTSchanged.SetCheck((evtMask&EV_CTS)==EV_CTS);
	this->m_ckDSRchanged.SetCheck((evtMask&EV_DSR)==EV_DSR);
	this->m_ckErrOccured.SetCheck((evtMask&EV_ERR)==EV_ERR);
	this->m_ckEvt1.SetCheck((evtMask&EV_EVENT1)==EV_EVENT1);
	this->m_ckEvt2.SetCheck((evtMask&EV_EVENT2)==EV_EVENT2);
	this->m_ckEvtCharReceived.SetCheck((evtMask&EV_RXFLAG)==EV_RXFLAG);
	this->m_ckFull80percent.SetCheck((evtMask&EV_RX80FULL)==EV_RX80FULL);
	this->m_ckPrintErr.SetCheck((evtMask&EV_PERR)==EV_PERR);
	this->m_ckRingDectected.SetCheck((evtMask&EV_RING)==EV_RING);
	this->m_ckRLSDchange.SetCheck((evtMask&EV_RLSD)==EV_RLSD);
	this->m_ckSendAll.SetCheck((evtMask&EV_TXEMPTY)==EV_TXEMPTY);


	return true;
}

int CDlgSPevtMask::DlgCtl2SpEvtMask()
{


	DWORD evtMask = 0;
	if(this->m_ckBreak.GetCheck()){
		evtMask |=EV_BREAK;
	}
	if(this->m_ckCharReceived.GetCheck()){
		evtMask |=EV_RXCHAR;
	}

	if(this->m_ckCTSchanged.GetCheck()){
		evtMask |=EV_CTS;
	}
	if(this->m_ckDSRchanged.GetCheck()){
		evtMask |=EV_DSR;
	}
	if(this->m_ckErrOccured.GetCheck()){
		evtMask |=EV_ERR;
	}
	if(this->m_ckEvt1.GetCheck()){
		evtMask |=EV_EVENT1;
	}
	if(this->m_ckEvt2.GetCheck()){
		evtMask |=EV_EVENT2;
	}
	if(this->m_ckEvtCharReceived.GetCheck()){
		evtMask |=EV_RXFLAG;
	}
	if(this->m_ckFull80percent.GetCheck()){
		evtMask |=EV_RX80FULL;
	}
	if(this->m_ckPrintErr.GetCheck()){
		evtMask |=EV_PERR;
	}
	if(this->m_ckRingDectected.GetCheck()){
		evtMask |=EV_RING;
	}
	if(this->m_ckRLSDchange.GetCheck()){
		evtMask |=EV_RLSD;
	}
	if(this->m_ckSendAll.GetCheck()){
		evtMask |=EV_TXEMPTY;
	}

	//settings;
	if (m_bSerialPort4MegEeg) {
		//check condition;
		if (!this->m_pMegSerialPort06ReadOL) {
			return false;
		}
		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			return false;
		}
		if (!this->m_pMegSerialPort06ReadOL->setSPEvtMask(evtMask)) {
			::AfxMessageBox(_T("Set port event mask error"));
			return false;
		}
	} else {
		//check condition;
		if (!this->m_pSerialPortxj4Default) {
			return false;
		}
		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			return false;
		}
		if (!this->m_pSerialPortxj4Default->setSPEvtMask(evtMask)) {
			::AfxMessageBox(_T("Set port event mask error"));
			return false;
		}
	}


	return true;
}

BOOL CDlgSPevtMask::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	this->spEvtMask2DlgCtl();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
