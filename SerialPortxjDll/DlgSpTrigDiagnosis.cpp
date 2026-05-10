// CDlgSpTrigDiagnosis.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgSpTrigDiagnosis.h"
#include <mmsystem.h> //by jing

#include "../SerialPortxjDll/Resource.h" //jing

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgSpTrigDiagnosis dialog


CDlgSpTrigDiagnosis::CDlgSpTrigDiagnosis(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSpTrigDiagnosis::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgSpTrigDiagnosis)
	m_nStep = 1;
	m_uInterval = 30;
	m_nTrials = 10;
	m_uTrigger = 1;
	m_wSPortAddress = 0;
	m_uTrigWay = 3;
	//}}AFX_DATA_INIT
	/*
	for(int i=0; i < NUM_PORTNAME; i++){
		this->m_aPortName[i].Format(_T("COM%d"),i);
	}
	*/
	/*
	int i = -1;
	this->m_aPortName[++i] = "COM1";
	this->m_aPortName[++i] = "COM2";
	this->m_aPortName[++i] = "COM3";
	this->m_aPortName[++i] = "COM4";
	*/
	this->m_pSerialPortxj5trigger = NULL;
	::AfxInitRichEdit();

}


void CDlgSpTrigDiagnosis::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgSpTrigDiagnosis)
	DDX_Control(pDX, IDC_RADIO_TURN_PIN, m_radioSetPin);
	DDX_Control(pDX, IDC_RADIO_PIN1, m_radioPin1);
	DDX_Control(pDX, IDC_CK_TRIG_RUN, m_ckTrigRun);
	DDX_Control(pDX, IDC_STATIC_SPLOG2, m_staticSPLog);
	DDX_Control(pDX, IDC_COMBO_PORT, m_cbPortName);
	DDX_Text(pDX, IDC_EDIT_STEP, m_nStep);
	DDX_Text(pDX, IDC_EDIT_INTERVAL, m_uInterval);
	DDX_Text(pDX, IDC_EDIT_TRIAL, m_nTrials);
	DDX_Text(pDX, IDC_EDIT_TRIGGER, m_uTrigger);
	DDX_Text(pDX, IDC_EDIT_ADDRESS, m_wSPortAddress);
	DDX_Radio(pDX, IDC_RADIO_TURN_PIN, m_uTrigWay);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgSpTrigDiagnosis, CDialog)
	//{{AFX_MSG_MAP(CDlgSpTrigDiagnosis)
	ON_BN_CLICKED(IDC_BTN_COM_OPEN, OnBtnComOpen)
	ON_BN_CLICKED(IDC_BTN_COM_CLOSE, OnBtnComClose)
	ON_BN_CLICKED(IDC_RADIO_PIN1, OnRadioPin1)
	ON_BN_CLICKED(IDC_RADIO_PIN2, OnRadioPin2)
	ON_BN_CLICKED(IDC_RADIO_PIN3, OnRadioPin3)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_SENDCMD, OnBtnSendcmd)
	ON_BN_CLICKED(IDC_TEST, OnTest)
	ON_BN_CLICKED(IDC_RADIO_PIN_CLEAN, OnRadioPinClean)
	ON_BN_CLICKED(IDC_RADIO_TURN_PIN, OnRadioTurnPin)
	ON_BN_CLICKED(IDC_RADIO_PULSE, OnRadioPulse)
	ON_BN_CLICKED(IDC_RADIO_SPDATA, OnRadioSpdata)
	ON_BN_CLICKED(IDC_RADIO_SPNUMBER, OnRadioSpnumber)
	//}}AFX_MSG_MAP
	ON_STN_CLICKED(IDC_STATIC_SPLOG2, OnStnClickedStaticSplog2)
	//ON_CBN_SELCHANGE(IDC_COMBO_PORT, &CDlgSpTrigDiagnosis::OnCbnSelchangeComboPort)
	ON_CBN_SELCHANGE(IDC_COMBO_PORT, &CDlgSpTrigDiagnosis::OnCbnSelchangeComboPort)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgSpTrigDiagnosis message handlers

BOOL CDlgSpTrigDiagnosis::OnInitDialog() 
{
	CDialog::OnInitDialog();
	this->SetIcon(::AfxGetApp()->LoadIcon(IDI_ICON_SERIAL),true);

	//initSPdcb2DlgCtl();
	int si = 0;
	for(int i=0; i<NUM_PORTNAME; i++){
		this->m_cbPortName.AddString(this->m_pSerialPortxj5trigger->m_staPortName[i]);
	}
	this->_data2dlg();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgSpTrigDiagnosis::OnBtnComOpen() 
{
	this->UpdateData();
	if(!this->m_pSerialPortxj5trigger){
		return;
	}
	
	//Open new serial port;
	int nSelect = this->m_cbPortName.GetCurSel();
	CString s = this->m_pSerialPortxj5trigger->m_staPortName[nSelect];
	CString temp;
	if(!this->m_pSerialPortxj5trigger->openComORW(s)){
		temp.Format(_T("Open serial port:%s error \n"), s);
		::AfxMessageBox(temp);
		this->GetDlgItem(IDC_BTN_COM_CLOSE)->EnableWindow(false);
		this->GetDlgItem(IDC_BTN_COM_OPEN)->EnableWindow(true);
		return;
	}else{
		this->m_pSerialPortxj5trigger->initTriggeringDBC();
		//update user interface;
		this->GetDlgItem(IDC_BTN_COM_OPEN)->EnableWindow(false);
		this->GetDlgItem(IDC_BTN_COM_CLOSE)->EnableWindow(true);
		this->SetTimer(TIME_PORTLOG,TIME_PORTLOG,NULL);

		//set address;
		if(!s.CompareNoCase(_T("COM1"))){
			this->m_wSPortAddress = (BYTE)SP1_ADDRESS;
		}else if(!s.CompareNoCase(_T("COM2"))){
			this->m_wSPortAddress = (BYTE)SP2_ADDRESS;
		}else if(!s.CompareNoCase(_T("COM3"))){
			this->m_wSPortAddress = (BYTE)SP1_ADDRESS;
		}else if(!s.CompareNoCase(_T("COM4"))){
			this->m_wSPortAddress = (BYTE)SP2_ADDRESS;
		}else{
			::AfxMessageBox(_T("Unknown port"));
		}


		this->UpdateData(false);
	}
}

void CDlgSpTrigDiagnosis::OnBtnComClose() 
{
	if(this->m_pSerialPortxj5trigger->closeComDefORW()){
		this->GetDlgItem(IDC_BTN_COM_CLOSE)->EnableWindow(false);
		this->GetDlgItem(IDC_BTN_COM_OPEN)->EnableWindow(true);
		
	}else{
		this->GetDlgItem(IDC_BTN_COM_OPEN)->EnableWindow(false);
		this->GetDlgItem(IDC_BTN_COM_CLOSE)->EnableWindow(true);
	};
}



void CDlgSpTrigDiagnosis::OnRadioPin1() 
{
	this->m_pSerialPortxj5trigger->sendPulse2SP(0);
}

void CDlgSpTrigDiagnosis::OnRadioPin2() 
{
	this->m_pSerialPortxj5trigger->sendPulse2SP(1);
}

void CDlgSpTrigDiagnosis::OnRadioPin3() 
{
	this->m_pSerialPortxj5trigger->sendPulse2SP(2);
}

void CDlgSpTrigDiagnosis::OnTimer(UINT_PTR nIDEvent) 
{
	if(nIDEvent == TIME_PORTLOG){
		if(this->IsWindowVisible()){
			if(this->m_pSerialPortxj5trigger->isSerialPortOpening()){
				this->m_staticSPLog.Invalidate();
			}
		}
	}
	
	CDialog::OnTimer(nIDEvent);
}

void CDlgSpTrigDiagnosis::OnBtnSendcmd() 
{
	if(!this->m_pSerialPortxj5trigger->isSerialPortOpening()){
		return;
	}
	this->UpdateData();//
	BOOL r = false;
	CString s;
	switch(this->m_uTrigWay){
	case TRIG_SP_DATA:
		s.Format(_T("%d"),this->m_uTrigger);
		r = this->m_pSerialPortxj5trigger->sendString2SP(s);
		break;
	case TRIG_SP_PULSE:
		r = this->m_pSerialPortxj5trigger->sendPulse2SP(this->m_uTrigger);
		break;
	case TRIG_SP_PIN:
		r = this->m_pSerialPortxj5trigger->sendByte2SPPin(this->m_uTrigger);
	case TRIG_SP_NUMB:
		r = this->m_pSerialPortxj5trigger->writeTriggerNumber(this->m_uTrigger);
	}


}

void CDlgSpTrigDiagnosis::OnTest() 
{
	if(!this->m_pSerialPortxj5trigger->isSerialPortOpening()){
		return;
	}

	this->UpdateData();
	//check trials;
	if(this->m_nTrials < 10) this->m_nTrials = 10;

	CString s;
	
	UINT trig = this->m_uTrigger;
	for(int i =0; i < this->m_nTrials; i++){
		this->UpdateData(true);

		if(this->m_ckTrigRun.GetCheck()){
			this->m_uTrigger += this->m_nStep;
		}

		this->m_pSerialPortxj5trigger->sendPulse2SP(m_uTrigger);
		
		this->UpdateData(false);
		//waiting;
		DWORD t = ::timeGetTime();
		while(this->m_uInterval > (::timeGetTime() - t));
		//address++;
	}

	this->m_uTrigger = trig;
	this->UpdateData(false);
}

void CDlgSpTrigDiagnosis::OnRadioPinClean() 
{
	// TODO: Add your control notification handler code here
	
}

void CDlgSpTrigDiagnosis::OnRadioTurnPin() 
{
	this->m_uTrigWay = 	TRIG_SP_PIN;
}

void CDlgSpTrigDiagnosis::OnRadioPulse() 
{
	this->m_uTrigWay = 	TRIG_SP_PULSE;	
}

void CDlgSpTrigDiagnosis::OnRadioSpdata() 
{
	this->m_uTrigWay = 	TRIG_SP_DATA;
}

void CDlgSpTrigDiagnosis::OnOK() 
{
	this->UpdateData(true);

	if(this->m_pSerialPortxj5trigger){
		this->m_cbPortName.GetWindowText(m_pSerialPortxj5trigger->m_stCurrentPortName);
		if(this->m_pSerialPortxj5trigger->isSerialPortOpening()){
			if(IDYES ==::AfxMessageBox(_T("Would you like to close the open port?"),MB_YESNO)){
				m_pSerialPortxj5trigger->closeComDefORW();
				this->OnBtnComClose();
			}
		}
	}

	CDialog::OnOK();
}

void CDlgSpTrigDiagnosis::OnCancel() 
{
	//m_pSerialPortxj5trigger->closeComDefORW();
	CDialog::OnCancel();
}

void CDlgSpTrigDiagnosis::OnRadioSpnumber() 
{
	this->m_uTrigWay = 	TRIG_SP_NUMB;
	
}

void CDlgSpTrigDiagnosis::OnStnClickedStaticSplog2()
{
	// TODO: Add your control notification handler code here
}

int CDlgSpTrigDiagnosis::_data2dlg(void)
{
	this->m_cbPortName.SetCurSel(this->m_pSerialPortxj5trigger->getCurrentSPNameID());
	this->m_wSPortAddress = this->m_pSerialPortxj5trigger->m_wSPortAddress;

	this->GetDlgItem(IDC_BTN_COM_CLOSE)->EnableWindow(false);
	this->GetDlgItem(IDC_BTN_COM_OPEN)->EnableWindow(true);

	this->m_radioPin1.SetCheck(true);
 
	if(this->m_pSerialPortxj5trigger){
		if(this->m_pSerialPortxj5trigger->isSerialPortOpening()){
			this->GetDlgItem(IDC_BTN_COM_OPEN)->EnableWindow(false);
			this->GetDlgItem(IDC_BTN_COM_CLOSE)->EnableWindow(true);
			this->SetTimer(TIME_PORTLOG,TIME_PORTLOG,NULL);
		}
	}

	this->UpdateData(false);

	return true;
}

int CDlgSpTrigDiagnosis::_dlg2data(void)
{
	return 0;
}



void CDlgSpTrigDiagnosis::OnCbnSelchangeComboPort()
{
	CWaitCursor wc;
	if (this->IsWindowVisible()){
		this->UpdateData();
	}
	//if(!this->updateMEGData()) return;

	//do average according to the selection;
	int nCount = this->m_cbPortName.GetCount(); 
	if (nCount <= 0) return;
	int nSelectID = m_cbPortName.GetCurSel();
	if (CB_ERR == nSelectID) return;
	if (nSelectID < 0) return;

	this->m_pSerialPortxj5trigger->m_stCurrentPortName = m_pSerialPortxj5trigger->m_staPortName[nSelectID];


	this->UpdateData(false);
}
