// DlgSerialPortFlowCtl.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgSerialPortFlowCtl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgSerialPortFlowCtl dialog


CDlgSerialPortFlowCtl::CDlgSerialPortFlowCtl(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSerialPortFlowCtl::IDD, pParent)
	, m_pMegSerialPort06ReadOL(NULL)
	, m_bSerialPort4MegEeg(0)
{
	//{{AFX_DATA_INIT(CDlgSerialPortFlowCtl)
	m_dwXOffLimit = 0;
	m_dwXOnLimit = 0;
	m_cXOff = 0;
	m_cXOn = 0;
	//}}AFX_DATA_INIT

	this->m_pSerialPortxj4Default = NULL;
}


void CDlgSerialPortFlowCtl::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgSerialPortFlowCtl)
	DDX_Control(pDX, IDC_CHECK_SFC_SEND_XOFF, m_ckTxSendXOff);
	DDX_Control(pDX, IDC_CHECK_SFC_XON_OFF_OUT, m_ckXOnOffOut);
	DDX_Control(pDX, IDC_CHECK_SFC_XON_OFF_IN, m_ckXOnOffIn);
	DDX_Control(pDX, IDC_CHECK_HFC_DSR_SENSITIVITY, m_ckDSRsensitivity);
	DDX_Control(pDX, IDC_CHECK_HFC_DSR, m_ckDSR);
	DDX_Control(pDX, IDC_CHECK_HFC_CTS, m_ckCTS);
	DDX_Control(pDX, IDC_COMBO_HFC_RTS, m_cbRTS);
	DDX_Control(pDX, IDC_COMBO_HFC_DTR, m_cbDTR);
	DDX_Text(pDX, IDC_EDIT_SFC_XOFF_LIMIT, m_dwXOffLimit);
	DDX_Text(pDX, IDC_EDIT_SFC_XON_LIMIT, m_dwXOnLimit);
	DDX_Text(pDX, IDC_EDIT_SFC_XOFF_CHAR, m_cXOff);
	DDX_Text(pDX, IDC_EDIT_SFC_XON_CHAR, m_cXOn);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgSerialPortFlowCtl, CDialog)
	//{{AFX_MSG_MAP(CDlgSerialPortFlowCtl)
	ON_BN_CLICKED(IDC_BTN_RTS_CTS, OnBtnRtsCts)
	ON_BN_CLICKED(IDC_BTN_DTR_DSR, OnBtnDtrDsr)
	ON_BN_CLICKED(IDC_BTN_XONOFF, OnBtnXonoff)
	ON_BN_CLICKED(IDC_BTN_NONE, OnBtnNone)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgSerialPortFlowCtl message handlers

BOOL CDlgSerialPortFlowCtl::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	this->getSPDcb2DlgData();

	this->UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgSerialPortFlowCtl::OnBtnRtsCts() 
{
	COMMPROP commProp;
	DCB dcb;
	if (m_bSerialPort4MegEeg) {
		//check condition;
		if (!this->m_pMegSerialPort06ReadOL) {
			return;
		}
		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			return;
		}
		//clean;
		this->OnBtnNone();

		//Get default setting;
		if (!this->m_pMegSerialPort06ReadOL->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return;
		}

		//Get default properties;
		if (!this->m_pMegSerialPort06ReadOL->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
			return;
		}
	} else {
		//check condition;
		if (!this->m_pSerialPortxj4Default) {
			return;
		}
		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			return;
		}
		//clean;
		this->OnBtnNone();

		//Get default setting;
		if (!this->m_pSerialPortxj4Default->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return;
		}

		//Get default properties;
		if (!this->m_pSerialPortxj4Default->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
			return;
		}
	}


	//check if support CTS/RTS, and set CTS;
	if(commProp.dwProvCapabilities & PCF_RTSCTS){
		this->m_ckCTS.EnableWindow(true);//support CTS;
		this->m_ckCTS.SetCheck(true);//CTS (clear-to-send) signal is used to monitor for output flow control
	}else{//not support CTS/RTS;
		this->m_ckCTS.EnableWindow(false);
	}

	//initial flow control, and set RTS;
	this->m_cbRTS.ResetContent();
	if(commProp.dwProvCapabilities & PCF_RTSCTS){
		this->m_cbRTS.EnableWindow(true);//support RTS;
		int index = 0;
		int sel = 0;
		this->m_cbRTS.InsertString(index ,_T("Disable"));
		index++;
		this->m_cbRTS.InsertString(index ,_T("Enable"));
		if(commProp.dwSettableParams & SP_HANDSHAKING){//set serial port handshaking;
			index++;
			this->m_cbRTS.InsertString(index ,_T("Handshake"));
			if(dcb.fRtsControl & RTS_CONTROL_HANDSHAKE){
				sel = index;
			}
		}
		index++;
		this->m_cbRTS.InsertString(index ,_T("Toggle"));
		this->m_cbRTS.SetCurSel(sel);
	}else{//not support CTS/RTS;
		this->m_cbRTS.EnableWindow(false);
	}
	
	this->UpdateData(false);
	
}

void CDlgSerialPortFlowCtl::OnBtnDtrDsr() 
{
	COMMPROP commProp;
	DCB dcb;
	if (m_bSerialPort4MegEeg) {
		//check condition;
		if (!this->m_pMegSerialPort06ReadOL) {
			return;
		}
		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			return;
		}
		//clean;
		this->OnBtnNone();

		//Get default setting;
		if (!this->m_pMegSerialPort06ReadOL->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return;
		}

		//Get default properties;
		if (!this->m_pMegSerialPort06ReadOL->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
			return;
		}

	} else {
		//check condition;
		if (!this->m_pSerialPortxj4Default) {
			return;
		}
		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			return;
		}
		//clean;
		this->OnBtnNone();

		//Get default setting;
		if (!this->m_pSerialPortxj4Default->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return;
		}

		//Get default properties;
		if (!this->m_pSerialPortxj4Default->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
			return;
		}
	}


	//check if support DTR (data-terminal-ready)/DSR (data-set-ready) supported, set DSR
	if(commProp.dwProvCapabilities & PCF_DTRDSR){
		this->m_ckDSR.EnableWindow(true);//support DSR;
		this->m_ckDSR.SetCheck(true);//DSR  (data-set-ready) signal is used to monitor for output flow control
	}else{//not support DTR/DSR 
		this->m_ckDSR.EnableWindow(false);
	}

	//check if support DTR (data-terminal-ready)/DSR (data-set-ready) supported, set DTR;
	this->m_cbDTR.ResetContent();
	if(commProp.dwProvCapabilities & PCF_DTRDSR){
		this->m_cbDTR.EnableWindow(true);//support RTS;
		int index = 0;
		int sel = 0;
		this->m_cbDTR.InsertString(index ,_T("Disable"));
		index++;
		this->m_cbDTR.InsertString(index ,_T("Enable"));

		if(commProp.dwSettableParams & SP_HANDSHAKING){//set serial port handshaking;
			index++;
			this->m_cbDTR.InsertString(index ,_T("Handshake"));
			sel = index;
		}

		this->m_cbDTR.SetCurSel(sel);

	}else{//not support CTS/RTS;
		this->m_cbDTR.EnableWindow(false);
	}

	this->UpdateData(false);
	
}

void CDlgSerialPortFlowCtl::OnBtnXonoff() 
{
	DCB dcb;
	COMMPROP commProp;

	if (m_bSerialPort4MegEeg) {
		//check condition;
		if (!this->m_pMegSerialPort06ReadOL) {
			return;
		}
		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			return;
		}

		//clean;
		this->OnBtnNone();

		//Get default setting;
		if (!this->m_pMegSerialPort06ReadOL->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return;
		}

		//Get default properties;
		if (!this->m_pMegSerialPort06ReadOL->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
			return;
		}
	} else {
		//check condition;
		if (!this->m_pSerialPortxj4Default) {
			return;
		}
		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			return;
		}

		//clean;
		this->OnBtnNone();

		//Get default setting;
		if (!this->m_pSerialPortxj4Default->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return;
		}

		//Get default properties;
		if (!this->m_pSerialPortxj4Default->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
			return;
		}
	}

	/////******solftware flow control ***********//
	if(commProp.dwProvCapabilities & PCF_XONXOFF){
		this->m_ckXOnOffIn.EnableWindow(true);
		this->m_ckXOnOffOut.EnableWindow(true);

		//set XOnOff value;
		this->m_ckXOnOffIn.SetCheck(true);
		this->m_ckXOnOffOut.SetCheck(true);
	}else{
		this->m_ckXOnOffIn.EnableWindow(false);
		this->m_ckXOnOffOut.EnableWindow(false);
	}

	this->m_ckTxSendXOff.SetCheck(dcb.fTXContinueOnXoff);
	this->m_dwXOffLimit = dcb.XoffLim;// commProp.dwCurrentRxQueue - dcb.XoffLim; //calculate with special;
	this->m_dwXOnLimit = dcb.XonLim;
	this->m_cXOff = (BYTE)dcb.XoffChar;
	this->m_cXOn = (BYTE)dcb.XonChar;

	this->UpdateData(false);

}

void CDlgSerialPortFlowCtl::OnBtnNone() 
{

		COMMPROP commProp;
		DCB dcb;
	if (m_bSerialPort4MegEeg) {

		//check condition;
		if (!this->m_pMegSerialPort06ReadOL) {
			return;
		}
		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			return;
		}
		//Get default setting;
		if (!this->m_pMegSerialPort06ReadOL->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return;
		}

		//Get default properties;
		if (!this->m_pMegSerialPort06ReadOL->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
			return;
		}
	} else {
		//check condition;
		if (!this->m_pSerialPortxj4Default) {
			return;
		}
		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			return;
		}
		//Get default setting;
		if (!this->m_pSerialPortxj4Default->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return;
		}

		//Get default properties;
		if (!this->m_pSerialPortxj4Default->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
			return;
		}
	}


	//check if support CTS/RTS, and set CTS;
	if(commProp.dwProvCapabilities & PCF_RTSCTS){
		this->m_ckCTS.EnableWindow(true);//support CTS;
		this->m_ckCTS.SetCheck(false);//CTS (clear-to-send) signal is used to monitor for output flow control
	}else{//not support CTS/RTS;
		this->m_ckCTS.EnableWindow(false);
	}

	//initial flow control, and set RTS;
	this->m_cbRTS.ResetContent();
	if(commProp.dwProvCapabilities & PCF_RTSCTS){
		this->m_cbRTS.EnableWindow(true);//support RTS;
		int index = 0;
		int sel = 1;
		this->m_cbRTS.InsertString(index ,_T("Disable"));
		index++;
		this->m_cbRTS.InsertString(index ,_T("Enable"));
		index++;
		this->m_cbRTS.InsertString(index ,_T("Handshake"));
		index++;
		this->m_cbRTS.InsertString(index ,_T("Toggle"));
		this->m_cbRTS.SetCurSel(sel);
	}else{//not support CTS/RTS;
		this->m_cbRTS.EnableWindow(false);
	}


	//check if support DTR (data-terminal-ready)/DSR (data-set-ready) supported, set DSR
	if(commProp.dwProvCapabilities & PCF_DTRDSR){
		this->m_ckDSR.EnableWindow(true);//support DSR;
		this->m_ckDSR.SetCheck(false);//DSR  (data-set-ready) signal is used to monitor for output flow control
	}else{//not support DTR/DSR 
		this->m_ckDSR.EnableWindow(false);
	}

	//check if support DTR (data-terminal-ready)/DSR (data-set-ready) supported, set DTR;
	this->m_cbDTR.ResetContent();
	if(commProp.dwProvCapabilities & PCF_DTRDSR){
		this->m_cbDTR.EnableWindow(true);//support RTS;
		int index = 0;
		int sel = 1;
		this->m_cbDTR.InsertString(index ,_T("Disable"));
		index++;
		this->m_cbDTR.InsertString(index ,_T("Enable"));
		index++;
		this->m_cbDTR.InsertString(index ,_T("Handshake"));
		this->m_cbDTR.SetCurSel(sel);

	}else{//not support CTS/RTS;
		this->m_cbDTR.EnableWindow(false);
	}

	this->m_ckDSRsensitivity.SetCheck(false);//DSRSensitvity is not used in monitoring input;


	/////******solftware flow control ***********//
	if(commProp.dwProvCapabilities & PCF_XONXOFF){
		this->m_ckXOnOffIn.EnableWindow(true);
		this->m_ckXOnOffOut.EnableWindow(true);
		//set XOnOff value;
		this->m_ckXOnOffIn.SetCheck(false);
		this->m_ckXOnOffOut.SetCheck(false);
	}else{
		this->m_ckXOnOffIn.EnableWindow(false);
		this->m_ckXOnOffOut.EnableWindow(false);
	}

	this->m_ckTxSendXOff.SetCheck(false);
	this->m_dwXOffLimit = dcb.XoffLim;// commProp.dwCurrentRxQueue - dcb.XoffLim; //calculate with special;
	this->m_dwXOnLimit = dcb.XonLim;
	this->m_cXOff = (BYTE)dcb.XoffChar;
	this->m_cXOn = (BYTE)dcb.XonChar;
	
	this->UpdateData(false);

	return ;
}

int CDlgSerialPortFlowCtl::setDlgData2SPDcb()
{
		DCB dcb;
	if (m_bSerialPort4MegEeg) {
		//check condition;
		if (!this->m_pMegSerialPort06ReadOL) {
			return false;
		}
		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			return false;
		}
		//Update data;
		this->UpdateData();

		//Get default setting;
		if (!this->m_pMegSerialPort06ReadOL->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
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
		//Update data;
		this->UpdateData();

		//Get default setting;
		if (!this->m_pSerialPortxj4Default->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return false;
		}
	}


	//check if support CTS/RTS, and set CTS;
	dcb.fOutxCtsFlow = this->m_ckCTS.GetCheck();
	CString sRTS;
	this->m_cbRTS.GetWindowText(sRTS);
	if(!sRTS.CompareNoCase(_T("Disable"))){
		dcb.fRtsControl = RTS_CONTROL_DISABLE;
	}
	else if(!sRTS.CompareNoCase(_T("Enable"))){
		dcb.fRtsControl = RTS_CONTROL_ENABLE;
	}
	else if(!sRTS.CompareNoCase(_T("Handshake"))){
		dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
	}
	else if(!sRTS.CompareNoCase(_T("Toggle"))){
		dcb.fRtsControl = RTS_CONTROL_TOGGLE;
	}else{
		ASSERT(false);
	}

	//check if use DTR/DSR;
	dcb.fOutxDsrFlow = this->m_ckDSR.GetCheck();
	CString sDtrDsr;
	this->m_cbDTR.GetWindowText(sDtrDsr);
	if(!sDtrDsr.CompareNoCase(_T("Disable"))){
		dcb.fDtrControl = DTR_CONTROL_DISABLE;
	}
	else if(!sDtrDsr.CompareNoCase(_T("Enable"))){
		dcb.fDtrControl = DTR_CONTROL_ENABLE;
	}
	else if(!sDtrDsr.CompareNoCase(_T("Handshake"))){
		dcb.fDtrControl = DTR_CONTROL_HANDSHAKE;
	}else{
		ASSERT(false);
	}
	//
	dcb.fDsrSensitivity = this->m_ckDSRsensitivity.GetCheck();
	/////******solftware flow control ***********//
	dcb.fInX = this->m_ckXOnOffIn.GetCheck();
	dcb.fOutX = this->m_ckXOnOffOut.GetCheck();
	dcb.fTXContinueOnXoff = this->m_ckTxSendXOff.GetCheck();
	dcb.XoffLim = (WORD)this->m_dwXOffLimit;
	dcb.XonLim = (WORD)this->m_dwXOnLimit;
	dcb.XoffChar = (char)this->m_cXOff;
	dcb.XonChar = (char)this->m_cXOn;

	if(!this->m_pSerialPortxj4Default->setDCB(&dcb)){
		::AfxMessageBox(_T("Set port DCB error"));
		return false;
	}

	return true;
}

int CDlgSerialPortFlowCtl::getSPDcb2DlgData()
{
	COMMPROP commProp;
		DCB dcb;
	if (m_bSerialPort4MegEeg) {
		//check condition;
		if (!this->m_pMegSerialPort06ReadOL) {
			return false;
		}
		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			return false;
		}
		//Get default setting;
		if (!this->m_pMegSerialPort06ReadOL->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return false;
		}

		//Get default properties;
		if (!this->m_pMegSerialPort06ReadOL->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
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
		//Get default setting;
		if (!this->m_pSerialPortxj4Default->getDCB(&dcb)) {
			::AfxMessageBox(_T("Get port DCB error"));
			return false;
		}

		//Get default properties;
		if (!this->m_pSerialPortxj4Default->getCommProperties(&commProp)) {
			::AfxMessageBox(_T("Get communicaiton properties error"));
			return false;
		}
	}


	//check if support CTS/RTS, and set CTS;
	if(commProp.dwProvCapabilities & PCF_RTSCTS){
		this->m_ckCTS.EnableWindow(true);//support CTS;
		if(dcb.fOutxCtsFlow){
			this->m_ckCTS.SetCheck(true);//CTS (clear-to-send) signal is used to monitor for output flow control
		}else{
			this->m_ckCTS.SetCheck(false);//CTS (clear-to-send) signal is used to monitor for output flow control
		}

	}else{//not support CTS/RTS;
		this->m_ckCTS.EnableWindow(false);
	}

	//initial flow control, and set RTS;
	this->m_cbRTS.ResetContent();
	if(commProp.dwProvCapabilities & PCF_RTSCTS){
		this->m_cbRTS.EnableWindow(true);//support RTS;
		int index = 0;
		int sel = 0;
		this->m_cbRTS.InsertString(index ,_T("Disable"));
		if(dcb.fRtsControl == RTS_CONTROL_DISABLE){
			sel = index;
		}
		index++;
		this->m_cbRTS.InsertString(index ,_T("Enable"));
		if(dcb.fRtsControl == RTS_CONTROL_ENABLE){
			sel = index;
		}
		index++;
		if(commProp.dwSettableParams & SP_HANDSHAKING){//set serial port handshaking;
			this->m_cbRTS.InsertString(index ,_T("Handshake"));
			if(dcb.fRtsControl == RTS_CONTROL_HANDSHAKE){
				sel = index;
			}
			index++;
		}
		this->m_cbRTS.InsertString(index ,_T("Toggle"));
		if(dcb.fRtsControl == RTS_CONTROL_TOGGLE){
			sel = index;
		}
		index++;
		this->m_cbRTS.SetCurSel(sel);
	}else{//not support CTS/RTS;
		this->m_cbRTS.EnableWindow(false);
	}


	//check if support DTR (data-terminal-ready)/DSR (data-set-ready) supported, set DSR
	if(commProp.dwProvCapabilities & PCF_DTRDSR){
		this->m_ckDSR.EnableWindow(true);//support DSR;
		if(dcb.fOutxDsrFlow){
			this->m_ckDSR.SetCheck(true);//DSR  (data-set-ready) signal is used to monitor for output flow control
		}else{
			this->m_ckDSR.SetCheck(false);//DSR  (data-set-ready) signal is used to monitor for output flow control
		}

	}else{//not support DTR/DSR 
		this->m_ckDSR.EnableWindow(false);
	}

	//check if support DTR (data-terminal-ready)/DSR (data-set-ready) supported, set DTR;
	this->m_cbDTR.ResetContent();
	if(commProp.dwProvCapabilities & PCF_DTRDSR){
		this->m_cbDTR.EnableWindow(true);//support RTS;
		int index = 0;
		int sel = 0;
		this->m_cbDTR.InsertString(index , _T("Disable"));
		if(dcb.fDtrControl == DTR_CONTROL_DISABLE){
			sel = index;
		}
		index++;
		this->m_cbDTR.InsertString(index , _T("Enable"));
		if(dcb.fDtrControl == DTR_CONTROL_ENABLE){
			sel = index;
		}

		if(commProp.dwSettableParams == SP_HANDSHAKING){//set serial port handshaking;
			index++;
			this->m_cbDTR.InsertString(index , _T("Handshake"));
			if(dcb.fDtrControl == DTR_CONTROL_HANDSHAKE){
				sel = index;
			}
		}

		this->m_cbDTR.SetCurSel(sel);

	}else{//not support CTS/RTS;
		this->m_cbDTR.EnableWindow(false);
	}


	if(dcb.fDsrSensitivity){
		this->m_ckDSRsensitivity.SetCheck(true);//DSRSensitivity use to monitor input;
	}else{
		this->m_ckDSRsensitivity.SetCheck(false);//DSRSensitvity is not used in monitoring input;
	}


	/////******solftware flow control ***********//
	if(commProp.dwProvCapabilities & PCF_XONXOFF){
		this->m_ckXOnOffIn.EnableWindow(true);
		this->m_ckXOnOffOut.EnableWindow(true);

		//set XOnOff value;
		this->m_ckXOnOffIn.SetCheck(dcb.fInX);
		this->m_ckXOnOffOut.SetCheck(dcb.fOutX);
	}else{
		this->m_ckXOnOffIn.EnableWindow(false);
		this->m_ckXOnOffOut.EnableWindow(false);
	}

	this->m_ckTxSendXOff.SetCheck(dcb.fTXContinueOnXoff);
	this->m_dwXOffLimit = dcb.XoffLim;// commProp.dwCurrentRxQueue - dcb.XoffLim; //calculate with special;
	this->m_dwXOnLimit = dcb.XonLim;
	this->m_cXOff = (BYTE)dcb.XoffChar;
	this->m_cXOn = (BYTE)dcb.XonChar;
	
	this->UpdateData(false);

	return true;
}

void CDlgSerialPortFlowCtl::OnOK() 
{

	this->setDlgData2SPDcb();

	CDialog::OnOK();
}
