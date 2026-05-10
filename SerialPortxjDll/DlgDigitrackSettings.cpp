// DlgDigitrackSettings.cpp : implementation file
//

#include "stdafx.h"
//#include "SerialPortxjDll.h"
#include "DlgDigitrackSettings.h"
#include "DlgSPset.h"
#include "DlgIlluminatorFiringRate.h"
#include "DlgProgramOptions.h"
#include "DlgROMFile.h"
#include "DlgSystemFeatures.h"

bool m_bStopTracking; /* flag that tells the thread to stop tracking */
bool m_bIsTracking;   /* flag that specifies if we are tracking */
UINT FillTrackingTable(LPVOID pParam); /* FillTrackingTable thread declaration */

// CDlgDigitrackSettings dialog
/*****************************************************************
Name:				FillTrackingTable

Inputs:
	input LPVOID pParam - normal thread input

Return Value:
	UINT - normal thread return

Description:  
	This is the thread call that controls the collection of data

	This thread allows the user to perform other tasks
	within the program while data is being collected
*****************************************************************/
UINT FillTrackingTable( LPVOID pParam)
{
	HWND hWnd = (HWND)pParam;

	while ( !m_bStopTracking )
	{
		/*
		 * while tracking, post messages to fill the list
		 */
		if (m_bIsTracking)
			::PostMessage(hWnd, WM_FILL_LIST, 0, 0);// SendMessage(hWnd, WM_FILL_LIST, 0, 0);
		else
			m_bStopTracking = TRUE;
	}/* while */

	/* when tracking stopped, kill the thread */
	m_bStopTracking = FALSE;
	AfxEndThread( 0, TRUE );
	return 0;
} /* FillTrackingTable */

IMPLEMENT_DYNAMIC(CDlgDigitrackSettings, CDialog)
CDlgDigitrackSettings::CDlgDigitrackSettings(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgDigitrackSettings::IDD, pParent)
	, m_pCommandHandlxj(NULL)
	, m_szToolType(_T(""))
	, m_szManufID(_T(""))
	, m_szToolRev(_T(""))
	, m_szSystemMode(_T(""))
	, m_szSerialNo(_T(""))
	, m_szPhysicalPort(_T(""))
	, m_bPortInitialized(FALSE)
	, m_bPortEnabled(FALSE)
	, m_nTrackingMode(0)
	, m_bTrackOOV(FALSE)
	, m_szFrameNumber(_T(""))
	, m_bPortUnoccupied(FALSE)
	, m_bInterference(FALSE)
	, m_bPortOccupied(FALSE)
	, m_uDigiTrackSystem(0)
	, m_portNameCurnt(_T(""))
{
	this->m_bResetHardware = false;
	this->m_bSystemInitialized = false;
	this->m_bPortsActivated = false;
	this->m_nCOMPort = 0;
	this->pMainMenu = NULL;
	this->m_hIcon = NULL;
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON_SERIAL);

}

CDlgDigitrackSettings::~CDlgDigitrackSettings()
{
}

CString initNameDigiTracker(_T("mmxdigitrk.ini"));
int CDlgDigitrackSettings::_xsaveDigitTrackInit(void)
{
	TCHAR *pWP = new TCHAR[MAX_PATH*2];
	::GetWindowsDirectory(pWP, MAX_PATH);
	CString s;
	s.Format(_T("%s\\%s"),pWP,initNameDigiTracker);
	CFile myFile;
	CFileException fileException;
	
	
	if (myFile.Open(s, CFile::modeCreate | CFile::modeWrite, &fileException )){
		CArchive ar(&myFile, CArchive::store);
		ar << this->m_portNameCurnt;
		ar << this->m_trckSystCurrent;

		ar.Flush();
		ar.Close();
		myFile.Close();
	}
	//		TRACE( "Can't creat and write file %s, error = %u\n"),s, fileException.m_cause );
	delete []pWP;
	return true;
}

int CDlgDigitrackSettings::_xopenDigitTrackInit(void)
{
	////find window system program location;
	//this->m_portNameCurnt = "COM2";
	//this->m_trckSystCurrent = "AURORA";

	////
	//char *pWP = new char[MAX_PATH];
	//::GetWindowsDirectory(pWP, MAX_PATH);
	//CString s;
	//s.Format(_T("%s\\%s"),pWP,initNameDigiTracker);
	//CFile myFile;
	//CFileException fileException;
	//TRY{
	//	if (myFile.Open(s, CFile::modeRead, &fileException )){
	//		//TRACE( "Can't open file %s, error = %u\n"),s, fileException.m_cause );
	//		//return false;
	//		CArchive ar(&myFile,CArchive::load);
	//		ar >> this->m_portNameCurnt;
	//		ar >> this->m_trckSystCurrent;
	//		ar.Close();
	//		myFile.Close();
	//	}
	//}CATCH(CFileException, e){
	//	
	//}END_CATCH;
	////init CArchive;
	//delete []pWP;
	return true;
}

void CDlgDigitrackSettings::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TRACKING_LIST, m_ctlTrackingList);
	DDX_Control(pDX, IDC_PORT_HANDLES, m_ctlPortHandleCB);
	DDX_Text(pDX, IDC_TOOL_TYPE, m_szToolType);
	DDX_Text(pDX, IDC_MANUF_ID, m_szManufID);
	DDX_Text(pDX, IDC_TOOL_REV, m_szToolRev);
	DDX_Text(pDX, IDC_SYSTEMMODE, m_szSystemMode);
	DDX_Text(pDX, IDC_SERIAL_NO, m_szSerialNo);
	DDX_Text(pDX, IDC_PHYSICAL_PORT, m_szPhysicalPort);
	DDX_Check(pDX, IDC_PORT_INIT, m_bPortInitialized);
	DDX_Check(pDX, IDC_PORT_ENABLED, m_bPortEnabled);
	DDX_Radio(pDX, IDC_TRACKING_TX, m_nTrackingMode);
	DDX_Check(pDX, IDC_TRACKING_REPORT_OOV, m_bTrackOOV);
	DDX_Control(pDX, IDC_FRAME_NO, m_ctlFrameNo);
	DDX_Text(pDX, IDC_FRAME_NO, m_szFrameNumber);
	DDX_Check(pDX, IDC_PORT_UNOCCUPIED, m_bPortUnoccupied);
	DDX_Control(pDX, IDC_COMBO_PORTNAME, m_cbPortName);
	DDX_Control(pDX, IDC_COMBO_DIGITRACK_TYPE, m_cbTrackSystem);
	//DDX_CBString(pDX, IDC_COMBO_PORTNAME, m_portNameCurnt);
}


BEGIN_MESSAGE_MAP(CDlgDigitrackSettings, CDialog)
	ON_BN_CLICKED(IDC_RESET_SYSTEM, OnBnClickedResetSystem)
	ON_BN_CLICKED(IDC_INITIALIZE_SYSTEM, OnBnClickedInitializeSystem)
	ON_BN_CLICKED(IDC_ACTIVATE_PORTS, OnBnClickedActivatePorts)
	ON_BN_CLICKED(IDC_TRACKING_BUT, OnBnClickedTrackingBut)
	ON_BN_CLICKED(IDC_PORT_INIT, OnBnClickedPortInit)
	ON_BN_CLICKED(IDC_PORT_ENABLED, OnBnClickedPortEnabled)
	ON_CBN_SELCHANGE(IDC_PORT_HANDLES, OnCbnSelchangePortHandles)
	ON_COMMAND(ID_FILE_EXIT, OnFileExit)
	ON_COMMAND(ID_OPTIONS_ILLUMINATORFIRINGRATE, OnOptionsIlluminatorfiringrate)
	ON_COMMAND(ID_OPTIONS_PROGRAMOPTIONS, OnOptionsProgramoptions)
	ON_COMMAND(ID_SETTINGS_COMPORTSETTINGS, OnSettingsComportsettings)
	ON_COMMAND(ID_SETTINGS_ROMFILESETTINGS, OnSettingsRomfilesettings)
	ON_COMMAND(ID_SYSTEM_ACTIVATEPORTS, OnSystemActivateports)
	ON_COMMAND(ID_SYSTEM_INITIALIZESYSTEM, OnSystemInitializesystem)
	ON_COMMAND(ID_SYSTEM_STARTTRACKING, OnSystemStarttracking)
	ON_COMMAND(ID_SYSTEM_STOPTRACKING, OnSystemStoptracking)
	ON_COMMAND(ID_VIEW_SYSTEMPROPERTIES, OnViewSystemproperties)
	ON_WM_QUERYDRAGICON()
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	//ON_MESSAGE(WM_FILL_LIST, nGetSystemTransformData)
	//ON_MESSAGE(WM_COM_PORT_TO, nComPortTimeout)

	ON_CBN_SELCHANGE(IDC_COMBO_PORTNAME, OnCbnSelchangeComboPortname)
	ON_CBN_SELCHANGE(IDC_COMBO_DIGITRACK_TYPE, OnCbnSelchangeComboDigitrackType)
	ON_BN_CLICKED(IDC_BTN_OK, OnBnClickedBtnOk)
END_MESSAGE_MAP()

int CDlgDigitrackSettings::_dlg2data(void)
{
	if(this->m_pCommandHandlxj){
		this->UpdateData(true);
		this->m_pCommandHandlxj->m_bResetHardware = this->m_bResetHardware;
		this->m_pCommandHandlxj->m_bSystemInitialized = this->m_bSystemInitialized;
		this->m_pCommandHandlxj->m_bPortsActivated = this->m_bPortsActivated;
		this->m_pCommandHandlxj->m_nPortCurrent = this->m_nCOMPort;
		this->m_pCommandHandlxj->m_bTrackOOV = this->m_bTrackOOV;
		this->m_pCommandHandlxj->m_nTrackingMode = this->m_nTrackingMode;
		this->getSPortName(true);
		this->getDigTrksystemName(true);
		if(this->m_pCommandHandlxj->m_pSerialPortxjx){
			this->m_pCommandHandlxj->m_pSerialPortxjx->m_stCurrentPortName = this->m_portNameCurnt;
			this->m_pCommandHandlxj->m_pSerialPortxjx->m_uDigitrackSystem  = this->m_uDigiTrackSystem;
		}
		return true;
	}
	return 0;
}

int CDlgDigitrackSettings::_data2dlg(void)
{
	//int m_bIsTracking;
	//BOOL m_bStopTracking;

	if(this->m_pCommandHandlxj){
		this->m_bResetHardware = this->m_pCommandHandlxj->m_bResetHardware;
		this->m_bSystemInitialized = this->m_pCommandHandlxj->m_bSystemInitialized;
		this->m_bPortsActivated = this->m_pCommandHandlxj->m_bPortsActivated;
		this->m_nCOMPort = this->m_pCommandHandlxj->m_nPortCurrent;
		this->m_bTrackOOV = this->m_pCommandHandlxj->m_bTrackOOV;
		this->m_nTrackingMode = this->m_pCommandHandlxj->m_nTrackingMode;
		if(this->m_pCommandHandlxj->m_pSerialPortxjx){
			this->m_portNameCurnt = this->m_pCommandHandlxj->m_pSerialPortxjx->m_stCurrentPortName;
			this->m_uDigiTrackSystem = this->m_pCommandHandlxj->m_pSerialPortxjx->m_uDigitrackSystem;
		}
		this->getSPortName(false);
		this->getDigTrksystemName(false);
		this->UpdateData(false);
		return true;
	}
	return 0;
}


// CDlgDigitrackSettings message handlers

BOOL CDlgDigitrackSettings::OnInitDialog()
{
	CDialog::OnInitDialog();

	/*
	if(!this->m_pCommandHandlxj){
		this->m_pCommandHandlxj = new CDigTrkCommandHandlxj();
	}
	*/
	m_hAccel = LoadAccelerators(NULL, MAKEINTRESOURCE(IDR_MAIN_MENU));

	/*
	 * setup the table headings
	 */
	m_ctlTrackingList.InsertColumn( 0, _T("Handle"), LVCFMT_LEFT, 49, -1 );
	m_ctlTrackingList.InsertColumn( 1, _T("Port"), LVCFMT_LEFT, 34, -1 );
	m_ctlTrackingList.InsertColumn( 2, _T("Tx"), LVCFMT_LEFT, 65, -1 );
	m_ctlTrackingList.InsertColumn( 3, _T("Ty"), LVCFMT_LEFT, 60, -1 );
	m_ctlTrackingList.InsertColumn( 4, _T("Tz"), LVCFMT_LEFT, 60, -1 );
	m_ctlTrackingList.InsertColumn( 5, _T("Qo"), LVCFMT_LEFT, 60, -1 );
	m_ctlTrackingList.InsertColumn( 6, _T("Qx"), LVCFMT_LEFT, 60, -1 );
	m_ctlTrackingList.InsertColumn( 7, _T("Qy"), LVCFMT_LEFT, 60, -1 );
	m_ctlTrackingList.InsertColumn( 8, _T("Qz"), LVCFMT_LEFT, 60, -1 );
	m_ctlTrackingList.InsertColumn( 9, _T("Error"), LVCFMT_LEFT, 56, -1 );
	m_ctlTrackingList.InsertColumn( 10, _T("Status"), LVCFMT_LEFT, 42, -1 );

	m_ctlTrackingList.SetExtendedStyle(LVS_EX_FULLROWSELECT );


	/*
	 * set initial dialog mode
	 */
	m_szSystemMode = "Setup Mode";
	SetMode( MODE_PRE_INIT );
	UpdateData(false);

	/* variable initialization */
	m_bStopTracking = FALSE;
	m_bIsTracking = FALSE;
	m_bResetHardware = FALSE;
	m_bSystemInitialized = FALSE;
	m_bPortsActivated = FALSE;

	m_nCOMPort = 0;



	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgDigitrackSettings::OnBnClickedResetSystem()
{
	//CWaitCursor
	//	wait;

	//int
	//	nRet = 0;

	///*
	// * read the reset variable from the ini file, this tells us
	// * if you want to reset the system.
	// */
	///* 
	// * This feature is useful for debugging only, m_bResetHardware is set to 
	// * TRUE to disable it. 
	// */
	//ReadINIParm( _T("Communication"), _T("Reset Hardware"), _T("0"), 2, &m_bResetHardware );
	//
	//m_bResetHardware = TRUE;

	//ReadINIParm( _T("Communication"), "COM Port"), "0"), sizeof(m_nCOMPort), &m_nCOMPort );

	//m_pCommandHandlxj->closeComPorts();//closeComPorts();
	//if (!m_pCommandHandlxj->openComPort( m_nCOMPort ))
	//{
	//	MessageBox( "COM Port could not be opened.  "
	//	"Check your COM Port settings and\n"
	//	"make sure you system is turned on."),
	//	"COM ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//	return;
	//} /* if */ 


	//if ( m_bResetHardware )
	//{
	//	if( !m_pCommandHandlxj->hardWareReset() )
	//		return;		

	//	if ( !m_pCommandHandlxj->setSystemComParms( 0, 0, 0, 0, 0))
	//		return;
	//} /* if */

	///*
	// * set the new mode
	// */
	//m_szSystemMode = "Setup Mode";
	//SetMode( MODE_PRE_INIT );
	//MessageBox( "System reset successful"), "Reset"), MB_ICONINFORMATION|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//UpdateData(false);
	//this->_dlg2data();


}

void CDlgDigitrackSettings::OnBnClickedInitializeSystem()
{
	//int
	//	nBaudRate = 0,
	//	nStopBits = 0,
	//	nParity   = 0,
	//	nDataBits = 0,
	//	nHardware = 0;

	//CWaitCursor
	//	wait;

	///*
	// * read the COM port parameters from the ini file
	// */
	//ReadINIParm( "Communication"), "Baud Rate"), "0"), sizeof(nBaudRate), &nBaudRate );
	//ReadINIParm( "Communication"), "Stop Bits"), "0"), sizeof(nStopBits), &nStopBits );
	//ReadINIParm( "Communication"), "Parity"), "0"), sizeof(nParity), &nParity );
	//ReadINIParm( "Communication"), "Data Bits"), "0"), sizeof(nDataBits), &nDataBits );
	//ReadINIParm( "Communication"), "Hardware"), "0"), sizeof(nHardware), &nHardware );
	//ReadINIParm( "Communication"), "COM Port"), "0"), sizeof(m_nCOMPort), &m_nCOMPort );

	///* 
	// * This feature is useful for debugging only, m_bResetHardware is set to 
	// * TRUE to disable it. 
	// */
	//ReadINIParm( "Communication"), "Reset Hardware"), "0"), 2, &m_bResetHardware );
	//m_bResetHardware = TRUE;

	///*
	// * close, then open the port
	// */
	//this->m_pCommandHandlxj->closeComPorts();
	//if (!m_pCommandHandlxj->openComPort( m_nCOMPort ))
	//{
	//	MessageBox( "COM Port could not be opened.  "
	//	"Check your COM Port settings and\n"
	//	"make sure you system is turned on."),
	//	"COM ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//	return;
	//} /* if */

	///*
	// * if we are supposed to reset, call the reset now
	// */
	//if ( m_bResetHardware )
	//{
	//	if (!m_pCommandHandlxj->hardWareReset())
	//		return;
	//}/* if */

	///*
	// * set the System COM Port parameters, then the computers COM Port parameters.
	// * if that is successful, initialize the system
	// */
	//if(m_pCommandHandlxj->setSystemComParms( nBaudRate, nDataBits, nParity, nStopBits, nHardware ))
	//{
	//	if(m_pCommandHandlxj->setCompCommParms( nBaudRate, nDataBits, nParity, nStopBits, nHardware ))
	//	{
	//		if(m_pCommandHandlxj->initializeSystem())
	//		{
	//			/*
	//			 * get the system information
	//			 */
	//			if (!m_pCommandHandlxj->getSystemInfo())
	//			{
	//				/*
	//				 * Check system type: Polaris, Polaris Accedo, and Aurora
	//				 */
	//				MessageBox( "Could not determine type of system\n"
	//				"(POLARIS, POLARIS ACCEDO or AURORA)\n"
	//				"Please contact Northern Digital Inc. for assistance"),
	//				"INIT ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//				return;
	//			} /* if */

	//			/* 
	//			 * Set firing rate if system type is Polaris or Polaris Accedo.
	//			 */
	//			if ( (m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem == POLARIS_SYSTEM ) ||
	//				 (m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem == ACCEDO_SYSTEM))
	//			{
	//				m_pCommandHandlxj->setFiringRate(); 
	//			}/* if */
	//			m_szSystemMode = "System Initialized";
	//			SetMode( MODE_INIT );
	//			UpdateData(false);
	//			m_bSystemInitialized = TRUE;
	//			MessageBox( "System successfully intialized"), "Initialization"), MB_ICONINFORMATION|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//			this->_dlg2data();//add by jing
	//			return;
	//		} /* if */
	//		else
	//		{
	//			MessageBox( "System could not be initialized. "
	//			"Check your COM Port settings, make sure your\n"
	//			"system is turned on and the system components are compatible."),
	//			"INIT ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//		}/* else */
	//	}/* if */
	//}/* if */

}

int CDlgDigitrackSettings::SetMode(int nMode)
{
//	bool
//		bTrackingMode = FALSE,
//		bPreInitialization = FALSE,
//		bInitialized = FALSE;
//
//	pMainMenu = GetMenu();
//
//	switch (nMode)
//	{
//		case MODE_PRE_INIT:
//			{
//				bPreInitialization = TRUE;
//				break;
//			} /* case */
//		case MODE_INIT:
//			{
//				bInitialized = TRUE;
//				bPreInitialization = FALSE;
//				m_bPortsActivated = FALSE;
//				break;
//			} /* case */
//		case MODE_ACTIVATED:
//			{
//				bInitialized = TRUE;
//				break;
//			} /* case */
//		case MODE_TRACKING:
//			{
//				bTrackingMode = TRUE;
//				break;
//			} /* case */		
//	} /* switch */
//
//	if ( nMode == MODE_PRE_INIT || nMode == MODE_INIT )
//	{
//		m_ctlPortHandleCB.ResetContent();
//		m_ctlTrackingList.DeleteAllItems();
//		GetDlgItem( IDC_PORT_HANDLES )->EnableWindow( FALSE );
//		GetDlgItem( IDC_PORT_ENABLED )->EnableWindow( FALSE );
//		GetDlgItem( IDC_TRACKING_BUT )->SetWindowText(_T("&Start Tracking");
//		bInitialized = TRUE;				
//		m_szManufID = _T("");
//		m_szPhysicalPort = _T("");
//		m_bPortEnabled = FALSE;
//		m_bPortInitialized = FALSE;
//		m_szSerialNo = _T("");
//		m_szToolRev = _T("");
//		m_szToolType = _T("");
//		UpdateData(false);
//	} /* if */
//
///* buttons */
//	GetDlgItem( IDC_RESET_SYSTEM )->EnableWindow( !bTrackingMode );
//	GetDlgItem( IDC_INITIALIZE_SYSTEM )->EnableWindow( !bTrackingMode );
//	GetDlgItem( IDC_ACTIVATE_PORTS )->EnableWindow( !bPreInitialization && !bTrackingMode );
//	GetDlgItem( IDC_TRACKING_BUT )->EnableWindow( bInitialized && !bPreInitialization && m_bPortsActivated || bTrackingMode );
//
///* fields */
//	GetDlgItem( IDC_TRACKING_TX )->EnableWindow( bTrackingMode );
//	GetDlgItem( IDC_TRACKING_BX )->EnableWindow( bTrackingMode );
//	GetDlgItem( IDC_TRACKING_REPORT_OOV )->EnableWindow( bTrackingMode );
//
///* menu options */
//	pMainMenu->EnableMenuItem( ID_SYSTEM_INITIALIZESYSTEM, bTrackingMode );
//	pMainMenu->EnableMenuItem( ID_SYSTEM_ACTIVATEPORTS, bPreInitialization || bTrackingMode );
//	pMainMenu->EnableMenuItem( ID_SYSTEM_STARTTRACKING, bPreInitialization || bTrackingMode || !m_bPortsActivated);
//	pMainMenu->EnableMenuItem( ID_SYSTEM_STOPTRACKING, !bTrackingMode );
//	pMainMenu->EnableMenuItem( ID_CSVFILELOGGING_OPTIONS, bTrackingMode );
//	pMainMenu->EnableMenuItem( ID_VIEW_SYSTEMPROPERTIES, bPreInitialization || bTrackingMode );
//	pMainMenu->EnableMenuItem( ID_OPTIONS_ILLUMINATORFIRINGRATE, 
//							   bPreInitialization || bTrackingMode ||
//							   this->m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem == AURORA_SYSTEM );
//	pMainMenu->EnableMenuItem( ID_SETTINGS_COMPORTSETTINGS, bTrackingMode );
//	pMainMenu->EnableMenuItem( ID_SETTINGS_ROMFILESETTINGS, bTrackingMode );
//
//	pMainMenu->EnableMenuItem( ID_OPTIONS_PROGRAMOPTIONS, bTrackingMode );
//
	return true;
}

void CDlgDigitrackSettings::OnBnClickedActivatePorts()
{
	nActivatePorts();
}

void CDlgDigitrackSettings::OnBnClickedTrackingBut()
{
	//CWaitCursor wait;

	//CString szButtonText;

	//GetDlgItem( IDC_TRACKING_BUT )->GetWindowText( szButtonText );

	///* if the text read Start, then we start, else we stop tracking */
	//if (  szButtonText == "&Start Tracking" ){
	//	nStartTracking();
	//}else{
	//	nStopTracking();
	//}
	this->_dlg2data();

}

int CDlgDigitrackSettings::nActivatePorts(void)
{
	//CWaitCursor wait;

	//char pszPortID[9];
	//int
	//	i = 0;

	///*
	// * if we can active the ports, we then fill the port information
	// * on the main dialog
	// */
	//if (m_pCommandHandlxj->activateAllPorts())
	//{
	//	m_bPortsActivated = TRUE;

	//	m_ctlPortHandleCB.ResetContent();
	//	m_ctlTrackingList.DeleteAllItems();

	//	m_szManufID = _T("");
	//	m_szPhysicalPort = _T("");
	//	m_bPortEnabled = FALSE;
	//	m_bPortInitialized = FALSE;
	//	m_szSerialNo = _T("");
	//	m_szToolRev = _T("");
	//	m_szToolType = _T("");
	//	UpdateData(false);

	//	for ( int i = NO_HANDLES; i > 0; i-- )
	//	{
	//		if ( m_pCommandHandlxj->m_dtHandleInformation[i].HandleInfo.bInitialized == 1 ) 
	//		{
	//			sprintf( pszPortID, "%02X"), i );
	//			if( m_pCommandHandlxj->m_dtHandleInformation[i].szToolType[1] != '8' )
	//			{
	//				m_ctlTrackingList.InsertItem( 0, NULL );
	//				m_ctlTrackingList.SetItemText( 0, 1, 
	//					m_pCommandHandlxj->m_dtHandleInformation[i].szPhysicalPort );

	//				m_ctlTrackingList.SetItemText( 0, 0, pszPortID );
	//			}/* if */
	//			m_ctlPortHandleCB.AddString( pszPortID );
	//		} /* if */
	//	} /* for */
	//	GetDlgItem( IDC_PORT_HANDLES )->EnableWindow( TRUE );
	//	SetMode( MODE_ACTIVATED );

	//	if (!m_bIsTracking){
	//		MessageBox( "Ports successfully activated"), "Port Activation"), 
	//					MB_ICONINFORMATION|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//	}
	//	this->_dlg2data();//add by jing
	//	return 1;
	//} /* if */

	//m_bPortsActivated = FALSE;

	//MessageBox( "Ports could not be activated.\n"
	//"Check your SROM image file settings and\n"
	//"make sure your system is turned on and initialized."),
	//"PORT ACTIVATION ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//SetMode( MODE_PRE_INIT );
	return 0;

}
//
//LONG CDlgDigitrackSettings::nComPortTimeout(UINT wParam, LONG lParam)
//{
//
//	//switch (wParam)
//	//{
//	//	/* if close application was choosen */
//	//	case ERROR_TIMEOUT_CLOSE:
//	//	{
//	//		m_bIsTracking = FALSE;
//	//		PostMessage( WM_CLOSE, 0, 0l );
//	//		break;
//	//	}
//	//	/* if restart application was selected */
//	//	case ERROR_TIMEOUT_RESTART:
//	//	{
//	//		m_bIsTracking = FALSE;
//	//		m_pCommandHandlxj->closeComPorts();
//	//		m_szSystemMode = "Setup Mode";
//	//		SetMode( MODE_PRE_INIT );
//	//		UpdateData(false);
//	//		break;
//	//	}
//	//	/* if retry was choosen */
//	//	case ERROR_TIMEOUT_CONT:
//	//		break;
//	//}; /* switch */
//
//	return 0;
//}
//
void CDlgDigitrackSettings::OnBnClickedPortInit()
{
	//int
	//	nPortHandle = 0,
	//	nSelection = 0;
	//CString
	//	szPortHandle = "";

	//nSelection = m_ctlPortHandleCB.GetCurSel();
	//m_ctlPortHandleCB.GetLBText( nSelection, szPortHandle );

	///* get the port handle */
	//nPortHandle = uASCIIToHex( szPortHandle.GetBuffer(0), 2 );

	//UpdateData( true );

	///* 
	// * enable or disable the port depending on the status of
	// * the check box
	// */
	//	
	//if ( !m_bPortEnabled )
	//		m_pCommandHandlxj->disablePort( nPortHandle );
	//else
	//		m_pCommandHandlxj->nEnableOnePorts( nPortHandle );
}

void CDlgDigitrackSettings::OnSysCommand(UINT nID, LPARAM lParam)
{
	// TODO: Add your message handler code here and/or call default

	CDialog::OnSysCommand(nID, lParam);
}

void CDlgDigitrackSettings::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		//SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);
		PostMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

void CDlgDigitrackSettings::OnBnClickedPortEnabled()
{
	//int
	//	nPortHandle = 0,
	//	nSelection = 0;
	//CString
	//	szPortHandle = "";

	//nSelection = m_ctlPortHandleCB.GetCurSel();
	//m_ctlPortHandleCB.GetLBText( nSelection, szPortHandle );

	///* get the port handle */
	//nPortHandle = uASCIIToHex( szPortHandle.GetBuffer(0), 2 );

	//UpdateData( true );

	///* 
	// * enable or disable the port depending on the status of
	// * the check box
	// */
	//	
	//if ( !m_bPortEnabled )
	//		m_pCommandHandlxj->disablePort( nPortHandle );
	//else
	//		m_pCommandHandlxj->nEnableOnePorts( nPortHandle );
}

void CDlgDigitrackSettings::OnCbnSelchangePortHandles()
{
	//int
	//	nPortHandle = 0,
	//	nSelection = 0;
	//CString
	//	szPortHandle = "";

	//nSelection = m_ctlPortHandleCB.GetCurSel();
	//m_ctlPortHandleCB.GetLBText( nSelection, szPortHandle );

	//nPortHandle = uASCIIToHex( szPortHandle.GetBuffer(0), 2 );

	///* fill the form with the info that pertains to the selected handle */
	//m_szManufID = m_pCommandHandlxj->m_dtHandleInformation[nPortHandle].szManufact;
	//m_szPhysicalPort = m_pCommandHandlxj->m_dtHandleInformation[nPortHandle].szPhysicalPort;
	//m_bPortEnabled = m_pCommandHandlxj->m_dtHandleInformation[nPortHandle].HandleInfo.bEnabled;
	//m_bPortInitialized = m_pCommandHandlxj->m_dtHandleInformation[nPortHandle].HandleInfo.bInitialized;
	//m_szSerialNo = m_pCommandHandlxj->m_dtHandleInformation[nPortHandle].szSerialNo;
	//m_szToolRev = m_pCommandHandlxj->m_dtHandleInformation[nPortHandle].szRev;
	//m_szToolType = m_pCommandHandlxj->m_dtHandleInformation[nPortHandle].szToolType;

	//if (!m_bIsTracking)
	//	GetDlgItem( IDC_PORT_ENABLED )->EnableWindow( TRUE );

	UpdateData( false );

}

void CDlgDigitrackSettings::OnFileExit()
{
	CDialog::OnCancel();	
}

void CDlgDigitrackSettings::OnOptionsIlluminatorfiringrate()
{
	//CDlgIlluminatorFiringRate
	//	*FiringRate = NULL;

	//if( (m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem == POLARIS_SYSTEM) ||
	//	(m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem == ACCEDO_SYSTEM))
	//{
	//	FiringRate = new CDlgIlluminatorFiringRate;

	//	if ( FiringRate )
	//	{
	//		FiringRate->m_nTypeOfSystem = m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem;
	//		FiringRate->DoModal();
	//		m_pCommandHandlxj->setFiringRate();
	//		delete( FiringRate );
	//	} /* if */
	//	else
	//	{
	//		MessageBox( "Illuminator Activation Rate Dialog could not be opened. "
	//		"\nPlease contact Northern Digital Inc. for assistance."),
	//		"Activation Rate Settings Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );		
	//	} /* else */
	//}/* if */
}

void CDlgDigitrackSettings::OnOptionsProgramoptions()
{
	//CDlgProgramOptions
	//	*ProgramOptions = NULL;

	//ProgramOptions = new CDlgProgramOptions;

	//if ( ProgramOptions )
	//{
	//	ProgramOptions->DoModal();
	//	ReadINIParm( "Logging Options"), "Log File Name"), ""), MAX_PATH, m_pCommandHandlxj->m_szLogFile );
	//	ReadINIParm( "Logging Options"), "Log To File"), ""), 2, &m_pCommandHandlxj->m_bLogToFile );
	//	ReadINIParm( "Logging Options"), "Date Time Stamp"), ""), 2, &m_pCommandHandlxj->m_bDateTimeStampFile );
	//	delete( ProgramOptions );
	//} /* if */
	//else
	//{
	//	MessageBox( "Program Options Dialog could not be opened. "
	//	"\nPlease contact Northern Digital Inc. for assistance."),
	//	"Program Options Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );		
	//} /* else */	
}

void CDlgDigitrackSettings::OnSettingsComportsettings()
{
	//CDlgSerialPortSetup
	//	*COMPortSettings = NULL;

	//COMPortSettings = new CDlgSerialPortSetup;

	//if ( COMPortSettings )
	//{
	//	COMPortSettings->DoModal();
	//	delete( COMPortSettings );
	//} /* if */
	//else
	//{
	//	MessageBox( "COM Port Settings Dialog could not be opened. "
	//	"\nPlease contact Northern Digital Inc. for assistance."),
	//	"COM Settings Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );		
	//} /* else */
}

void CDlgDigitrackSettings::OnSettingsRomfilesettings()
{
	CDlgROMFile
		*ROMFiles = NULL;

	ROMFiles = new CDlgROMFile;

	if ( ROMFiles )
	{
		/* 
		 * we need to know what system we are connect to so we need to
		 * initialize the system if not already done.
		 */
		if ( !m_bSystemInitialized )
			OnBnClickedInitializeSystem();
		ROMFiles->m_nNoActivePorts = m_pCommandHandlxj->m_dtSystemInformation.nNoActivePorts;
		ROMFiles->m_nNoPassivePorts = m_pCommandHandlxj->m_dtSystemInformation.nNoPassivePorts;
		ROMFiles->m_nNoMagneticPorts = m_pCommandHandlxj->m_dtSystemInformation.nNoMagneticPorts;
		/* EC-03-0071 */
		ROMFiles->m_nTypeofSystem = m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem;
		ROMFiles->DoModal();
		delete( ROMFiles );
	} /* if */
	else
	{
		//MessageBox( "SROM Image Files Dialog could not be opened. "
		//"\nPlease contact Northern Digital Inc. for assistance."),
		//"SROM Image Files Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );		
	} /* else */
}

void CDlgDigitrackSettings::OnSystemActivateports()
{
	OnBnClickedActivatePorts();	
}

void CDlgDigitrackSettings::OnSystemInitializesystem()
{
	OnBnClickedInitializeSystem();	
}

void CDlgDigitrackSettings::OnSystemStarttracking()
{
	nStartTracking();
}

void CDlgDigitrackSettings::OnSystemStoptracking()
{
	nStopTracking();
}

void CDlgDigitrackSettings::OnViewSystemproperties()
{
	CDlgSystemFeatures
		*SystemFeatures = NULL;

	SystemFeatures = new CDlgSystemFeatures;

	if ( SystemFeatures )
	{
		/* if we are connected to a POLARIS set the POLARIS variables */
		m_pCommandHandlxj->getSystemInfo();
		if ( (m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem == POLARIS_SYSTEM) ||
			 (m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem == ACCEDO_SYSTEM) )
		{
			SystemFeatures->setVariables( m_pCommandHandlxj->m_dtSystemInformation.szVersionInfo,
										  m_pCommandHandlxj->m_dtSystemInformation.nNoActivePorts,
										  m_pCommandHandlxj->m_dtSystemInformation.nNoPassivePorts,
										  m_pCommandHandlxj->m_dtSystemInformation.nNoActWirelessPorts,
										  m_pCommandHandlxj->m_dtSystemInformation.nNoActTIPPorts,
										  m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem );
		} /* if */
		else
		{
			/* if we are connected to a AURORA set the AURORA variables */
			SystemFeatures->setVariables( m_pCommandHandlxj->m_dtSystemInformation.szVersionInfo,
										  m_pCommandHandlxj->m_dtSystemInformation.nNoMagneticPorts,
										  m_pCommandHandlxj->m_dtSystemInformation.nNoFGs,
										  m_pCommandHandlxj->m_dtSystemInformation.nNoFGCards,
										  m_pCommandHandlxj->m_dtSystemInformation.nTypeofSystem );
		} /* else */
		SystemFeatures->DoModal();
		delete( SystemFeatures );
	} /* if */
	else
	{
		//MessageBox( "System Features Dialog could not be opened. "
		//"\nPlease contact Northern Digital Inc. for assistance."),
		//"System Features Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );		
	} /* else */
}

int CDlgDigitrackSettings::nStopTracking(void)
{
	if ( this->m_pCommandHandlxj->stopTracking() )
	{
		/*
		 * set the variable that will stop the thread.
		 * set the text on the dialog and put program in proper mode.
		 */
		//m_bIsTracking = FALSE;
		//m_bStopTracking = TRUE;
		//GetDlgItem( IDC_TRACKING_BUT )->SetWindowText("&Start Tracking");

		//m_szSystemMode = "System Initialized";
		//SetMode( MODE_ACTIVATED );
		//GetDlgItem( IDC_TRACKING_BUT )->SetWindowText(_T("&Start Tracking");
		//if ( m_ctlPortHandleCB.GetCurSel() > -1 )
		//	GetDlgItem( IDC_PORT_ENABLED )->EnableWindow( TRUE );
		//UpdateData(false);

		return 1;
	} /* if */

	return 0;
}

int CDlgDigitrackSettings::nStartTracking(void)
{
	if ( m_pCommandHandlxj->startTracking() )
	{
		/*
		 * if we can start tracking, set the appropriate window text,
		 * start the tracking thread and set the mode.
		 */
		//GetDlgItem( IDC_TRACKING_BUT )->SetWindowText(_T("S&top Tracking");

		//AfxBeginThread( FillTrackingTable,
		//			  m_hWnd,
		//			  THREAD_PRIORITY_NORMAL,
		//			  0,
		//			  0 );

		//m_bIsTracking = TRUE;
		//m_bStopTracking = FALSE;

		//m_szSystemMode = "System Tracking";
		//GetDlgItem( IDC_TRACKING_BUT )->SetWindowText(_T("S&top Tracking");
		//GetDlgItem( IDC_PORT_ENABLED )->EnableWindow( FALSE );
		//SetMode( MODE_TRACKING );
		///* EC-03-0071 */
		//if (m_ctlPortHandleCB.GetCount() > 0)
		//{
		//	m_ctlPortHandleCB.SetCurSel( 0 );
		//	OnCbnSelchangePortHandles();
		//}
		UpdateData(false);

		return 1;
	} /* if */

	return 0;
}
/*
int CDlgDigitrackSettings::setSerialPortxjx(CSerialPortxjx* pSerialPortxjx)
{
	if(this->m_pCommandHandlxj){
		return this->m_pCommandHandlxj->setSerialPortxjx(pSerialPortxjx);
	}
	return false;
}
*/
BOOL CDlgDigitrackSettings::DestroyWindow()
{
	/*
	 * if we are tracking, stop. Then close com port and do clean up
	 */
	if ( m_bIsTracking )
		nStopTracking();
	this->m_pCommandHandlxj->closeComPorts();
	if ( m_pCommandHandlxj )
		delete ( m_pCommandHandlxj );

	return CDialog::DestroyWindow();
}

BOOL CDlgDigitrackSettings::PreTranslateMessage(MSG* pMsg)
{
	if (m_hAccel && TranslateAccelerator(GetSafeHwnd(), m_hAccel, pMsg))
		return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

HCURSOR CDlgDigitrackSettings::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;

	//return CDialog::OnQueryDragIcon();
}
//
//LONG CDlgDigitrackSettings::nGetSystemTransformData(UINT wParam, LONG lParam)
//{
//	//char
//	//	pszTemp[256];		
//	//CString
//	//	szCBHandle,
//	//	szPortNo;
//	//int
//	//	nRow = -1;
//
//	//if (!m_bIsTracking)
//	//	return 0;
//
//	//UpdateData(true);
//
//	///* 
//	// * if tracking mode is 0, we are asking for TX data, else we are
//	// * asking for BX data.
//	// */
//	//if ( m_nTrackingMode == 0 )
//	//{
//	//	if ( !m_pCommandHandlxj->getTXTransforms( m_bTrackOOV ) )
//	//		return 0;
//	//} /* if */
//	//else if ( m_nTrackingMode == 1 )
//	//{
//	//	if ( !m_pCommandHandlxj->getBXTransforms( m_bTrackOOV ) )
//	//		return 0;
//	//} /* else if */
//
//	///* check for system flags */
//	//m_bInterference = m_pCommandHandlxj->m_dtSystemInformation.bTooMuchInterference;
//	//m_bPortOccupied = m_pCommandHandlxj->m_dtSystemInformation.bPortOccupied;
//	//m_bPortUnoccupied = m_pCommandHandlxj->m_dtSystemInformation.bPortUnoccupied;
//
//	//UpdateData(false);
//
//	///* 
//	// * if a new port has become occupied we do the following:
//	// * 1) Stop tracking
//	// * 2) Activate Ports
//	// * 3) Start Tracking
//	// */
//	//if ( m_pCommandHandlxj->m_dtSystemInformation.bPortOccupied )
//	//{
//	//	if ( m_pCommandHandlxj->stopTracking() &&
//	//		 nActivatePorts() && 
//	//		 m_pCommandHandlxj->startTracking() )
//	//	{
//	//		return 1;
//	//	}/* if */
//
//	//	/*
//	//	 * We don't want the tracking thread to track if 
//	//	 * activating the ports failed!
//	//	 */
//	//	m_bStopTracking = true;
//	//	m_bIsTracking = FALSE;
//	//	return 0;
//	//} /* if */
//
//	//for ( int i = 0; i < NO_HANDLES; i ++ )
//	//{
//	//	if ( m_pCommandHandlxj->m_dtHandleInformation[i].HandleInfo.bInitialized > 0 &&
//	//		 m_pCommandHandlxj->m_dtHandleInformation[i].szToolType[1] != '8' )
//	//	{
//	//		/* only update the frame if the handle isn't disabled*/
//	//		if ( m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.ulFlags == TRANSFORM_VALID ||
//	//			 m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.ulFlags == TRANSFORM_MISSING )
//	//		{
//	//			m_szFrameNumber.Format( "%d"), 
//	//				m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.ulFrameNumber );
//	//			UpdateData(false);
//	//			m_ctlFrameNo.RedrawWindow();
//	//		}/* if */
//
//	//		sprintf( pszTemp, "%02X"), i ); 
//
//	//		for ( int j = nRow+1; j < m_ctlTrackingList.GetItemCount(); j++ )
//	//		{
//	//			szPortNo = m_ctlTrackingList.GetItemText( j, 1 );
//	//			if ( m_pCommandHandlxj->m_dtHandleInformation[i].szPhysicalPort == szPortNo )
//	//			{
//	//					nRow = j;
//	//					break;
//	//			} /* if */
//	//			//nRow = -1;
//	//		} /* for */
//
//	//		/* fill the table */
//	//		m_ctlTrackingList.SetItemText( nRow, 0, pszTemp );
//	//		if ( m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.ulFlags == TRANSFORM_VALID )
//	//		{
//	//			sprintf( pszTemp, "%.2f"), 
//	//				m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.translation.x );
//	//			m_ctlTrackingList.SetItemText( nRow, 2, pszTemp );
//	//			sprintf( pszTemp, "%.2f"), 
//	//				m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.translation.y );
//	//			m_ctlTrackingList.SetItemText( nRow, 3, pszTemp );
//	//			sprintf( pszTemp, "%.2f"), 
//	//				m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.translation.z );
//	//			m_ctlTrackingList.SetItemText( nRow, 4, pszTemp );
//	//			sprintf( pszTemp, "%.4f"), 
//	//				m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.rotation.q0 );
//	//			m_ctlTrackingList.SetItemText( nRow, 5, pszTemp );
//	//			sprintf( pszTemp, "%.4f"), 
//	//				m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.rotation.qx );
//	//			m_ctlTrackingList.SetItemText( nRow, 6, pszTemp );
//	//			sprintf( pszTemp, "%.4f"), 
//	//				m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.rotation.qy );
//	//			m_ctlTrackingList.SetItemText( nRow, 7, pszTemp );
//	//			sprintf( pszTemp, "%.4f"), 
//	//				m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.rotation.qz );
//	//			m_ctlTrackingList.SetItemText( nRow, 8, pszTemp );
//	//			sprintf( pszTemp, "%.4f"), 
//	//				m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.fError );
//	//			m_ctlTrackingList.SetItemText( nRow, 9, pszTemp );
//
//	//			if ( m_pCommandHandlxj->m_dtHandleInformation[i].HandleInfo.bPartiallyOutOfVolume )
//	//				m_ctlTrackingList.SetItemText( nRow, 10, "POOV" );
//	//			else if ( m_pCommandHandlxj->m_dtHandleInformation[i].HandleInfo.bOutOfVolume )
//	//				m_ctlTrackingList.SetItemText( nRow, 10, "OOV" );
//	//			else
//	//				m_ctlTrackingList.SetItemText( nRow, 10, "OK" );
//	//		}/* if */
//	//		else 
//	//		{
//	//			if ( m_pCommandHandlxj->m_dtHandleInformation[i].Xfrms.ulFlags == TRANSFORM_MISSING )
//	//				m_ctlTrackingList.SetItemText( nRow, 2, "MISSING" );
//	//			else
//	//			{
//	//				m_ctlTrackingList.SetItemText( nRow, 2, "DISABLED" );
//
//	//				/* EC-03-0071 */
//	//				if (m_ctlPortHandleCB.GetCurSel() >= 0)
//	//				{
//	//					m_ctlPortHandleCB.GetLBText( m_ctlPortHandleCB.GetCurSel(), szCBHandle );
//	//					if ( !(strncmp( szCBHandle.GetBuffer(0), pszTemp, 2 )) &&
//	//						 m_pCommandHandlxj->m_dtHandleInformation[i].HandleInfo.bEnabled )
//	//					{
//	//						/* if port has become DISABLED show it in the check box */
//	//						m_szManufID = _T("");
//	//						m_szPhysicalPort = _T("");
//	//						m_bPortEnabled = FALSE;
//	//						m_bPortInitialized = FALSE;
//	//						m_szSerialNo = _T("");
//	//						m_szToolRev = _T("");
//	//						m_szToolType = _T("");
//	//						UpdateData(false);
//	//					} /* if */
//	//				}
//	//			} /* else */
//	//			m_ctlTrackingList.SetItemText( nRow, 3, "---" );
//	//			m_ctlTrackingList.SetItemText( nRow, 4, "---" );
//	//			m_ctlTrackingList.SetItemText( nRow, 5, "---" );
//	//			m_ctlTrackingList.SetItemText( nRow, 6, "---" );
//	//			m_ctlTrackingList.SetItemText( nRow, 7, "---" );
//	//			m_ctlTrackingList.SetItemText( nRow, 8, "---" );
//	//			m_ctlTrackingList.SetItemText( nRow, 9, "---" );
//	//			if ( m_pCommandHandlxj->m_dtHandleInformation[i].HandleInfo.bPartiallyOutOfVolume )
//	//				m_ctlTrackingList.SetItemText( nRow, 10, "POOV" );
//	//			else if ( m_pCommandHandlxj->m_dtHandleInformation[i].HandleInfo.bOutOfVolume )
//	//				m_ctlTrackingList.SetItemText( nRow, 10, "OOV" );
//	//			else
//	//				m_ctlTrackingList.SetItemText( nRow, 10, "---" );
//	//		}/* else */					
//	//	}/* if */
//	//}/* for */
//
//	//m_ctlTrackingList.RedrawItems(0, m_ctlTrackingList.GetItemCount()-1);
//	//m_ctlTrackingList.UpdateWindow();
//
//	return 1;
//}
//
int CDlgDigitrackSettings::setDigTrkCommandHandlxj(CDigTrkCommandHandlxj* pDigTrkCommandHandlxj)
{
	this->m_pCommandHandlxj = pDigTrkCommandHandlxj;
	
	return true;
}

CString CDlgDigitrackSettings::getSPortName(bool bGet)
{
	//bool bFind = false;
	//if(bGet){
	//	this->m_cbPortName.GetWindowText(this->m_portNameCurnt);
	//	for(int i=0; i<NUM_PORTNAME; i++){
	//		if(0 == this->m_portNameCurnt.CompareNoCase(m_portNameA[i])){
	//			this->m_cbPortName.SetCurSel(i);
	//			bFind = true;
	//		}
	//	}
	//	//have not found;
	//	if(!bFind){
	//		CString s;
	//		s.Format(_T("Get Port name error:%s,switch to default"), this->m_portNameCurnt);
	//		::AfxMessageBox(s);
	//		this->m_portNameCurnt = m_portNameA[1];
	//		this->m_cbPortName.SetCurSel(1);
	//	}
	//}else{
	//	this->m_cbPortName.ResetContent();
	//	for(int i=0; i<NUM_PORTNAME; i++){
	//		this->m_portNameA[i].Format(_T("COM%d"), 1+i);
	//		this->m_cbPortName.AddString(this->m_portNameA[i]);
	//		if(0 == this->m_portNameCurnt.CompareNoCase(m_portNameA[i])){
	//			this->m_cbPortName.SetCurSel(i);
	//			bFind = true;
	//		}
	//	}

	//	//have not found;
	//	if(!bFind){
	//		CString s;
	//		s.Format(_T("Set Port name error:%s,switch to default"), this->m_portNameCurnt);
	//		::AfxMessageBox(s);
	//		this->m_portNameCurnt = m_portNameA[1];
	//		this->m_cbPortName.SetCurSel(1);
	//	}
	//}

	return this->m_portNameCurnt;
}

CString CDlgDigitrackSettings::getDigTrksystemName(bool bGet)
{
	//if(bGet){
	//	this->m_cbTrackSystem.GetWindowText(this->m_trckSystCurrent);
	//	//update;
	//	if(0 == this->m_trckSystCurrent.CompareNoCase(m_trackSystA[0])){
	//		this->m_uDigiTrackSystem = POLARIS_SYSTEM;
	//	}else if(0 == m_trckSystCurrent.CompareNoCase(m_trackSystA[1])){
	//		this->m_uDigiTrackSystem = AURORA_SYSTEM;
	//	}else if(0 == m_trckSystCurrent.CompareNoCase(m_trackSystA[2])){
	//		this->m_uDigiTrackSystem = ACCEDO_SYSTEM;
	//	}else if(0 == m_trckSystCurrent.CompareNoCase(m_trackSystA[3])){
	//		this->m_uDigiTrackSystem = POLHEM_FASTRAK1999;
	//	}else{//there is a problem;
	//		CString s;
	//		s.Format(_T("Track system name error:%s,switch to default"), this->m_trckSystCurrent);
	//		::AfxMessageBox(s);
	//		this->m_trckSystCurrent = "POLHEMUS";
	//		this->m_uDigiTrackSystem = POLHEM_FASTRAK1999;
	//	}
	//}else{
	//	//initialize port;
	//	this->m_trackSystA[0] = "ACCEDO";
	//	this->m_trackSystA[1] = "AURORA";
	//	this->m_trackSystA[2] = "POLARIS";
	//	this->m_trackSystA[3] = "POLHEMUS";
	//	this->m_cbTrackSystem.ResetContent();
	//	for(int i=0; i<NUM_TRCKSYST; i++){
	//		this->m_cbTrackSystem.AddString(this->m_trackSystA[i]);
	//	}
	//	switch(this->m_uDigiTrackSystem){
	//		case POLARIS_SYSTEM:
	//			this->m_trckSystCurrent = m_trackSystA[0];
	//			this->m_cbTrackSystem.SetCurSel(0);
	//			break;
	//		case AURORA_SYSTEM:
	//			this->m_trckSystCurrent = m_trackSystA[1];
	//			this->m_cbTrackSystem.SetCurSel(1);
	//			break;
	//		case ACCEDO_SYSTEM:
	//			this->m_trckSystCurrent = m_trackSystA[2];
	//			this->m_cbTrackSystem.SetCurSel(2);
	//			break;
	//		case POLHEM_FASTRAK1999:
	//			this->m_trckSystCurrent = m_trackSystA[3];
	//			this->m_cbTrackSystem.SetCurSel(3);
	//			break;
	//		default:
	//			//there is a problem;
	//			CString s;
	//			s.Format(_T("Track system name error:%s,switch to default"), this->m_trckSystCurrent);
	//			::AfxMessageBox(s);
	//			this->m_uDigiTrackSystem = POLHEM_FASTRAK1999;
	//			this->m_trckSystCurrent = "POLHEMUS";
	//			this->m_cbTrackSystem.SetCurSel(3);
	//	}
	//}

	return this->m_trckSystCurrent;
}

void CDlgDigitrackSettings::OnCbnSelchangeComboPortname()
{
	int i = this->m_cbPortName.GetCurSel();
	this->m_portNameCurnt = this->m_portNameA[i];
	//this->UpdateData(true);
	//TRACE(_T("%d %s \n"), i, this->m_portNameCurnt);
}

void CDlgDigitrackSettings::OnCbnSelchangeComboDigitrackType()
{
	int i = this->m_cbTrackSystem.GetCurSel();
	this->m_trckSystCurrent = this->m_trackSystA[i];
	TRACE(_T("%d %s \n"), i, this->m_trckSystCurrent);
}

void CDlgDigitrackSettings::OnBnClickedBtnOk()
{
	this->_dlg2data();
	if(this->m_pCommandHandlxj){
		if(this->m_pCommandHandlxj->m_pSerialPortxjx){
			this->m_pCommandHandlxj->m_pSerialPortxjx->saveDigiTrackSetting();
		}
	}

	CDialog::OnOK();
	// TODO: Add your control notification handler code here
}
