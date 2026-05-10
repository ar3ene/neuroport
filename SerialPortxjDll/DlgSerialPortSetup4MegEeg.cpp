// DlgSerialPortSetup4MegEeg.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSerialPortSetup4MegEeg.h"
#include "afxdialogex.h"
#include "DlgSPtimeoutSet.h"
#include "DlgSerialPortFlowCtl.h"
#include "DlgSPevtMask.h"

// CDlgSerialPortSetup4MegEeg dialog

IMPLEMENT_DYNAMIC(CDlgSerialPortSetup4MegEeg, CDialogEx)

CDlgSerialPortSetup4MegEeg::CDlgSerialPortSetup4MegEeg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSerialPortSetup4MegEeg::IDD, pParent)
	, m_uResetWaitTime(15)
	, m_bHardwareShaking(FALSE)
	, m_bInitReset(FALSE)
	, m_pDigiTrackCB(NULL)
	, m_uCommEvtWaitTime(0)
	, m_uTimeId4checkCom(0)
	, m_nTime4checkCom(TIME_EVT_CHECK_SP)
{
	//{{AFX_DATA_INIT(CDlgSerialPortSetup4MegEeg)
	m_srSPInfo = _T("");
	m_sCommand = _T("");
	m_sReceivData = _T("");
	//}}AFX_DATA_INIT

	this->m_pSerialPortxj4Default = NULL;
	this->m_pdlgSPcomstate = NULL;
	this->m_pDlgSPwaitEvtLog = NULL;

	//init port name;
	for (int i = 0; i < NUM_PORTNAME; i++) {
		this->m_aPortName[i].Format(_T("COM%d"), 1 + i);
	}
	/*= "COM1";
	this->m_aPortName[++i] = "COM2";
	this->m_aPortName[++i] = "COM3";
	this->m_aPortName[++i] = "COM4";*/

	//init rich editor;
	::AfxInitRichEdit();


}

CDlgSerialPortSetup4MegEeg::~CDlgSerialPortSetup4MegEeg()
{
}

void CDlgSerialPortSetup4MegEeg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_COMPROP, m_btnComProp);
	DDX_Control(pDX, IDC_STATIC_SPLOG, m_staticSPLog);
	DDX_Control(pDX, IDC_BTN_COM_CLOSE, m_comClose);
	DDX_Control(pDX, IDC_BTN_COM_OPEN, m_comOpen);
	DDX_Control(pDX, IDC_COMBO_STOPBITS, m_cbComStopbit);
	DDX_Control(pDX, IDC_COMBO_PORT, m_cbPortName);
	DDX_Control(pDX, IDC_COMBO_PARITY, m_cbComParity);
	DDX_Control(pDX, IDC_COMBO_DATABITS, m_cbComDataBits);
	DDX_Control(pDX, IDC_COMBO_BAUD, m_cbComBaud);
	DDX_Text(pDX, IDC_RICHEDIT_SPINFO, m_srSPInfo);
	DDX_Text(pDX, IDC_EDIT_CMD, m_sCommand);
	DDX_Text(pDX, IDC_RICHEDIT_RECEIVE_STRING, m_sReceivData);
 	DDX_Text(pDX, IDC_EDIT_RESET_WAIT_TIME, m_uResetWaitTime);
	DDX_Check(pDX, IDC_CHECK_HARDWARE_SHAKING, m_bHardwareShaking);
	DDX_Check(pDX, IDC_CHECK_RESET_INIT, m_bInitReset);
	DDX_Text(pDX, IDC_EDIT_COMMEVT_WAIT_TIME, m_uCommEvtWaitTime);
}


BEGIN_MESSAGE_MAP(CDlgSerialPortSetup4MegEeg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_COM_OPEN, OnBtnComOpen)
	ON_BN_CLICKED(IDC_BTN_COM_CLOSE, OnBtnComClose)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_COMMUNICATE_STATE, OnBtnCommunicateState)
	ON_BN_CLICKED(IDC_BTN_COMMUNICATE_TIME, OnBtnCommunicateTime)
	ON_BN_CLICKED(IDC_BTN_UPDATE, OnBtnUpdate)
	ON_BN_CLICKED(IDC_BTN_CLEAN_LOG, OnBtnCleanLog)
	ON_BN_CLICKED(IDC_BTN_COMPROP, OnBtnComprop)
	ON_BN_CLICKED(IDC_BTN_FLOWCTL, OnBtnFlowctl)
	ON_BN_CLICKED(IDC_BTN_EVTMASK, OnBtnEvtmask)
	ON_BN_CLICKED(IDC_BTN_EVTLOG, OnBtnEvtlog)
	ON_BN_CLICKED(IDC_BTN_SEND_FILE, OnBtnSendFile)
	ON_BN_CLICKED(IDC_BTN_SEND_CMD, OnBtnSendCmd)
	ON_BN_CLICKED(IDC_BTN_RECEIVE_FILE, OnBtnReceiveFile)
	ON_BN_CLICKED(IDC_BTN_STOP_SENDING, OnBtnStopSending)
 	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_APPY, OnBnClickedBtnAppy)
	ON_BN_CLICKED(IDC_BTN_CANCEL, OnBnClickedBtnCancel)
	ON_BN_CLICKED(IDC_BTN_CLEAN_RECEIVE_DATA, OnBnClickedBtnCleanReceiveData)
	ON_EN_CHANGE(IDC_EDIT_COMMEVT_WAIT_TIME, OnEnChangeEditCommevtWaitTime)
	ON_BN_CLICKED(IDC_BTN_SAVE_RECEIVE_DATA, OnBnClickedBtnSaveReceiveData)

	ON_COMMAND(ID_PORTS_OPEN_ALLPORTS, &CDlgSerialPortSetup4MegEeg::OnPortsOpenAllPorts)
END_MESSAGE_MAP()



void CDlgSerialPortSetup4MegEeg::OnBtnComOpen()
{
	this->UpdateData();

	//open serial port;
	if (this->m_pSerialPortxj4Default == NULL) {
		return;
	}
	//Open new serial port;
	CString s;
	this->m_cbPortName.GetWindowText(s);
	CString temp;
	if (!this->m_pSerialPortxj4Default->openOlpRW(s,true)) {
		temp.Format(_T("Open serial port:%s error \n"), s);
		this->m_srSPInfo += temp;
		this->UpdateData(false);
		return;
	} else {
		//this->m_pSerialPortxj4Default->setComParmDefault();
		this->setCtlData2SPdcb();
		this->m_pSerialPortxj4Default->m_uCommEvtWaitTime = this->m_uCommEvtWaitTime;
		this->m_pSerialPortxj4Default->setEvtMaskDefault();
		this->m_pSerialPortxj4Default->monitPortEvtBegin();

		temp.Format(_T("Open serial port:%s \n"), s);
		this->m_srSPInfo += temp;
		this->UpdateData(false);
	}

	//the serial port is opened, now, transfer the settings to the port
	this->updateUI();
	this->UpdateData(FALSE);

}

void CDlgSerialPortSetup4MegEeg::OnBtnComClose()
{
	if (this->m_pSerialPortxj4Default) {
		this->m_pSerialPortxj4Default->monitPortEvtEnd();
		if (!this->m_pSerialPortxj4Default->closeComDefORW()) {
			TRACE(_T("Close port error \n"));
		}
		this->updateUI();
	}
}

int CDlgSerialPortSetup4MegEeg::getSerialPortSetting2Dlg(void)
{
	//check condition;
	if (!this->m_pSerialPortxj4Default) {
		return false;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		::AfxMessageBox(_T("Please open the serial port first!"));
		return false;
	}
	//Get default setting;

	DCB dcb;
	if (!this->m_pSerialPortxj4Default->getDCB(&dcb)) {
		this->m_srSPInfo += _T("Get communication device DCB error \n");
		this->UpdateData(false);
		return false;
	}
	/**/
	//Get default properties;
	COMMPROP commProp;
	if (!this->m_pSerialPortxj4Default->getCommProperties(&commProp)) {
		this->m_srSPInfo += _T("Get communication device properties error \n");
		this->UpdateData(false);
		return false;
	}
	//initialize baud;
	this->m_cbComBaud.ResetContent();	//should first remove the old;
	int index = 0;
	int sel = 0;
	if (commProp.dwSettableBaud & BAUD_075) {
		this->m_cbComBaud.InsertString(index, _T("75"));
		if (dcb.BaudRate == 75) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_110) {
		this->m_cbComBaud.InsertString(index, _T("110"));
		if (dcb.BaudRate == 110) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_134_5) {
		this->m_cbComBaud.InsertString(index, _T("134.5"));
		if (dcb.BaudRate == 134.5) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_150) {
		this->m_cbComBaud.InsertString(index, _T("150"));
		if (dcb.BaudRate == 150) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_300) {
		this->m_cbComBaud.InsertString(index, _T("300"));
		if (dcb.BaudRate == 300) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_600) {
		this->m_cbComBaud.InsertString(index, _T("600"));
		if (dcb.BaudRate == 600) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_1200) {
		this->m_cbComBaud.InsertString(index, _T("1200"));
		if (dcb.BaudRate == 1200) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_1800) {
		this->m_cbComBaud.InsertString(index, _T("1800"));
		if (dcb.BaudRate == 1800) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_2400) {
		this->m_cbComBaud.InsertString(index, _T("2400"));
		if (dcb.BaudRate == 2400) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_4800) {
		this->m_cbComBaud.InsertString(index, _T("4800"));
		if (dcb.BaudRate == 4800) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_7200) {
		this->m_cbComBaud.InsertString(index, _T("7200"));
		if (dcb.BaudRate == 7200) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_9600) {
		this->m_cbComBaud.InsertString(index, _T("9600"));
		if (dcb.BaudRate == 9600) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_14400) {
		this->m_cbComBaud.InsertString(index, _T("14400"));
		if (dcb.BaudRate == 14400) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_19200) {
		this->m_cbComBaud.InsertString(index, _T("19200"));
		if (dcb.BaudRate == 19200) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_38400) {
		this->m_cbComBaud.InsertString(index, _T("38400"));
		if (dcb.BaudRate == 38400) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_56K) {
		this->m_cbComBaud.InsertString(index, _T("56000"));
		if (dcb.BaudRate == 56000) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_57600) {
		this->m_cbComBaud.InsertString(index, _T("57600"));
		if (dcb.BaudRate == 57600) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_115200) {
		this->m_cbComBaud.InsertString(index, _T("115200"));
		if (dcb.BaudRate == 115200) {
			sel = index;
		}
		index++;
	}
	if (commProp.dwSettableBaud & BAUD_128K) {
		this->m_cbComBaud.InsertString(index, _T("128000"));
		if (dcb.BaudRate == 128000) {
			sel = index;
		}
		index++;
	}

	//add new and select the correspond cbBaud one;
	this->m_cbComBaud.SetCurSel(sel);

	//initialize parity;
	this->m_cbComParity.ResetContent();
	index = 0;
	if (commProp.wSettableStopParity & PARITY_NONE) {
		this->m_cbComParity.InsertString(index, _T("None"));
		if (dcb.Parity == NOPARITY) {//DCB parameter is different from COMMPROP, stupid MS;
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableStopParity & PARITY_ODD) {
		this->m_cbComParity.InsertString(index, _T("Odd"));
		if (dcb.Parity == ODDPARITY) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableStopParity & PARITY_EVEN) {
		this->m_cbComParity.InsertString(index, _T("Even"));
		if (dcb.Parity == EVENPARITY) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableStopParity & PARITY_MARK) {
		this->m_cbComParity.InsertString(index, _T("Mark"));
		if (dcb.Parity == MARKPARITY) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableStopParity & PARITY_SPACE) {
		this->m_cbComParity.InsertString(index, _T("Space"));
		if (dcb.Parity == SPACEPARITY) {
			sel = index;
		}
		index++;
	}

	this->m_cbComParity.SetCurSel(sel);

	//initialize stop bits;
	this->m_cbComStopbit.ResetContent();
	index = 0;
	if (commProp.wSettableStopParity & STOPBITS_10) {
		this->m_cbComStopbit.InsertString(index, _T("1"));
		if (dcb.StopBits == ONESTOPBIT) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableStopParity & STOPBITS_15) {
		this->m_cbComStopbit.InsertString(index, _T("1.5"));
		if (dcb.StopBits == ONE5STOPBITS) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableStopParity & STOPBITS_20) {
		this->m_cbComStopbit.InsertString(index, _T("2"));
		if (dcb.StopBits == TWOSTOPBITS) {
			sel = index;
		}
		index++;
	}
	this->m_cbComStopbit.SetCurSel(sel);


	//init data bits;
	this->m_cbComDataBits.ResetContent();
	index = 0;
	if (commProp.wSettableData & DATABITS_5) {
		this->m_cbComDataBits.InsertString(index, _T("5"));
		if (dcb.ByteSize == 5) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableData & DATABITS_6) {
		this->m_cbComDataBits.InsertString(index, _T("6"));
		if (dcb.ByteSize == 6) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableData & DATABITS_7) {
		this->m_cbComDataBits.InsertString(index, _T("7"));
		if (dcb.ByteSize == 7) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableData & DATABITS_8) {
		this->m_cbComDataBits.InsertString(index, _T("8"));
		if (dcb.ByteSize == 8) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableData & DATABITS_16) {
		this->m_cbComDataBits.InsertString(index, _T("16"));
		if (dcb.ByteSize == 16) {
			sel = index;
		}
		index++;
	}
	if (commProp.wSettableData & DATABITS_16X) {
		this->m_cbComDataBits.InsertString(index, _T("Special wide"));
		TRACE(_T("Larger than 16 bits data is not supported in SerialPortxjDll \n"));
	}
	this->m_cbComDataBits.SetCurSel(sel);

	return true;
}
int CDlgSerialPortSetup4MegEeg::initSPdcb2DlgCtl()
{

	this->m_cbComBaud.ResetContent();	//should first remove the old;
	this->m_cbComBaud.AddString(_T("75"));
	this->m_cbComBaud.AddString(_T("110"));
	this->m_cbComBaud.AddString(_T("134.5"));
	this->m_cbComBaud.AddString(_T("150"));
	this->m_cbComBaud.AddString(_T("300"));
	this->m_cbComBaud.AddString(_T("600"));
	this->m_cbComBaud.AddString(_T("1200"));
	this->m_cbComBaud.AddString(_T("1800"));
	this->m_cbComBaud.AddString(_T("2400"));
	this->m_cbComBaud.AddString(_T("4800"));
	this->m_cbComBaud.AddString(_T("7200"));
	this->m_cbComBaud.AddString(_T("9600"));
	this->m_cbComBaud.AddString(_T("14400"));
	this->m_cbComBaud.AddString(_T("19200"));
	this->m_cbComBaud.AddString(_T("38400"));
	this->m_cbComBaud.AddString(_T("56000"));
	this->m_cbComBaud.AddString(_T("57600"));
	this->m_cbComBaud.AddString(_T("115200"));
	this->m_cbComBaud.AddString(_T("128000"));
	this->m_cbComBaud.SetCurSel(17);//add new and select the correspond cbBaud one;


	//initialize parity;
	this->m_cbComParity.ResetContent();
	this->m_cbComParity.AddString(_T("None"));
	this->m_cbComParity.AddString(_T("Odd"));
	this->m_cbComParity.AddString(_T("Even"));
	this->m_cbComParity.AddString(_T("Mark"));
	this->m_cbComParity.AddString(_T("Space"));
	this->m_cbComParity.SetCurSel(0);

	//initialize stop bits;
	this->m_cbComStopbit.ResetContent();
	this->m_cbComStopbit.AddString(_T("1"));
	this->m_cbComStopbit.AddString(_T("1.5"));
	this->m_cbComStopbit.AddString(_T("2"));
	this->m_cbComStopbit.SetCurSel(0);


	//init data bits;
	this->m_cbComDataBits.ResetContent();
	this->m_cbComDataBits.AddString(_T("5"));
	this->m_cbComDataBits.AddString(_T("6"));
	this->m_cbComDataBits.AddString(_T("7"));
	this->m_cbComDataBits.AddString(_T("8"));
	this->m_cbComDataBits.AddString(_T("16"));
	this->m_cbComDataBits.AddString(_T("Special wide"));
	this->m_cbComDataBits.SetCurSel(3);

	return true;
}

BOOL CDlgSerialPortSetup4MegEeg::OnInitDialog()
{
	CDialog::OnInitDialog();
	this->SetIcon(::AfxGetApp()->LoadIcon(IDI_ICON_SERIAL), true);

	int si = 0;
	this->m_cbPortName.ResetContent();
	for (int i = 0; i<NUM_PORTNAME; i++) {
		this->m_cbPortName.AddString(m_aPortName[i]);
		if (this->m_pSerialPortxj4Default->isOpen()) {
			CString s = this->m_pSerialPortxj4Default->m_stCurrentPortName;
			if (!s.CompareNoCase(m_aPortName[i])) {
				si = i;
			}
		}
	}
	this->m_cbPortName.SetCurSel(si);


	this->initSPdcb2DlgCtl();
	this->updateUI();
	if (this->m_pSerialPortxj4Default) {
		this->m_uCommEvtWaitTime = this->m_pSerialPortxj4Default->m_uCommEvtWaitTime;
	}

	this->UpdateData(FALSE);
	m_uTimeId4checkCom = this->SetTimer(TIME_EVT_CHECK_SP, m_nTime4checkCom, NULL);

	return TRUE;   
}

int CDlgSerialPortSetup4MegEeg::setCtlData2SPdcb()
{
	//check condition;
	if (!this->m_pSerialPortxj4Default) {
		return false;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		return false;
	}

	//Get default setting;
	DCB dcb;
	if (!this->m_pSerialPortxj4Default->getDCB(&dcb)) {
		this->m_srSPInfo += "Get communication device DCB error \n";
		this->UpdateData(false);
		return false;
	}
	//initialize baud;
	CString sBaud;
	this->m_cbComBaud.GetWindowText(sBaud);
	if (!sBaud.CompareNoCase(_T("75"))) {
		dcb.BaudRate = 75;
	} else if (!sBaud.CompareNoCase(_T("110"))) {
		dcb.BaudRate = 110;
	} else if (!sBaud.CompareNoCase(_T("134.5"))) {
		dcb.BaudRate = (DWORD)134.5;
	} else if (!sBaud.CompareNoCase(_T("150"))) {
		dcb.BaudRate = 150;
	} else if (!sBaud.CompareNoCase(_T("300"))) {
		dcb.BaudRate = 300;
	} else if (!sBaud.CompareNoCase(_T("600"))) {
		dcb.BaudRate = 600;
	} else if (!sBaud.CompareNoCase(_T("1200"))) {
		dcb.BaudRate = 1200;
	} else if (!sBaud.CompareNoCase(_T("1800"))) {
		dcb.BaudRate = 1800;
	} else if (!sBaud.CompareNoCase(_T("2400"))) {
		dcb.BaudRate = 2400;
	} else if (!sBaud.CompareNoCase(_T("4800"))) {
		dcb.BaudRate = 4800;
	} else if (!sBaud.CompareNoCase(_T("7200"))) {
		dcb.BaudRate = 7200;
	} else if (!sBaud.CompareNoCase(_T("9600"))) {
		dcb.BaudRate = 9600;
	} else if (!sBaud.CompareNoCase(_T("14400"))) {
		dcb.BaudRate = 14400;
	} else if (!sBaud.CompareNoCase(_T("19200"))) {
		dcb.BaudRate = 19200;
	} else if (!sBaud.CompareNoCase(_T("38400"))) {
		dcb.BaudRate = 38400;
	} else if (!sBaud.CompareNoCase(_T("56000"))) {
		dcb.BaudRate = 56000;
	} else if (!sBaud.CompareNoCase(_T("57600"))) {
		dcb.BaudRate = 57600;
	} else if (!sBaud.CompareNoCase(_T("115200"))) {
		dcb.BaudRate = 115200;
	} else if (!sBaud.CompareNoCase(_T("128000"))) {
		dcb.BaudRate = 115200;
	} else if (0 == sBaud.CompareNoCase(_T("128000"))) {
		dcb.BaudRate = CBR_128000;
	} else if (0 == sBaud.CompareNoCase(_T("256000"))){
		dcb.BaudRate = CBR_256000;
 	} else {
		CString temp;
		temp.Format(_T("Unsupported baud:%s"), sBaud);
		::AfxMessageBox(temp);
	}

	//Initialize Data bits;
	CString sDataBits;
	this->m_cbComDataBits.GetWindowText(sDataBits);
	if (!sDataBits.CompareNoCase(_T("5"))) {
		dcb.ByteSize = 5;
	} else if (!sDataBits.CompareNoCase(_T("6"))) {
		dcb.ByteSize = 6;
	} else if (!sDataBits.CompareNoCase(_T("7"))) {
		dcb.ByteSize = 7;
	} else if (!sDataBits.CompareNoCase(_T("8"))) {
		dcb.ByteSize = 8;
	} else if (!sDataBits.CompareNoCase(_T("16"))) {
		dcb.ByteSize = 16;
	} else if (!sDataBits.CompareNoCase(_T("16"))) {
		dcb.ByteSize = 16;
	} else {
		CString temp;
		temp.Format(_T("Unsupported Databits:%s"), sDataBits);
		::AfxMessageBox(temp);
	}

	//initialize parity;
	CString sParity;
	this->m_cbComParity.GetWindowText(sParity);
	if (!sParity.CompareNoCase(_T("None"))) {
		dcb.Parity = NOPARITY;
	} else if (!sParity.CompareNoCase(_T("Odd"))) {
		dcb.Parity = ODDPARITY;
	} else if (!sParity.CompareNoCase(_T("Even"))) {
		dcb.Parity = EVENPARITY;
	} else if (!sParity.CompareNoCase(_T("Mark"))) {
		dcb.Parity = MARKPARITY;
	} else if (!sParity.CompareNoCase(_T("Space"))) {
		dcb.Parity = SPACEPARITY;
	} else {
		CString temp;
		temp.Format(_T("Unsupported parity:%s"), sParity);
		::AfxMessageBox(temp);
	}

	//initialize stop bit;
	CString sStopBit;
	this->m_cbComStopbit.GetWindowText(sStopBit);
	if (!sStopBit.CompareNoCase(_T("1"))) {
		dcb.StopBits = ONESTOPBIT;
	} else if (!sStopBit.CompareNoCase(_T("1.5"))) {
		dcb.StopBits = ONE5STOPBITS;
	} else if (!sStopBit.CompareNoCase(_T("2"))) {
		dcb.StopBits = TWOSTOPBITS;
	} else {
		CString temp;
		temp.Format(_T("Unsupported stop bits:%s"), sStopBit);
		::AfxMessageBox(temp);
	}

	if (!this->m_pSerialPortxj4Default->setDCB(&dcb)) {
		this->m_srSPInfo += _T("Set communication device DCB error \n");
		this->UpdateData(false);
		return false;
	} else {
		this->m_srSPInfo += _T("Set communication device DCB ok \n");
		this->UpdateData(false);
	}

	return true;
}



void CDlgSerialPortSetup4MegEeg::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent) {
		case  TIME_EVT_CHECK_SP:
			{
				if (this->m_pSerialPortxj4Default) {
					if (this->m_pSerialPortxj4Default->isOpen()) {
						this->UpdateData();

						this->m_staticSPLog.Invalidate();

						//update modem status;
						if (this->m_pdlgSPcomstate) {
							this->m_pdlgSPcomstate->refreshSPInfo();
						}

						BOOL bNew = false;
						//update log;
						if (!this->m_pSerialPortxj4Default->m_strEvtWaitLog.IsEmpty()) {
							//if(this->m_srSPInfo.GetLength() > 1024) this->m_srSPInfo.Empty();
							this->m_srSPInfo += this->m_pSerialPortxj4Default->m_sEvtW;
							//this->m_srSPInfo = this->m_pSerialPortxj4Default->m_sEvtW;
							this->m_pSerialPortxj4Default->m_sEvtW.Empty();

							bNew = true;
						}

						//update received data;
						//this->m_pSerialPortxj4Default->readPort2string();//moved to event monitoring;
						if (!this->m_pSerialPortxj4Default->m_sReadData.IsEmpty()) {
							//this->m_sReceivData += "\n"; // new line;
							this->m_sReceivData += this->m_pSerialPortxj4Default->m_sReadData;
							this->m_pSerialPortxj4Default->m_sReadData.Empty();
							bNew = true;
						}
						/**/

						if (bNew) this->UpdateData(false);
					}
				}
			}
			break;
		default:
			;
	}

	CDialog::OnTimer(nIDEvent);
}

void CDlgSerialPortSetup4MegEeg::OnBtnCommunicateState()
{
	//check condition;
	if (!this->m_pSerialPortxj4Default) {
		::AfxMessageBox(_T("Please open one port first"));
		return;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		return;
	}

	if (this->m_pdlgSPcomstate) {
		delete this->m_pdlgSPcomstate;
		this->m_pdlgSPcomstate = NULL;
	}
	this->m_pdlgSPcomstate = new CDlgSPcomstate();
	this->m_pdlgSPcomstate->m_bCom4MegEeg = true;// this->m_pSerialPortxj4Default;
	this->m_pdlgSPcomstate->m_pSerialPortxj4Default = NULL;// this->m_pSerialPortxj4Default;
	this->m_pdlgSPcomstate->m_pMegSerialPort06ReadOL = this->m_pSerialPortxj4Default;

	this->m_pdlgSPcomstate->Create(IDD_SP_COM_MODEM_STATE, NULL);
	this->m_pdlgSPcomstate->ShowWindow(SW_SHOW);

	return;
}

void CDlgSerialPortSetup4MegEeg::OnBtnCommunicateTime()
{
	CDlgSPtimeoutSet ts;
	ts.m_pSerialPortxj4Default = NULL;// this->m_pSerialPortxj4Default;
	ts.m_pMegSerialPort06ReadOL = this->m_pSerialPortxj4Default;
	ts.m_bSerialPort4MegEeg = true;

	if (IDOK == ts.DoModal()) {
		return;
	}
	return;
}



void CDlgSerialPortSetup4MegEeg::OnBtnUpdate()
{
	if (this->setCtlData2SPdcb()) {
		CString s, s0, s1, s2, s3;
		DCB dcb;
		this->m_pSerialPortxj4Default->getDCB(&dcb);
		s.Format(_T("Baud rate:%d \n"), dcb.BaudRate);
		s0.Format(_T("Data byte size:%d \n"), dcb.ByteSize);

		s1.Format(_T("Stop bits:%d \n"), dcb.StopBits);

		switch (dcb.Parity) {
			case NOPARITY:
				s2 = "No parity \n";
				break;
			case EVENPARITY:
				s2 = "Even parity \n";
				break;
			case ODDPARITY:
				s2 = "Odd parity \n";
				break;
			case MARKPARITY:
				s2 = "Mark parity \n";
				break;
			case SPACEPARITY:
				s2 = "Space parity \n";
				break;
		}

		if (dcb.fParity) {
			s3 = "Serial port parity check: true \n";
		} else {
			s3 = "Serial port parity check: false \n";
		}

		this->m_srSPInfo += (s + s0 + s1 + s2 + s3);

	} else {
		this->m_srSPInfo += "Set new serial port parameters failed \n";
	}

	this->UpdateData(false);
}

void CDlgSerialPortSetup4MegEeg::OnBtnCleanLog()
{
	this->m_srSPInfo.Empty();

	this->UpdateData(false);
}

void CDlgSerialPortSetup4MegEeg::OnBtnComprop()
{
	if (this->m_pSerialPortxj4Default) {
		if (!this->m_pSerialPortxj4Default->isOpen()) {
			::AfxMessageBox(_T("Please open one serial port first"));
			return;
		}

		if (!this->m_pSerialPortxj4Default->getCommProperties()) {
			this->m_srSPInfo += "Get communication device properties error \n";
			this->UpdateData(false);
		}
	}
}

int CDlgSerialPortSetup4MegEeg::updateUI()
{
	//update user interfaces

	//setting;
	if (this->m_pSerialPortxj4Default->isOpen()) {
		this->m_cbPortName.EnableWindow(false);
		this->m_comOpen.EnableWindow(false);
		this->m_comClose.EnableWindow();
		//disable
		this->m_cbComBaud.EnableWindow(false);
		this->m_cbComDataBits.EnableWindow(false);
		this->m_cbComParity.EnableWindow(false);
		this->m_cbComStopbit.EnableWindow(false);
		this->m_btnComProp.EnableWindow(false);
		this->GetDlgItem(IDC_BTN_UPDATE)->EnableWindow(false);

	} else {
		this->m_cbPortName.EnableWindow();
		this->m_comOpen.EnableWindow();
		this->m_comClose.EnableWindow(false);

		//enable
		this->m_cbComBaud.EnableWindow();
		this->m_cbComDataBits.EnableWindow();
		this->m_cbComParity.EnableWindow();
		this->m_cbComStopbit.EnableWindow();
		this->m_btnComProp.EnableWindow();
		this->GetDlgItem(IDC_BTN_UPDATE)->EnableWindow();
	}

	return true;
}

void CDlgSerialPortSetup4MegEeg::OnBtnFlowctl()
{
	if (!this->m_pSerialPortxj4Default) {
		::AfxMessageBox(_T("Please open serial port first"));
		return;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		::AfxMessageBox(_T("Please open serial port first"));
		return;
	}

	CDlgSerialPortFlowCtl spFC;
	spFC.m_pSerialPortxj4Default = NULL;
	spFC.m_bSerialPort4MegEeg = true;
	spFC.m_pMegSerialPort06ReadOL = this->m_pSerialPortxj4Default;
	if (IDOK == spFC.DoModal()) {

	}
}

BOOL CDlgSerialPortSetup4MegEeg::DestroyWindow()
{
	if (this->m_pdlgSPcomstate) {
		delete this->m_pdlgSPcomstate;
		this->m_pdlgSPcomstate = NULL;
	}
	if (this->m_pDlgSPwaitEvtLog) {
		delete this->m_pDlgSPwaitEvtLog;
		this->m_pDlgSPwaitEvtLog = NULL;
	}

	return CDialog::DestroyWindow();
}

void CDlgSerialPortSetup4MegEeg::OnBtnEvtmask()
{
	if (!this->m_pSerialPortxj4Default) {
		::AfxMessageBox(_T("Please open serial port first"));
		return;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		::AfxMessageBox(_T("Please open serial port first"));
		return;
	}

	CDlgSPevtMask em;
	em.m_pSerialPortxj4Default = NULL;
	em.m_bSerialPort4MegEeg = true;
	em.m_pMegSerialPort06ReadOL = this->m_pSerialPortxj4Default;

	if (IDOK == em.DoModal()) {
		return;
	}
	return;
}

void CDlgSerialPortSetup4MegEeg::OnBtnEvtlog()
{
	//check condition;
	if (!this->m_pSerialPortxj4Default) {
		::AfxMessageBox(_T("Please open one port first"));
		return;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		::AfxMessageBox(_T("Please open one port first"));
		return;
	}


	//show event log window;
	if (this->m_pDlgSPwaitEvtLog) {
		delete this->m_pDlgSPwaitEvtLog;
		this->m_pDlgSPwaitEvtLog = NULL;
	}
	this->m_pDlgSPwaitEvtLog = new CDlgSPwaitEvtLog();
	this->m_pDlgSPwaitEvtLog->m_pSerialPortxj4Default = NULL;
	this->m_pDlgSPwaitEvtLog->m_bSerialPort4MegEeg = true;
	this->m_pDlgSPwaitEvtLog->m_pMegSerialPort06ReadOL = this->m_pSerialPortxj4Default;

	this->m_pDlgSPwaitEvtLog->Create(IDD_SP_EVENT_WAIT_LOG, NULL);
	this->m_pDlgSPwaitEvtLog->ShowWindow(SW_SHOW);

}


void CDlgSerialPortSetup4MegEeg::OnBtnSendFile()
{
	//check condition;
	if (!this->m_pSerialPortxj4Default) {
		::AfxMessageBox(_T("Please open one port first"));
		return;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		return;
	}

	//open file;
	this->m_pSerialPortxj4Default->writeFile();

	return;

}

void CDlgSerialPortSetup4MegEeg::OnBtnSendCmd()
{
	//check condition;
	if (!this->m_pSerialPortxj4Default) {
		::AfxMessageBox(_T("Please open one port first"));
		return;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		return;
	}

	this->UpdateData();

	if (this->m_sCommand.GetLength() >= 1) {
		this->m_pSerialPortxj4Default->m_sWriteData = this->m_sCommand;
		this->m_pSerialPortxj4Default->writeString2Port();
		this->m_sCommand.Empty();
		this->UpdateData(false);
	}

}

void CDlgSerialPortSetup4MegEeg::OnBtnReceiveFile()
{
	//check condition;
	if (!this->m_pSerialPortxj4Default) {
		::AfxMessageBox(_T("Please open one port first"));
		return;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		return;
	}

	//open file;
	static TCHAR szFilter[] = _T("Text Files(*.txt)|*.txt|All Files(*.*)|*.*||");

	CFileDialog FileDlg(FALSE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter);

	if (FileDlg.DoModal() != IDOK) return;

	CString path = FileDlg.GetFileName();

	//check file end;
	int ipl = path.GetLength();
	if (path.Find(_T(".txt"), ipl - 4) == -1) {
		path += ".txt";
	}

	CString strName = FileDlg.GetFileName();

	CFile file;
	CString s;
	try {
		if (!file.Open(path, CFile::modeReadWrite | CFile::modeCreate)) {
			s.Format(_T("Open file:%s error"), strName);
			AfxMessageBox(s);
			return;
		}

		//Empty old;
		if (this->m_sReceivData.GetLength() >= 1) {
			file.Write((LPVOID)(LPCTSTR)this->m_sReceivData, this->m_sReceivData.GetLength());
			file.Flush();
		}

		file.Close();
	} catch (...) {
		file.Close();
		s.Format(_T("Read file:%s error"), strName);
		::AfxMessageBox(s);
		return;
	}

	return;
}

void CDlgSerialPortSetup4MegEeg::OnBtnStopSending()
{
	//check condition;
	if (!this->m_pSerialPortxj4Default) {
		::AfxMessageBox(_T("Please open one port first"));
		return;
	}
	if (!this->m_pSerialPortxj4Default->isOpen()) {
		return;
	}

	//currently, not setting;

}


void CDlgSerialPortSetup4MegEeg::OnBnClickedOk()
{
	if (this->m_pSerialPortxj4Default) {
		this->UpdateData();
		if (this->m_pSerialPortxj4Default->isOpen()) {
			if (IDYES == ::AfxMessageBox(_T("Would you like to close the open port?"), MB_YESNO)) {
				this->OnBtnComClose();
			}
			this->m_pSerialPortxj4Default->monitPortEvtEnd();
		}
		this->m_pSerialPortxj4Default->setHardwareHandshaking(this->m_bHardwareShaking);
		this->m_pSerialPortxj4Default->m_ulSerBreakDelay = this->m_uResetWaitTime;
	}

	CDialog::OnOK();
}

void CDlgSerialPortSetup4MegEeg::OnBnClickedBtnAppy()
{
	if (this->m_pSerialPortxj4Default) {
		this->UpdateData();
		this->m_pSerialPortxj4Default->setHardwareHandshaking(this->m_bHardwareShaking);
		this->m_pSerialPortxj4Default->m_ulSerBreakDelay = this->m_uResetWaitTime;
	}
}

void CDlgSerialPortSetup4MegEeg::OnBnClickedBtnCancel()
{
	if (this->m_pSerialPortxj4Default) {
		this->UpdateData();
		if (this->m_pSerialPortxj4Default->isOpen()) {
			if (IDYES == ::AfxMessageBox(_T("Would you like to close the open port?"), MB_YESNO)) {
				this->OnBtnComClose();
			}
			this->m_pSerialPortxj4Default->monitPortEvtEnd();
		}
		this->m_pSerialPortxj4Default->setHardwareHandshaking(this->m_bHardwareShaking);
		this->m_pSerialPortxj4Default->m_ulSerBreakDelay = this->m_uResetWaitTime;
	}

	CDialog::OnCancel();
}

void CDlgSerialPortSetup4MegEeg::OnBnClickedBtnCleanReceiveData()
{
	this->m_sReceivData.Empty();
	this->UpdateData(false);
}

void CDlgSerialPortSetup4MegEeg::OnEnChangeEditCommevtWaitTime()
{

	this->UpdateData();
	if (this->m_uCommEvtWaitTime < 0) {
		this->m_uCommEvtWaitTime = 0;
	}
	this->UpdateData(false);

	// TODO:  Add your control notification handler code here
}

void CDlgSerialPortSetup4MegEeg::OnBnClickedBtnSaveReceiveData()
{
	if (this->m_sReceivData.IsEmpty()) {
		::AfxMessageBox(_T("No data"));
		return;
	}
	TCHAR szFilter[] = _T("Text file (*.doc)|*.doc|All Files(*.*)|*.*||");
	CFileDialog fileDlg(FALSE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter);
	if (fileDlg.DoModal() != IDOK) return;

	CString m_sFilePath = fileDlg.GetPathName();
	if (-1 == m_sFilePath.Find(_T(".doc"))) {
		if (-1 == m_sFilePath.Find(_T(".doc"))) {
			m_sFilePath += _T(".doc");
		}
	}

	CFile f;
	CFileException e;
	if (!f.Open(m_sFilePath, CFile::modeCreate | CFile::modeWrite, &e)) {
		::AfxMessageBox(_T("File can not be opened!"));
		return;
	}
	f.Write((LPVOID)(LPCTSTR)m_sReceivData, m_sReceivData.GetLength());
	f.Flush();
	f.Close();


}



void CDlgSerialPortSetup4MegEeg::OnPortsOpenAllPorts()
{
	// TODO: Add your command handler code here
}
