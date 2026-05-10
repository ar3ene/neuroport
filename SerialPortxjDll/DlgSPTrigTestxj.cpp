// DlgSPTrigTestxj.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgSPTrigTestxj.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgSPTrigTestxj dialog


CDlgSPTrigTestxj::CDlgSPTrigTestxj(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSPTrigTestxj::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgSPTrigTestxj)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	int i = -1;
	this->m_aPortName[++i] = "COM1";
	this->m_aPortName[++i] = "COM2";
	this->m_aPortName[++i] = "COM3";
	this->m_aPortName[++i] = "COM4";

}


void CDlgSPTrigTestxj::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgSPTrigTestxj)
	DDX_Control(pDX, IDC_CB_PORT_NAME, m_cbPortName);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgSPTrigTestxj, CDialog)
	//{{AFX_MSG_MAP(CDlgSPTrigTestxj)
	ON_BN_CLICKED(IDC_OPEN, OnOpen)
	ON_BN_CLICKED(IDC_CLOSE, OnClose)
	ON_BN_CLICKED(IDC_RADIO_PIN1, OnRadioPin1)
	ON_BN_CLICKED(IDC_RADIO_PIN2, OnRadioPin2)
	ON_BN_CLICKED(IDC_RADIO_PIN3, OnRadioPin3)
	ON_BN_CLICKED(IDC_RADIO_PIN9, OnRadioPin9)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgSPTrigTestxj message handlers

BOOL CDlgSPTrigTestxj::OnInitDialog() 
{
	CDialog::OnInitDialog();

		//initSPdcb2DlgCtl();
	for(int i=0; i<NUM_PORTNAME; i++){
		this->m_cbPortName.AddString(m_aPortName[i]);
	}

	//for test only;
	this->m_cbPortName.SetCurSel(0);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgSPTrigTestxj::OnOpen() 
{
	this->UpdateData();
	
	//Open new serial port;
	CString s;
	this->m_cbPortName.GetWindowText(s);
	CString temp;
	if(!this->m_serialPortxj5trigger.openComORW(s)){
		temp.Format("Open serial port:%s error \n", s);
		::AfxMessageBox(temp);
		return;
	}else{
		this->m_serialPortxj5trigger.initTriggeringDBC();
		this->UpdateData(false);
	}
}

void CDlgSPTrigTestxj::OnClose() 
{
	this->m_serialPortxj5trigger.closeComDefORW();
}

void CDlgSPTrigTestxj::OnRadioPin1() 
{
	this->m_serialPortxj5trigger.sendTrig2Pin(0);
}

void CDlgSPTrigTestxj::OnRadioPin2() 
{
	this->m_serialPortxj5trigger.sendTrig2Pin(1);
}

void CDlgSPTrigTestxj::OnRadioPin3() 
{
	this->m_serialPortxj5trigger.sendTrig2Pin(2);
}

void CDlgSPTrigTestxj::OnRadioPin9() 
{
}
