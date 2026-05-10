// DlgSetupOpenBciCytonDaisy.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSetupOpenBciCytonDaisy.h"
#include "afxdialogex.h"


// CDlgSetupOpenBciCytonDaisy dialog

IMPLEMENT_DYNAMIC(CDlgSetupOpenBciCytonDaisy, CDialogEx)

CDlgSetupOpenBciCytonDaisy::CDlgSetupOpenBciCytonDaisy(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSetupOpenBciCytonDaisy::IDD, pParent)
	, m_pDriverBciOpen(NULL)
	, m_nAcqChnlCurrent(0)
	, m_nTestSignalTypeAct(ALLCHNL_CONNECT2INTGND)
	, m_bPowerDown(FALSE)
	, m_bInBias(FALSE)
	, m_bToSRB2(FALSE)
	, m_bAllN2SRB1(FALSE)
	, m_nGainIdCurrent(CYTON_DAISY_GAIN_NUM-1)
	, m_nADSinputTypeCurrent(ADSINPUT_NORMAL)
	, m_nImpdncMeasDuration(100)
	, m_nReadStreamMode(m_nReadStreamMode)
	, m_nRadioChannel(9)
	, m_ucPollTime(100)
	//, m_sModalityInstruction(_T(""))
	, m_nWorkModality(OPENBCI_WORKMODALITY_EEG)
	, m_bOpenComSynch(true)
	, m_uMonitorTimeID(0)
	, m_nMonitUpdateTime(MONITOR_OPENBCI_DEVICE)
	, m_pBtnLastDraw(NULL)
	, m_nFlash(0)
	, m_nADSinputType(ADSINPUT_NORMAL)
	, m_bRecordCommandResponse(true)
	, m_sActChnl(_T(""))
	, m_nImpdnChnlType(0)
	, m_nOpenComTryTime(0)
{
	this->m_fontText.CreatePointFont(80, _T("Arial"));
	AfxInitRichEdit2();
}

CDlgSetupOpenBciCytonDaisy::~CDlgSetupOpenBciCytonDaisy()
{
}

void CDlgSetupOpenBciCytonDaisy::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CMB_ACQCHNL, m_cmbAcqChnl);
	DDX_Control(pDX, IDC_CMB_TEST_SIGNAL_TYPE, m_cmbTestSignalType);
	DDX_Control(pDX, IDC_CMB_GAIN_SET, m_cmbChnlGain);
	DDX_Control(pDX, IDC_CMB_ADSINPUT_TYPE, m_cmbInputType);
	DDX_Check(pDX, IDC_CK_POWER_DOWN, m_bPowerDown);
	DDX_Check(pDX, IDC_CK_POWER_BIOS_SET, m_bInBias);
	DDX_Check(pDX, IDC_CK_POWER_SBR2_SET, m_bToSRB2);
	DDX_Check(pDX, IDC_CK_POWER_SBR1_SET, m_bAllN2SRB1);
	DDX_Text(pDX, IDC_EDIT_IMPEDANCE_MEASURE_DURATION, m_nImpdncMeasDuration);
	DDX_Control(pDX, IDC_CMB_READ_STREAM_MODE, m_cmbReadStreamMode);
	DDX_Text(pDX, IDC_EDIT_RADIO_CHANNEL, m_nRadioChannel);
	DDV_MinMaxByte(pDX, m_nRadioChannel, 1, 25);
	DDX_Text(pDX, IDC_EDIT_RADIO_POLL_TIME, m_ucPollTime);
	DDV_MinMaxByte(pDX, m_ucPollTime, 0, 255);
	DDX_Control(pDX, IDC_CMB_ACQ_MODALITY, m_cmbWorkModality);
	//DDX_Text(pDX, IDC_RICHEDIT_MODALITY, m_sModalityInstruction);
	//	DDX_Control(pDX, IDC_RICHEDIT_MODALITY, m_reWorkModalityInstruct);
	DDX_Check(pDX, IDC_CK_OPEN_SYNC, m_bOpenComSynch);
	DDX_Control(pDX, IDC_CMB_SERIAL_PORTS, m_cmbSerialPorts);
	DDX_Control(pDX, IDC_MONITOR_SNS_STATUS, m_btnMonitorSns);
	DDX_Control(pDX, IDC_BTN_CONNECT_COM_DEVICE, m_btnConnect);
	DDX_Control(pDX, IDC_BTN_FIND_DEVICES, m_btnAutoFindHdwr);
	DDX_Control(pDX, IDC_CMB_DEVICE_TYPE, m_cmbDeviceType);
	DDX_Control(pDX, IDC_BTN_CLOSE_COM_DEVICE, m_btnDisconnectCloseSP);
	DDX_Control(pDX, IDC_LIST_OPENBCI_ELECTRODES, m_listOpenBciElectrodes);
	DDX_Text(pDX, IDC_EDIT_SELECT_CHANNEL, m_sActChnl);
	DDX_Control(pDX, IDC_CMB_IMPEDANCE_NPTYPE, m_cmbImpdnChnlType);
	DDX_Text(pDX, IDC_EDIT_OPENCOM_TRYTIME, m_nOpenComTryTime);
}


BEGIN_MESSAGE_MAP(CDlgSetupOpenBciCytonDaisy, CDialogEx)
	ON_CBN_SELCHANGE(IDC_CMB_ACQCHNL, &CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbAcqchnl)
	ON_BN_CLICKED(IDC_BTN_TURN_ON, &CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnTurnOn)
	ON_BN_CLICKED(IDC_BTN_TURN_OFF, &CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnTurnOff)
	ON_CBN_SELCHANGE(IDC_CMB_TEST_SIGNAL_TYPE, &CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbTestSignalType)
	ON_BN_CLICKED(IDC_TEST_SIGNALS, &CDlgSetupOpenBciCytonDaisy::OnBnClickedTestSignals)
	ON_CBN_SELCHANGE(IDC_CMB_GAIN_SET, &CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbGainSet)
	ON_CBN_SELCHANGE(IDC_CMB_ADSINPUT_TYPE, &CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbAdsinputType)
	ON_BN_CLICKED(IDC_CK_POWER_DOWN, &CDlgSetupOpenBciCytonDaisy::OnBnClickedCkPowerDown)
	ON_BN_CLICKED(IDC_CK_POWER_BIOS_SET, &CDlgSetupOpenBciCytonDaisy::OnBnClickedCkPowerBiosSet)
	ON_BN_CLICKED(IDC_CK_POWER_SBR2_SET, &CDlgSetupOpenBciCytonDaisy::OnBnClickedCkPowerSbr2Set)
	ON_BN_CLICKED(IDC_CK_POWER_SBR1_SET, &CDlgSetupOpenBciCytonDaisy::OnBnClickedCkPowerSbr1Set)
	ON_BN_CLICKED(IDC_SEND_CHNL_SETTINGS, &CDlgSetupOpenBciCytonDaisy::OnBnClickedSendChnlSettings)
	ON_BN_CLICKED(IDC_SET_ALL_CHANNELS_DEFAULT, &CDlgSetupOpenBciCytonDaisy::OnBnClickedSetAllChannelsDefault)
	ON_BN_CLICKED(IDC_GET_ALL_CHANNELS_DEFAULT_INFO, &CDlgSetupOpenBciCytonDaisy::OnBnClickedGetAllChannelsDefaultInfo)
	ON_BN_CLICKED(IDC_IMPEDANCE_MEASURE_START, &CDlgSetupOpenBciCytonDaisy::OnBnClickedImpedanceMeasureStart)
	ON_BN_CLICKED(IDC_IMPEDANCE_MEASURE_STOP, &CDlgSetupOpenBciCytonDaisy::OnBnClickedImpedanceMeasureStop)
	ON_BN_CLICKED(IDC_IMPEDANCE_MEASURE_ALL_ELECTRODES, &CDlgSetupOpenBciCytonDaisy::OnBnClickedImpedanceMeasureAllElectrodes)
	ON_EN_CHANGE(IDC_EDIT_IMPEDANCE_MEASURE_DURATION, &CDlgSetupOpenBciCytonDaisy::OnEnChangeEditImpedanceMeasureDuration)
	ON_CBN_SELCHANGE(IDC_CMB_READ_STREAM_MODE, &CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbReadStreamMode)
	ON_BN_CLICKED(IDC_QUERY_REGISTER_SETTINGS, &CDlgSetupOpenBciCytonDaisy::OnBnClickedQueryRegisterSettings)
	ON_BN_CLICKED(IDC_RESET_OPENBCI, &CDlgSetupOpenBciCytonDaisy::OnBnClickedResetOpenbci)
	ON_BN_CLICKED(IDC_ATTACH_DAISY_MODULE, &CDlgSetupOpenBciCytonDaisy::OnBnClickedAttachDaisyModule)
	ON_BN_CLICKED(IDC_REMOVE_DAISY_MODULE, &CDlgSetupOpenBciCytonDaisy::OnBnClickedRemoveDaisyModule)
	ON_BN_CLICKED(IDC_GET_RADIO_CHANNEL, &CDlgSetupOpenBciCytonDaisy::OnBnClickedGetRadioChannel)
	ON_BN_CLICKED(IDC_SET_RADIO_CHANNEL, &CDlgSetupOpenBciCytonDaisy::OnBnClickedSetRadioChannel)
	ON_BN_CLICKED(IDC_SET_RADIO_POLL_TIME, &CDlgSetupOpenBciCytonDaisy::OnBnClickedSetRadioPollTime)
	ON_BN_CLICKED(IDC_GET_RADIO_POLL_TIME, &CDlgSetupOpenBciCytonDaisy::OnBnClickedGetRadioPollTime)
	ON_EN_CHANGE(IDC_EDIT_RADIO_POLL_TIME, &CDlgSetupOpenBciCytonDaisy::OnEnChangeEditRadioPollTime)
	ON_EN_CHANGE(IDC_EDIT_RADIO_CHANNEL, &CDlgSetupOpenBciCytonDaisy::OnEnChangeEditRadioChannel)
	ON_BN_CLICKED(IDC_DONGLE_OPENBCIBOARD_CONNECT, &CDlgSetupOpenBciCytonDaisy::OnBnClickedDongleOpenbciboardConnect)
	ON_CBN_SELCHANGE(IDC_CMB_ACQ_MODALITY, &CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbAcqModality)
	ON_WM_SIZE()
	ON_COMMAND(ID_PORTS_OPENALLSERIALPORTS, &CDlgSetupOpenBciCytonDaisy::OnPortsOpenallserialports)
	ON_COMMAND(ID_PORTS_CLOSEALLSERIALPORTS, &CDlgSetupOpenBciCytonDaisy::OnPortsCloseallserialports)
	ON_BN_CLICKED(IDC_CK_OPEN_SYNC, &CDlgSetupOpenBciCytonDaisy::OnBnClickedCkOpenSync)
	ON_CBN_SELCHANGE(IDC_CMB_SERIAL_PORTS, &CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbSerialPorts)
	ON_BN_CLICKED(IDC_BTN_CONNECT_COM_DEVICE, &CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnConnectComDevice)
	ON_BN_CLICKED(IDC_BTN_CLOSE_COM_DEVICE, &CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnCloseComDevice)
	ON_BN_CLICKED(IDOK, &CDlgSetupOpenBciCytonDaisy::OnBnClickedOk)
	ON_BN_CLICKED(IDC_MONITOR_SNS_STATUS, &CDlgSetupOpenBciCytonDaisy::OnBnClickedMonitorSnsStatus)
	ON_WM_TIMER()
	ON_CBN_SELCHANGE(IDC_CMB_DEVICE_TYPE, &CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbDeviceType)
	ON_COMMAND(ID_OPTION_RECORDCOMMANDRESPONSES, &CDlgSetupOpenBciCytonDaisy::OnOptionRecordcommandresponses)
	ON_WM_INITMENU()
	ON_BN_CLICKED(IDC_BTN_TURN_ON_ALL_CHNLS, &CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnTurnOnAllChnls)
	ON_BN_CLICKED(IDC_BTN_TURN_OFF_ALL_CHNLS, &CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnTurnOffAllChnls)
	ON_BN_CLICKED(IDC_SEND_SETTINGS2ALLCHNL, &CDlgSetupOpenBciCytonDaisy::OnBnClickedSendSettings2allchnl)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_OPENBCI_ELECTRODES, &CDlgSetupOpenBciCytonDaisy::OnLvnItemchangedListOpenbciElectrodes)
	ON_CBN_SELCHANGE(IDC_CMB_IMPEDANCE_NPTYPE, &CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbImpedanceNptype)
	ON_BN_CLICKED(IDC_BTN_FIND_DEVICES, &CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnFindDevices)
	ON_EN_CHANGE(IDC_EDIT_OPENCOM_TRYTIME, &CDlgSetupOpenBciCytonDaisy::OnEnChangeEditOpencomTrytime)
END_MESSAGE_MAP()


// CDlgSetupOpenBciCytonDaisy message handlers


BOOL CDlgSetupOpenBciCytonDaisy::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_ELECTRODES), true);

	//define report style;
	long  lStyle, lStyleOld;
	lStyle = LVS_REPORT | LVS_ALIGNLEFT;
	lStyleOld = GetWindowLong(m_listOpenBciElectrodes.m_hWnd, GWL_STYLE);
	lStyleOld &= ~(LVS_TYPEMASK);  // turn off all the style (view mode) bits
	lStyleOld |= lStyle;           // Set the new style for the control
	SetWindowLong(m_listOpenBciElectrodes.m_hWnd, GWL_STYLE, lStyleOld);
	
	//initialization icon;
	m_listOpenBciElectrodes.initSrPortListCtlIcon();
	m_listOpenBciElectrodes.fillColumnSrPortItem();
	DWORD exStyle = m_listOpenBciElectrodes.GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EX_INFOTIP | LVS_EX_DOUBLEBUFFER;
	m_listOpenBciElectrodes.SetExtendedStyle(exStyle);


	CExgDeviceBci* pDevice = NULL;
	if (m_pDriverBciOpen) {
		pDevice = m_pDriverBciOpen->m_pDeviceBci;
	}

	m_cmbWorkModality.ResetContent();
	m_cmbWorkModality.AddString(_T("EEG"));
	m_cmbWorkModality.AddString(_T("ECG/EKG"));
	m_cmbWorkModality.AddString(_T("EMG"));
	m_cmbWorkModality.SetCurSel(m_nWorkModality);

	m_cmbReadStreamMode.ResetContent();
	m_cmbReadStreamMode.AddString(_T("RSM0 Fast"));
	m_cmbReadStreamMode.AddString(_T("RSM1 Basic"));
	m_cmbReadStreamMode.AddString(_T("RSM2 Standard"));
	m_cmbReadStreamMode.AddString(_T("RSM3 Professional"));
	if (m_pDriverBciOpen) {
		m_cmbReadStreamMode.SetCurSel(m_pDriverBciOpen->m_nReadStreamMode);
		m_nReadStreamMode = m_pDriverBciOpen->m_nReadStreamMode;
	} else {
		m_cmbReadStreamMode.SetCurSel(m_nReadStreamMode);
	}

	m_cmbDeviceType.ResetContent();
	m_cmbDeviceType.AddString(_T("Cyton (8 Chnl)"));
	m_cmbDeviceType.AddString(_T("Daisy (16 Chnl)"));
	m_cmbDeviceType.SetCurSel(0);
	if (m_pDriverBciOpen) {
		if (m_pDriverBciOpen->m_pDeviceBci) {
			if (HDWR_COM_OPENBCI_CYTON == m_pDriverBciOpen->m_pDeviceBci->m_uDeviceType) {
				m_cmbDeviceType.SetCurSel(0);
			} else if (HDWR_COM_OPENBCI_DAISY == m_pDriverBciOpen->m_pDeviceBci->m_uDeviceType) {
				m_cmbDeviceType.SetCurSel(1);
			}
		}
	}

	m_cmbImpdnChnlType.ResetContent();
	m_cmbImpdnChnlType.AddString(_T("P Channel"));
	m_cmbImpdnChnlType.AddString(_T("N Channel"));
	m_cmbImpdnChnlType.AddString(_T("Both NP Channels"));
	 
	setupAcqChnlCmb();
	setupTestSignalCmd();
	setupGain();
	setupInputType();
	updatePorts();


	OnCbnSelchangeCmbAcqModality();

	m_uMonitorTimeID = SetTimer(MONITOR_OPENBCI_DEVICE, m_nMonitUpdateTime, NULL);


	data2dlg();
	if (!CAcqDriverxj::isSearchHdwrBkgrnd()) {
		CAcqDriverxj::setInfoErr(_T("OpenBci \n\n"));
		CAcqDriverxj::setInfoStatus(_T("OpenBci \n\n"));
		CAcqDriverxj::setSnsData(_T("OpenBci \n\n"));
	}
	return TRUE;  

}


int CDlgSetupOpenBciCytonDaisy::dlg2data()
{
	UpdateData();
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nReadStreamMode = m_nReadStreamMode;
		m_pDriverBciOpen->m_nDetectDeviceRepeat = m_nOpenComTryTime;

	}

	return true;
}


int CDlgSetupOpenBciCytonDaisy::data2dlg()
{
	if (m_pDriverBciOpen) {
		m_nReadStreamMode = m_pDriverBciOpen->m_nReadStreamMode;
		m_nOpenComTryTime = m_pDriverBciOpen->m_nDetectDeviceRepeat;
		m_cmbReadStreamMode.SetCurSel(m_nReadStreamMode);

		m_cmbAcqChnl.SetCurSel(m_nAcqChnlCurrent);
		m_cmbTestSignalType.SetCurSel(m_nTestSignalTypeAct);
		m_cmbChnlGain.SetCurSel(m_nGainIdCurrent);//24;

		if (m_pDriverBciOpen->m_pFaceMegSerialPort) {
			m_cmbSerialPorts.SetCurSel(m_pDriverBciOpen->m_pFaceMegSerialPort->m_nSerialPortCurrent);
		}
	}

	UpdateData(false);

	return true;
}


int CDlgSetupOpenBciCytonDaisy::setupAcqChnlCmb()
{
	CExgDeviceBci* pDevice = NULL;
	if (m_pDriverBciOpen) {
		pDevice = m_pDriverBciOpen->m_pDeviceBci;
	}
	m_cmbAcqChnl.ResetContent();
	if (!pDevice) {
		m_cmbAcqChnl.AddString(_T("No OpenBCI Device"));
		m_cmbAcqChnl.SetCurSel(0);
		return false;
	}
	int nChnl = pDevice->m_chnlGeomAry.Size();
	int nTc = 0;
	switch (pDevice->m_uDeviceType) {
		case HDWR_COM_OPENBCI_CYTON:
			nTc = 8;
			break;
		case HDWR_COM_OPENBCI_DAISY:
			nTc = 16;
			break;
		default:
			ASSERT(false);
			m_cmbAcqChnl.AddString(_T("Device type error"));
			m_cmbAcqChnl.SetCurSel(0);
			break;
	}
	CString s;
	for (int c = 0; c < nTc; c++) {
		s.Format(_T("EEG %d"), 1 + c);
		m_cmbAcqChnl.AddString(s);
	}
	if (m_nAcqChnlCurrent < 0) m_nAcqChnlCurrent = 0;
	if (m_nAcqChnlCurrent >= nTc) m_nAcqChnlCurrent = nTc;
	m_cmbAcqChnl.SetCurSel(m_nAcqChnlCurrent);

	return true;
}


void CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbAcqchnl()
{
	int c = m_cmbAcqChnl.GetCurSel();
	int t = m_cmbAcqChnl.GetCount();
	if ((c != CB_ERR) && (t > 1)) {
		m_nAcqChnlCurrent = c;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnTurnOn()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		m_pDriverBciOpen->turnOnOffChnl(m_nAcqChnlCurrent, true, m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnTurnOnAllChnls()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		int nTc = m_cmbAcqChnl.GetCount();
 		CExgDeviceBci* pDevice = m_pDriverBciOpen->m_pDeviceBci;
		if (pDevice) {
			int nC = 0;
			switch (pDevice->m_uDeviceType) {
				case HDWR_COM_OPENBCI_CYTON:
					nC = 8;
					break;
				case HDWR_COM_OPENBCI_DAISY:
					nC = 16;
					break;
				default:
					ASSERT(false);
			}
			ASSERT(nC == nTc);
  		}
		for (int c = 0; c < nTc; c++) {
			m_pDriverBciOpen->turnOnOffChnl(c, true, m_bRecordCommandResponse);
		}
		m_pDriverBciOpen->m_nPauseReading = 0;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnTurnOffAllChnls()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		int nTc = m_cmbAcqChnl.GetCount();
		CExgDeviceBci* pDevice = m_pDriverBciOpen->m_pDeviceBci;
		if (pDevice) {
			int nC = 0;
			switch (pDevice->m_uDeviceType) {
				case HDWR_COM_OPENBCI_CYTON:
					nC = 8;
					break;
				case HDWR_COM_OPENBCI_DAISY:
					nC = 16;
					break;
				default:
					ASSERT(false);
			}
			ASSERT(nC == nTc);
		}
		for (int c = 0; c < nTc; c++) {
			m_pDriverBciOpen->turnOnOffChnl(c, false, m_bRecordCommandResponse);
		}
		m_pDriverBciOpen->m_nPauseReading = 0;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnTurnOff()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		m_pDriverBciOpen->turnOnOffChnl(m_nAcqChnlCurrent,false, m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbTestSignalType()
{
	int c = m_cmbTestSignalType.GetCurSel();
	int t = m_cmbTestSignalType.GetCount();
	if ((c != CB_ERR) && (t >= 1)) {
		m_nTestSignalTypeAct = c;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedTestSignals()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		m_pDriverBciOpen->testSignalCtrlCmd(m_nTestSignalTypeAct, m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;

	}
}


int CDlgSetupOpenBciCytonDaisy::setupTestSignalCmd()
{
	m_cmbTestSignalType.ResetContent();
	
	for (int i = 0; i < TOTAL_TEST_SIGNAL_TYPE; i++) {
		m_cmbTestSignalType.AddString(CString(sTestSignalType[i]));
	}
	if (m_nTestSignalTypeAct < 0) m_nTestSignalTypeAct = 0;
	if (m_nTestSignalTypeAct >= TOTAL_TEST_SIGNAL_TYPE)m_nTestSignalTypeAct = TOTAL_TEST_SIGNAL_TYPE - 1;
	m_cmbTestSignalType.SetCurSel(m_nTestSignalTypeAct);

	return true;
}


void CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbGainSet()
{
	int c = m_cmbChnlGain.GetCurSel();
	int t = m_cmbChnlGain.GetCount();
	if ((c != CB_ERR) && (t > 1)) {
		m_nGainIdCurrent = c;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbAdsinputType()
{
	int c = m_cmbInputType.GetCurSel();
	int t = m_cmbInputType.GetCount();
	if ((c != CB_ERR) && (t > 1)) {
		m_nADSinputTypeCurrent = c;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedCkPowerDown()
{
	UpdateData();
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedCkPowerBiosSet()
{
	UpdateData();
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedCkPowerSbr2Set()
{
	UpdateData();
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedCkPowerSbr1Set()
{
	UpdateData();
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedSendChnlSettings()
{
	UpdateData();

	if (m_pDriverBciOpen) {
		CNeuromoreArray<CAcqChnlGeomxj*> pConfigChnl = m_pDriverBciOpen->m_pDeviceBci->m_chnlGeomAry;
		const uint32 nAcgGeom = pConfigChnl.Size();// m_pDeviceBci->GetNumNeuroSensors();
		if ((m_nAcqChnlCurrent >= 0) && (m_nAcqChnlCurrent < nAcgGeom)) {
			m_pDriverBciOpen->sendChannelCommands(m_nAcqChnlCurrent, m_bPowerDown, m_nGainIdCurrent, m_nADSinputTypeCurrent, m_bInBias, m_bToSRB2, m_bAllN2SRB1, m_bRecordCommandResponse);
			if (NULL == pConfigChnl[m_nAcqChnlCurrent]) return;
			OPENBCIPARAMV1* pParam = (OPENBCIPARAMV1*)pConfigChnl[m_nAcqChnlCurrent]->pExData;
			if (pParam) {
				pParam->nGain = CytonDaisyGainx[m_nGainIdCurrent];// 2 ^ m_nGainIdCurrent;
				pParam->nInputType = m_nADSinputTypeCurrent;
				pParam->sInputType = CytonAdsInputTypex[m_nADSinputTypeCurrent];
				pParam->bPowerDown = m_bPowerDown;
				pParam->bWithinBias = m_bInBias;
				pParam->bInput2Srb2 = m_bToSRB2;
				pParam->bAllNs2Srb1 = m_bAllN2SRB1;
			}
		}

	}

	/*
			pConfigChnl[m_nAcqChnlCurrent]->nGain = 2 ^ m_nGainIdCurrent;
			pConfigChnl[m_nAcqChnlCurrent]->nInputType = m_nADSinputTypeCurrent;
			pConfigChnl[m_nAcqChnlCurrent]->sInputType = CytonAdsInputTypex[m_nADSinputTypeCurrent];
			pConfigChnl[m_nAcqChnlCurrent]->bPowerDown = m_bPowerDown;
			pConfigChnl[m_nAcqChnlCurrent]->bWithinBias = m_bInBias;
			pConfigChnl[m_nAcqChnlCurrent]->bInput2Srb2 = m_bToSRB2;
			pConfigChnl[m_nAcqChnlCurrent]->bAllNs2Srb1 = m_bAllN2SRB1;
 	
	*/
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedSendSettings2allchnl()
{
	UpdateData();

	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		int nTc = m_cmbAcqChnl.GetCount();
		CExgDeviceBci* pDevice = m_pDriverBciOpen->m_pDeviceBci;
		if (pDevice) {
			int nC = 0;
			switch (pDevice->m_uDeviceType) {
				case HDWR_COM_OPENBCI_CYTON:
					nC = 8;
					break;
				case HDWR_COM_OPENBCI_DAISY:
					nC = 16;
					break;
				default:
					ASSERT(false);
			}
			ASSERT(nC == nTc);
		}
		CNeuromoreArray<CAcqChnlGeomxj*> pConfigChnl = m_pDriverBciOpen->m_pDeviceBci->m_chnlGeomAry;
		for (int c = 0; c < nTc; c++){

			m_pDriverBciOpen->sendChannelCommands(c, m_bPowerDown, m_nGainIdCurrent, m_nADSinputTypeCurrent, m_bInBias, m_bToSRB2, m_bAllN2SRB1, m_bRecordCommandResponse);
			if (NULL == pConfigChnl[c]) return;
			OPENBCIPARAMV1* pParam = (OPENBCIPARAMV1*)pConfigChnl[c]->pExData;
			if (pParam) {
				pParam->nGain = CytonDaisyGainx[m_nGainIdCurrent];// 2 ^ m_nGainIdCurrent;
				pParam->nInputType = m_nADSinputTypeCurrent;
				pParam->sInputType = CytonAdsInputTypex[m_nADSinputTypeCurrent];
				pParam->bPowerDown = m_bPowerDown;
				pParam->bWithinBias = m_bInBias;
				pParam->bInput2Srb2 = m_bToSRB2;
				pParam->bAllNs2Srb1 = m_bAllN2SRB1;
			}
		}

	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedSetAllChannelsDefault()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		m_pDriverBciOpen->resetAllChnl2default(m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedGetAllChannelsDefaultInfo()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		CString sReport = m_pDriverBciOpen->getAllChnlSetReport(m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;

	//	m_richInfo.showRichInfo(sReport, "OpenBCI Channel Settins");
	}
}


int CDlgSetupOpenBciCytonDaisy::setupGain()
{
	CString s;
	m_cmbChnlGain.ResetContent();
	for (int i = 0; i < CYTON_DAISY_GAIN_NUM; i++) {
		s.Format(_T("Gain %d"), CytonDaisyGainx[i]);// int(pow(2, i)));// 2 ^ i);
		m_cmbChnlGain.AddString(s);
		//TRACE(" gain%d \n", 2 ^ i);
 	}
	m_cmbChnlGain.SetCurSel(m_nGainIdCurrent);//24;

	return true;
/*
0 = Gain 1
1 = Gain 2
2 = Gain 4
3 = Gain 6
4 = Gain 8
5 = Gain 12
6 = Gain 24 (default)
	*/
}


int CDlgSetupOpenBciCytonDaisy::setupInputType()
{
 	m_cmbInputType.ResetContent();
	for (int i = 0; i < CYTON_DAISY_ADSINPUT_TYPE_NUM; i++) {
		m_cmbInputType.AddString(CString(CytonAdsInputTypex[i]));
	}
	m_cmbInputType.SetCurSel(m_nADSinputType);// normal 0

	return true;
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedImpedanceMeasureStart()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		m_pDriverBciOpen->impedanceMeasureStart(m_nAcqChnlCurrent,m_nImpdnChnlType, m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedImpedanceMeasureStop()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		m_pDriverBciOpen->impedanceMeasureStop(m_nAcqChnlCurrent, m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedImpedanceMeasureAllElectrodes()
{
	if (m_pDriverBciOpen) {
		CExgDeviceBci* pDevice = m_pDriverBciOpen->m_pDeviceBci;
		if (!pDevice) return;

		int nTc = 8;
		switch (pDevice->m_uDeviceType) {
			case HDWR_COM_OPENBCI_CYTON:
				nTc = 8;
				break;
			case HDWR_COM_OPENBCI_DAISY:
				nTc = 16;
				break;
			default:
				ASSERT(false);
				break;
		}
		m_pDriverBciOpen->impedanceMeasureAllChnl(nTc, m_nImpdncMeasDuration, m_nImpdnChnlType, m_bRecordCommandResponse);
	}
}


void CDlgSetupOpenBciCytonDaisy::OnEnChangeEditImpedanceMeasureDuration()
{
	this->UpdateData();

}


void CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbReadStreamMode()
{
	int c = m_cmbReadStreamMode.GetCurSel();
	int t = m_cmbReadStreamMode.GetCount();
	if ((c != CB_ERR) && (t > 1)) {
		m_nReadStreamMode = c;
		if (m_pDriverBciOpen) {
			m_pDriverBciOpen->m_nReadStreamMode = c;
		}
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedQueryRegisterSettings()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		CString sSet = m_pDriverBciOpen->queryDeviceSettings(m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;
		//m_richInfo.showRichInfo(sSet, _T("OpenBCI Register Settings"));
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedResetOpenbci()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		CString sSet = m_pDriverBciOpen->resetBoard(m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;

		//m_richInfo.showRichInfo(sSet, _T("OpenBCI Reset"));
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedAttachDaisyModule()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;

		CString sSet = m_pDriverBciOpen->daisyModuleAttach(m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;

		//m_richInfo.showRichInfo(sSet, _T("Attach Daisy module"));
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedRemoveDaisyModule()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		CString sSet = m_pDriverBciOpen->daisyModuleRemove(m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;

 	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedGetRadioChannel()
{
	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;
		CString sSet = m_pDriverBciOpen->getRadioChnnelNumber(m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;

		//m_richInfo.showRichInfo(sSet, _T("OpenBCI Radio Channel"));
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedSetRadioChannel()
{
	UpdateData();

	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;

		CString sSet = m_pDriverBciOpen->setRadioSystemChnlNumber(m_nRadioChannel, m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;

		//m_richInfo.showRichInfo(sSet, _T("OpenBCI Radio Channel"));
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedGetRadioPollTime()
{

	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;

		CString sSet = m_pDriverBciOpen->getRadioPulltime(m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;
	}
}

void CDlgSetupOpenBciCytonDaisy::OnBnClickedSetRadioPollTime()
{
	
	UpdateData();

	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;

		CString sSet = m_pDriverBciOpen->setRadioPulltime(m_ucPollTime, m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;
	}
 
}



void CDlgSetupOpenBciCytonDaisy::OnEnChangeEditRadioPollTime()
{
	UpdateData();
}


void CDlgSetupOpenBciCytonDaisy::OnEnChangeEditRadioChannel()
{
	UpdateData();

}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedDongleOpenbciboardConnect()
{

	if (m_pDriverBciOpen) {
		m_pDriverBciOpen->m_nPauseReading = OPENBCI_CMD_TIMEMAX;

		CString sSet = m_pDriverBciOpen->getRFDuinoDevice2Dongle(m_bRecordCommandResponse);
		m_pDriverBciOpen->m_nPauseReading = 0;

		//m_richInfo.showRichInfo(sSet, _T("RFDuino device (OpenBCI board) <--> Dongle"));
	}
}


void CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbAcqModality()
{
	UpdateData();

	int c = m_cmbWorkModality.GetCurSel();
	int t = m_cmbWorkModality.GetCount();
	if ((c != CB_ERR) && (t > 1)) {
		m_nWorkModality = c;
		switch (c) {
			case  OPENBCI_WORKMODALITY_EEG:
				{
					TCHAR lpszLatin[] = L"EEG typical settings:\n"
						L"(1) BIAS as ground \n"
						L"(2) SRB1 as reference \n"
						L"(3) N pin (bottom) to each electrode\n";

					CAcqDriverxj::addSnsData(CString(lpszLatin));
					if (m_pDriverBciOpen) {
						if (m_pDriverBciOpen->m_pDeviceBci) {
							m_pDriverBciOpen->m_pDeviceBci->m_nModality4Usage = MODALITY4USAGE_EEG;
						}
					}

				}
				break;
			case OPENBCI_WORKMODALITY_EKG:
				{
					TCHAR lpszLatin[] = L"ECG/EKG typical settings\n"
						L"(1) AVGn as ground\n"
						L"(2) N-P pin (bottom-top) to pair electrode \n";
 
					CAcqDriverxj::addSnsData(CString(lpszLatin));
					if (m_pDriverBciOpen) {
						if (m_pDriverBciOpen->m_pDeviceBci) {
							m_pDriverBciOpen->m_pDeviceBci->m_nModality4Usage = MODALITY4USAGE_EKG;
						}
					}
				}
				break;
			case  OPENBCI_WORKMODALITY_EMG:
				{
					TCHAR lpszLatin[] = L"ECG/EKG typical settings \n"
						L"(1) AVGn as ground\n"
						L"(2) N-P pin (bottom-top) to pair electrode \n";

					CAcqDriverxj::addSnsData(CString(lpszLatin));
					if (m_pDriverBciOpen) {
						if (m_pDriverBciOpen->m_pDeviceBci) {
							m_pDriverBciOpen->m_pDeviceBci->m_nModality4Usage = MODALITY4USAGE_EMG;
						}
					}
				}
				break;
			default:
 				CAcqDriverxj::addSnsData(CString("No information for this work-modality"));

 		}
		UpdateData(false);
	}
}


void CDlgSetupOpenBciCytonDaisy::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);


	if (m_listOpenBciElectrodes.m_hWnd) {
		WINDOWPLACEMENT wp;
		this->m_listOpenBciElectrodes.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_listOpenBciElectrodes.SetWindowPlacement(&wp);
		this->m_listOpenBciElectrodes.Invalidate(false);
	}
}


void CDlgSetupOpenBciCytonDaisy::OnPortsOpenallserialports()
{
	UpdateData();
	m_cmbSerialPorts.ResetContent();

	if(!m_pDriverBciOpen) return ;
	if (!m_pDriverBciOpen->m_pFaceMegSerialPort) return;
	CString s;
	if (m_pDriverBciOpen->m_pFaceMegSerialPort->openAllPorts(m_bOpenComSynch)) {
		updatePorts();
  	}
	//int nTS = m_pDriverBciOpen->m_pFaceMegSerialPort->m_paSerialPort.GetSize();
	//	for (int i = 0; i < nTS; i++) {
	//		CMegSerialPortxj* pCom = this->m_pDriverBciOpen->m_pFaceMegSerialPort->getSerialPort4Id(i, false);
	//		if (!pCom) {
	//			s.Format(_T("Empty %d ?"), i);
	//			m_cmbSerialPorts.AddString(s);
	//		} else {
	//			if (pCom->isOpenSyn()) {
	//				s.Format(_T("%s-> O S"), pCom->m_stCurrentPortName);
	//			} else if (pCom->isOpenOlp()) {
	//				s.Format(_T("%s-> O A"), pCom->m_stCurrentPortName);
	//			} else {
	//				s.Format(_T("%s->Closed?"), pCom->m_stCurrentPortName);
	//			}

	//			m_cmbSerialPorts.AddString(s);
	//		}
	//	}

}


void CDlgSetupOpenBciCytonDaisy::OnPortsCloseallserialports()
{
	UpdateData();

	if (!m_pDriverBciOpen) return;
	if (!m_pDriverBciOpen->m_pFaceMegSerialPort) return;
	CString s;
	if (m_pDriverBciOpen->m_pFaceMegSerialPort->closeAllPorts()) {
		m_cmbSerialPorts.ResetContent();
	} else {
		AfxMessageBox(_T("Close all port error!"));
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedCkOpenSync()
{
	UpdateData();
 

}


void CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbSerialPorts()
{
	int nId = m_cmbSerialPorts.GetCurSel();
	int nT = m_cmbSerialPorts.GetCount();
	if ((nId != CB_ERR) && (nT > 1)) {
		if (!m_pDriverBciOpen) return;
		if (!m_pDriverBciOpen->m_pFaceMegSerialPort) return;
		m_pDriverBciOpen->m_pFaceMegSerialPort->setCurrentSerialPort(nId);
	}
}


int CDlgSetupOpenBciCytonDaisy::updatePorts()
{

	CString s;
	int nTS = 0;
	m_cmbSerialPorts.ResetContent();
	if (!m_pDriverBciOpen)  goto EmptyEnd;
	if (!m_pDriverBciOpen->m_pFaceMegSerialPort)  goto EmptyEnd;

 	 nTS = m_pDriverBciOpen->m_pFaceMegSerialPort->m_paSerialPort.GetSize();
	 if (nTS <= 0) goto EmptyEnd;

	for (int i = 0; i < nTS; i++) {
		CMegSerialPortxj* pCom = this->m_pDriverBciOpen->m_pFaceMegSerialPort->getSerialPort4Id(i, false);
		if (!pCom) {
			s.Format(_T("Empty %d ?"), i);
			m_cmbSerialPorts.AddString(s);
		} else {
			if (pCom->isOpenSyn()) {
				s.Format(_T("%s-> O S"), pCom->m_stCurrentPortName);
			} else if (pCom->isOpenOlp()) {
				s.Format(_T("%s-> O A"), pCom->m_stCurrentPortName);
			} else {
				s.Format(_T("%s->Closed?"), pCom->m_stCurrentPortName);
			}

			m_cmbSerialPorts.AddString(s);
		}
	}

	m_cmbSerialPorts.SetCurSel(m_pDriverBciOpen->m_pFaceMegSerialPort->m_nSerialPortCurrent);
	return true;

EmptyEnd:
	m_cmbSerialPorts.AddString(_T("No Port Opened"));
	m_cmbSerialPorts.SetCurSel(0);
	return false;

}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnConnectComDevice()
{
	CWaitCursor wc;
	dlg2data();

	if (!m_pDriverBciOpen) return;
	if (!m_pDriverBciOpen->m_pFaceMegSerialPort)  return;

 	int nId = m_cmbSerialPorts.GetCurSel();
	int nT = m_cmbSerialPorts.GetCount();
	if ((nId != CB_ERR) && (nT >= 1)) {
		CMegSerialPortxj* pCom = m_pDriverBciOpen->m_pFaceMegSerialPort->getSerialPort4Id(nId, true);
		if (pCom) {
			m_btnAutoFindHdwr.EnableWindow(false);
			pCom->openRW(pCom->m_stCurrentPortName, m_bOpenComSynch, false);
			m_pDriverBciOpen->_02connectCom2Device(NULL, pCom, NULL);
			m_btnAutoFindHdwr.EnableWindow(true);
 		}
	}
			//updatePorts();
 }


void CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnCloseComDevice()
{
	if (!m_pDriverBciOpen) return;
	if (!m_pDriverBciOpen->m_pFaceMegSerialPort)  return;

	int nId = m_cmbSerialPorts.GetCurSel();
	int nT = m_cmbSerialPorts.GetCount();
	if ((nId != CB_ERR) && (nT > 1)) {
		CMegSerialPortxj* pCom = m_pDriverBciOpen->m_pFaceMegSerialPort->getSerialPort4Id(nId, true);
		if (pCom) {
			pCom->close();
			updatePorts();
		}
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedOk()
{
	dlg2data();

	CDialogEx::OnOK();
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedMonitorSnsStatus()
{
	CWaitCursor wc;

	UpdateData();

	if( (m_pDriverBciOpen) && (m_pDriverBciOpen->m_pDeviceBci)) {
		if (OPENBCI_DRVWORK_READSNSSTAT == m_pDriverBciOpen->m_nWorkMode) {
			m_pDriverBciOpen->m_bStopReadStatus = true;
		} else {
			m_pDriverBciOpen->readOpenBciStatus();
		}
	}

	UpdateData(false);
}


void CDlgSetupOpenBciCytonDaisy::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent) {
		case  MONITOR_OPENBCI_DEVICE:
			if ((IsWindowVisible()) && (m_pDriverBciOpen)) {
				//UpdateData();

				if (OPENBCI_DRVWORK_READSNSSTAT == m_pDriverBciOpen->m_nWorkMode) {

					int nTotal = m_pDriverBciOpen->m_pDeviceBci->m_chnlGeomAry.Size();
					if ((nTotal > 0) && (m_nAcqChnlCurrent >= 0) && (m_nAcqChnlCurrent < nTotal)) {
						OPENBCIPARAMV1* pQzf = (OPENBCIPARAMV1*)m_pDriverBciOpen->m_pDeviceBci->m_chnlGeomAry[m_nAcqChnlCurrent]->pExData;
						if (pQzf) {
							pQzf->sReadOut = m_pDriverBciOpen->m_DvcMsg;
							m_pDriverBciOpen->m_DvcMsg.Empty();
						}
					}

					m_listOpenBciElectrodes.SendMessage(LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_DOUBLEBUFFER, LVS_EX_DOUBLEBUFFER);
					m_listOpenBciElectrodes.updateListData();

					m_btnMonitorSns.SetWindowText(_T("Stop"));
				} else {
					m_btnMonitorSns.SetWindowText(_T("Monitor"));
				}

				if (m_pDriverBciOpen->m_pDeviceBci) {
					if (m_pDriverBciOpen->m_pDeviceBci->m_chnlGeomAry.Size() <= 0) {
						m_pDriverBciOpen->m_nAcqStage = OPENBCI_ACQ_STAGE_HDWR00;
					}
				}
				if (OPENBCI_DRVWORK_READ2STREAMDATA == m_pDriverBciOpen->m_nWorkMode) {
					m_btnAutoFindHdwr.EnableWindow(false);
					m_btnConnect.EnableWindow(false);
					m_btnDisconnectCloseSP.EnableWindow(false);
				} else {
					m_btnAutoFindHdwr.EnableWindow(true);
					m_btnConnect.EnableWindow(true);
					m_btnDisconnectCloseSP.EnableWindow(true);
				}

 				this->hightWorkingButton();
				
				UpdateData(false);

			}
			return;
			break;
		default:
			;
	}
	CDialogEx::OnTimer(nIDEvent);
}


int CDlgSetupOpenBciCytonDaisy::hightWorkingButton()
{
	if (!m_pDriverBciOpen) return false;

	if (m_nFlash > 3) m_nFlash = 0;

	//if (OPENBCI_DRVWORK_READSNSSTAT == m_pQuSpinDriver->m_nWorkMode) {
	//	drawBtn(m_btnMonitorSns, RGB(0, 200, 100), RGB(0, 0, 0), _T("Stop"));
	//	}

	switch (m_pDriverBciOpen->m_nAcqStage) {
		case OPENBCI_ACQ_STAGE_NOTBGN:
		case OPENBCI_ACQ_STAGE_PORT_READY:
			drawBtn(m_btnAutoFindHdwr, RGB(0, 255, 0), RGB(255, 0, 0), _T("Rescan"));
			break;
		case OPENBCI_ACQ_STAGE_PORT_OPENED:
		case OPENBCI_ACQ_STAGE_HDWR00:
			drawBtn(m_btnConnect, RGB(0, 255, 0), RGB(255, 0, 0), _T("Rescan"));
			break;
		//case OPENBCI_ACQ_STAGE_HDWR_FOUND:
		//case OPENBCI_ACQ_STAGE_AUTOSTART00:
		//	drawBtn(m_btnAutoStart, RGB(0, 255, 0), RGB(255, 0, 0), _T("AutoStart"));
		//	break;
		//case OPENBCI_ACQ_STAGE_AUTOSTARTED:
		//case OPENBCI_ACQ_STAGE_FIELDZEROING:
		//	drawBtn(m_btnFieldZeroing, RGB(0, 255, 0), RGB(255, 0, 0), _T("FieldZero On"));
		//	break;
		//case   OPENBCI_ACQ_STAGE_FIELDZERO00:
		//	drawBtn(m_btnFieldZeroOff, RGB(0, 255, 0), RGB(255, 0, 0), _T("FieldZero Off"));
		//	break;
		//case OPENBCI_ACQ_STAGE_FIELDZEROED:
		//case   OPENBCI_ACQ_STAGE_CALIBRATEO00:
		//	drawBtn(m_btnCalibrate, RGB(0, 255, 0), RGB(255, 0, 0), _T("Calibrate"));
		//	break;
		//case   OPENBCI_ACQ_STAGE_SENSAXISING:
		//case   OPENBCI_ACQ_STAGE_SENSAXISED:
		//	drawBtn(m_btnFieldZeroing, RGB(0, 255, 0), RGB(255, 0, 0), _T("FieldZero On"));
			//break;
		default:
			;
	}

	m_nFlash++;
	return true;
}

int CDlgSetupOpenBciCytonDaisy::drawBtn(CButton& btn, COLORREF colorBk, COLORREF colorTxt, CString txt)
{
	CDC *pDC = btn.GetDC();
	CRect r;
	btn.GetClientRect(&r);
	//r.InflateRect(1, 1);// r.DeflateRect(2, 2);
	CFont* def_font = pDC->SelectObject(&m_fontText);

	COLORREF oc;
	if (m_nFlash == 2) {
		pDC->FillSolidRect(r, colorBk);
		oc = pDC->SetTextColor(colorTxt);
	} else {
		pDC->FillSolidRect(r, colorTxt);
		oc = pDC->SetTextColor(colorBk);
	}
	pDC->DrawText(txt, r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	pDC->SetTextColor(oc);
	pDC->SelectObject(def_font);
	btn.ReleaseDC(pDC);

	if (m_pBtnLastDraw != &btn) { //new one?
		if (m_pBtnLastDraw) {
			m_pBtnLastDraw->Invalidate();
		}
	}
	m_pBtnLastDraw = &btn;

	return true;

	//LOGFONT lf;
	//// get LOGFONT structure for the icon font
	//SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lf, 0);
	//CFont f; 
	//f.CreateFontIndirectW(&lf);
	//CFont* pOld = (CFont*) pDC->SelectObject(f);


}


void CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbDeviceType()
{
	if (!m_pDriverBciOpen) return;

	int nId = m_cmbDeviceType.GetCurSel();
	int nT = m_cmbDeviceType.GetCount();
	if ((nId != CB_ERR) && (nT >= 1)) {
		if (m_pDriverBciOpen) {
			if (m_pDriverBciOpen->m_pDeviceBci) {
				switch (nId) {
					case 0:
						m_pDriverBciOpen->m_pDeviceBci->m_uDeviceType = HDWR_COM_OPENBCI_CYTON;
						break;
					case 1:
						m_pDriverBciOpen->m_pDeviceBci->m_uDeviceType = HDWR_COM_OPENBCI_DAISY;
						break;
					default:
						assert(false);

				}
			}
			if (m_pDriverBciOpen->m_aDeviceConfigUserSet) {
				switch (nId) {
					case 0:
						m_pDriverBciOpen->m_aDeviceConfigUserSet->m_nDeviceType = HDWR_COM_OPENBCI_CYTON;
						break;
					case 1:
						m_pDriverBciOpen->m_aDeviceConfigUserSet->m_nDeviceType = HDWR_COM_OPENBCI_DAISY;
						break;
					default:
						assert(false);

				}
			}
		}
	}
}


int CDlgSetupOpenBciCytonDaisy::updateDeviceType()
{
	if (m_pDriverBciOpen) {
		if (m_pDriverBciOpen->m_pDeviceBci) {
			if (HDWR_COM_OPENBCI_CYTON == m_pDriverBciOpen->m_pDeviceBci->m_uDeviceType) {
				m_cmbDeviceType.SetCurSel(0);
			} else if (HDWR_COM_OPENBCI_DAISY == m_pDriverBciOpen->m_pDeviceBci->m_uDeviceType) {
				m_cmbDeviceType.SetCurSel(1);
			}
		}
	}

	return true;
}


void CDlgSetupOpenBciCytonDaisy::OnOptionRecordcommandresponses()
{
	m_bRecordCommandResponse = !m_bRecordCommandResponse;
}


void CDlgSetupOpenBciCytonDaisy::OnInitMenu(CMenu* pMenu)
{
	CDialogEx::OnInitMenu(pMenu);
	//view menu;
	if (m_bRecordCommandResponse) {
		pMenu->CheckMenuItem(ID_OPTION_RECORDCOMMANDRESPONSES, MF_CHECKED | MF_ENABLED | MF_BYCOMMAND);
	} else {
		pMenu->CheckMenuItem(ID_OPTION_RECORDCOMMANDRESPONSES, MF_UNCHECKED | MF_ENABLED | MF_BYCOMMAND);
	}
}


void CDlgSetupOpenBciCytonDaisy::OnLvnItemchangedListOpenbciElectrodes(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	if (m_listOpenBciElectrodes.m_pDrvOpbci) {
		if (m_listOpenBciElectrodes.m_pDrvOpbci->m_pDeviceBci) {
		int i = m_listOpenBciElectrodes.findSrPortItem(pNMLV->iItem);
		m_sActChnl.Format(_T("Pin #%d"), i);

		CAcqChnlGeomxj* pCom = m_listOpenBciElectrodes.m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry[i];

		if (pCom) {
			if (GEOM_EEG_ELTD == pCom->nGeoType) {
				if (pCom->geom.pEetd) {
					m_sActChnl = pCom->geom.pEetd->m_sGivenName;
				}
			}
		}

		}
	}

	*pResult = 0;
}


void CDlgSetupOpenBciCytonDaisy::OnCbnSelchangeCmbImpedanceNptype()
{
	int nCt = m_cmbImpdnChnlType.GetCurSel();
	int nTt = m_cmbImpdnChnlType.GetCount();
	if ((nCt != CB_ERR) && (nTt > 1)) {
		ASSERT(nCt >= ME_OBI_PCHNL);
		ASSERT(nCt <= ME_OBI_BOTHPN);

		m_nImpdnChnlType = nCt;
	}
}


void CDlgSetupOpenBciCytonDaisy::OnBnClickedBtnFindDevices()
{
	CWaitCursor wc;

	if (!m_pDriverBciOpen) return;
	if (!m_pDriverBciOpen->m_pFaceMegSerialPort)  return;

	m_btnConnect.EnableWindow(false);
	m_pDriverBciOpen->DetectDevices();
	 updatePorts();
	m_btnConnect.EnableWindow(true);

}


void CDlgSetupOpenBciCytonDaisy::OnEnChangeEditOpencomTrytime()
{
	UpdateData();
}
