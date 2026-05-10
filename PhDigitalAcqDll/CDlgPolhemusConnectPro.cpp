// CDlgPolhemusConnectPro.cpp : implementation file
//

#include "pch.h"
#include "CDlgPolhemusConnectPro.h"
#include "afxdialogex.h"



#define BUFFER_SIZE 0x097200   // 30 seconds of 1 sensor xyz+aer at 120 hz = 27*120
BYTE	g_pMotionBufPro[BUFFER_SIZE];
#define POS_INCHES 0
#define POS_CM 1

#define MAXSENSORS_STRING	_T("MaxSensors: ")
#define TRACKERTYPE_STRING	_T("TrackerType: ")
#define STATIONCOUNT_STRING _T("StationCount: ")

LPCTSTR g_szTTypePro[PI_TRK_MAX + 1] = {
	_T("PI_TRK_LIBERTY")
	, _T("PI_TRK_PATRIOT")
	, _T("PI_TRK_LATUS")
	, _T("PI_TRK_MINUTEMAN")
	, _T("PI_TRK_PALATUS")
	, _T("PI_TRK_SCOUT")
	, _T("PI_TRK_G4")
	, _T("PI_TRK_FASTRAK")
	, _T("PI_TRK_FT3")

	, _T("PI_TRK_UNKNOWN")

};


IMPLEMENT_DYNAMIC(CDlgPolhemusConnectPro, CDialogEx)

CDlgPolhemusConnectPro::CDlgPolhemusConnectPro(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_PHFASTRAK_CONNECT_PRO, pParent)
	, m_bConnected(FALSE)
	, m_nTextSize(0)
	, m_nTextLimit(0x5000)
	, m_nPosUnits(-1)
	, m_csWhoAmI(_T(""))
	, m_csCfgLabel(_T(""))
	, m_nFRate(0)
	, m_bCont(FALSE)
	, m_nLastHostFrameCount(0)
	, m_csMaxSensorsDisplay(MAXSENSORS_STRING)
	, m_csTrackerTypeDisplay(TRACKERTYPE_STRING)
	, m_csStationCountDisplay(STATIONCOUNT_STRING)
	, m_bPipeExport(FALSE)
	, m_bSockExport(FALSE)
	, m_nStylusMode(-1)
	, m_fIncrement(0)
	, m_bHemTrack(FALSE)
	, m_nSta(0)
	, m_bAllStations(false)
	, m_csBITErrDisplay(_T(""))
	, m_bDatPos(FALSE)
	, m_bDatEuler(FALSE)
	, m_bDatDirCos(FALSE)
	, m_bDatQuat(FALSE)
	, m_bDatStylus(FALSE)
	, m_csTxtCmd(_T(""))
	, m_bTxtCmdCR(FALSE)
	, m_nSyncMode(0)
	, m_nFilterPreset(-1)
	, m_bUsePDISockList(TRUE)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON_POLHEMUS_ACQ);

	//m_ft.Trace(TRUE, 7);//FALSE);
	m_ft.SetPnoBuffer(g_pMotionBufPro, BUFFER_SIZE);

	m_AttFilter = CPDIfilter(0.0f, 0.0f, 0.0f, 0.0f);
	m_PosFilter = m_AttFilter;

	memset(&m_Sta[0], 0, sizeof(m_Sta));
	memset(&m_DetectedSta[0], 0, sizeof(m_DetectedSta));
	memset(&m_vecHemisphere[0], 0, sizeof(m_vecHemisphere));
	memset(&m_oriSrcRot[0], 0, sizeof(m_oriSrcRot));
	memset(&m_oriBore[0], 0, sizeof(m_oriBore));
	memset(&m_vecAlignO[0], 0, sizeof(m_vecAlignO));
	memset(&m_vecAlignX[0], 0, sizeof(m_vecAlignX));
	memset(&m_vecAlignY[0], 0, sizeof(m_vecAlignY));
	memset(&m_posTipOff[0], 0, sizeof(m_posTipOff));

}

CDlgPolhemusConnectPro::~CDlgPolhemusConnectPro()
{
}

void CDlgPolhemusConnectPro::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT39, m_edtOutput);
	DDX_Control(pDX, IDC_BUTTON2, m_btnClearDisplay);
	DDX_Check(pDX, IDC_CHECK1, m_bConnected);
	DDX_Text(pDX, IDC_EDIT2, m_AttFilter.m_fSensitivity);
	DDX_Text(pDX, IDC_EDIT3, m_AttFilter.m_fLowValue);
	DDX_Text(pDX, IDC_EDIT4, m_AttFilter.m_fHighValue);
	DDX_Text(pDX, IDC_EDIT5, m_AttFilter.m_fMaxTransRate);
	DDX_Text(pDX, IDC_EDIT12, m_PosFilter.m_fSensitivity);
	DDX_Text(pDX, IDC_EDIT13, m_PosFilter.m_fLowValue);
	DDX_Text(pDX, IDC_EDIT14, m_PosFilter.m_fHighValue);
	DDX_Text(pDX, IDC_EDIT15, m_PosFilter.m_fMaxTransRate);
	DDX_Radio(pDX, IDC_RADIO6, m_nPosUnits);
	DDX_Check(pDX, IDC_CHECK2, m_Sta[0]);
	DDX_Check(pDX, IDC_CHECK4, m_Sta[1]);
	DDX_Check(pDX, IDC_CHECK5, m_Sta[2]);
	DDX_Check(pDX, IDC_CHECK6, m_Sta[3]);
	DDX_Check(pDX, IDC_CHECK9, m_DetectedSta[0]);
	DDX_Check(pDX, IDC_CHECK10, m_DetectedSta[1]);
	DDX_Check(pDX, IDC_CHECK11, m_DetectedSta[2]);
	DDX_Check(pDX, IDC_CHECK12, m_DetectedSta[3]);
	DDX_Text(pDX, IDC_EDIT6, m_csCfgLabel);
	DDX_Text(pDX, IDC_EDIT7, m_csWhoAmI);
	DDX_Text(pDX, IDC_EDIT8, m_nFRate);
	DDX_Control(pDX, IDC_CHECK3, m_btnCont);
	DDX_Check(pDX, IDC_CHECK3, m_bCont);
	DDX_Text(pDX, IDC_EDIT9, m_nLastHostFrameCount);
	DDX_Text(pDX, IDC_MAXSENSORS, m_csMaxSensorsDisplay);
	DDX_Text(pDX, IDC_TRACKERTYPE, m_csTrackerTypeDisplay);
	DDX_Text(pDX, IDC_STATIONCOUNT, m_csStationCountDisplay);
	DDX_Check(pDX, IDC_CHECK7, m_bPipeExport);
	DDX_Check(pDX, IDC_CHECK19, m_bSockExport);
	DDX_Control(pDX, IDC_CHECK7, m_btnPipe);
	DDX_Control(pDX, IDC_CHECK19, m_btnSock);
	DDX_Radio(pDX, IDC_RADIO8, m_nStylusMode);
	DDX_Text(pDX, IDC_EDIT10, m_fIncrement);
	DDX_Text(pDX, IDC_EDIT18, m_vecHemisphere[0]);
	DDX_Text(pDX, IDC_EDIT19, m_vecHemisphere[1]);
	DDX_Text(pDX, IDC_EDIT20, m_vecHemisphere[2]);
	DDX_Text(pDX, IDC_EDIT11, m_oriSrcRot[0]);
	DDX_Text(pDX, IDC_EDIT16, m_oriSrcRot[1]);
	DDX_Text(pDX, IDC_EDIT17, m_oriSrcRot[2]);
	DDX_Text(pDX, IDC_EDIT21, m_oriBore[0]);
	DDX_Text(pDX, IDC_EDIT22, m_oriBore[1]);
	DDX_Text(pDX, IDC_EDIT23, m_oriBore[2]);
	DDX_Text(pDX, IDC_EDIT24, m_vecAlignO[0]);
	DDX_Text(pDX, IDC_EDIT25, m_vecAlignO[1]);
	DDX_Text(pDX, IDC_EDIT26, m_vecAlignO[2]);
	DDX_Text(pDX, IDC_EDIT27, m_vecAlignX[0]);
	DDX_Text(pDX, IDC_EDIT28, m_vecAlignX[1]);
	DDX_Text(pDX, IDC_EDIT29, m_vecAlignX[2]);
	DDX_Text(pDX, IDC_EDIT36, m_vecAlignY[0]);
	DDX_Text(pDX, IDC_EDIT37, m_vecAlignY[1]);
	DDX_Text(pDX, IDC_EDIT38, m_vecAlignY[2]);
	DDX_Check(pDX, IDC_CHECK8, m_bHemTrack);
	DDX_Radio(pDX, IDC_RADIO_STATION_CONFIG1, m_nSta);
	DDX_Text(pDX, IDC_EDIT30, m_csBITErrDisplay);
	DDX_Text(pDX, IDC_EDIT31, m_posTipOff[0]);
	DDX_Text(pDX, IDC_EDIT32, m_posTipOff[1]);
	DDX_Text(pDX, IDC_EDIT33, m_posTipOff[2]);
	DDX_Check(pDX, IDC_CHECK13, m_bDatPos);
	DDX_Check(pDX, IDC_CHECK14, m_bDatEuler);
	DDX_Check(pDX, IDC_CHECK15, m_bDatDirCos);
	DDX_Check(pDX, IDC_CHECK16, m_bDatQuat);
	DDX_Check(pDX, IDC_CHECK17, m_bDatStylus);
	DDX_Text(pDX, IDC_EDIT34, m_csTxtCmd);
	DDX_Check(pDX, IDC_CHECK18, m_bTxtCmdCR);
	DDX_Radio(pDX, IDC_RADIO15, m_nSyncMode);
	DDX_Radio(pDX, IDC_RADIO10, m_nFilterPreset);
	DDX_Control(pDX, IDC_BTN_FILTPRE_SET, m_btnSetPresetFilters);
	DDX_Check(pDX, IDC_CHECK20, m_bUsePDISockList);

}


BEGIN_MESSAGE_MAP(CDlgPolhemusConnectPro, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_CLOSE()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_CHECK1, &CDlgPolhemusConnectPro::OnBnClickedDiscoverCnx)
	ON_BN_CLICKED(IDC_BUTTON2, &CDlgPolhemusConnectPro::OnBnClickedClearDisplay)
	ON_BN_CLICKED(IDC_BUTTON1, &CDlgPolhemusConnectPro::OnBnClickedGetAttFilter)
	ON_BN_CLICKED(IDC_BUTTON3, &CDlgPolhemusConnectPro::OnBnClickedGetPosFilter)
	ON_BN_CLICKED(IDC_BUTTON4, &CDlgPolhemusConnectPro::OnBnClickedSetAttFilter)
	ON_BN_CLICKED(IDC_BUTTON5, &CDlgPolhemusConnectPro::OnBnClickedSetPosFilter)
	ON_BN_CLICKED(IDC_BUTTON6, &CDlgPolhemusConnectPro::OnBnClickedSingle)
	ON_BN_CLICKED(IDC_RADIO6, &CDlgPolhemusConnectPro::OnBnClickedUnits)
	ON_BN_CLICKED(IDC_RADIO7, &CDlgPolhemusConnectPro::OnBnClickedUnits)
	ON_BN_CLICKED(IDC_BUTTON7, &CDlgPolhemusConnectPro::OnBnClickedGetMetric)
	ON_BN_CLICKED(IDC_BUTTON8, &CDlgPolhemusConnectPro::OnBnClickedGetStationMap)
	ON_BN_CLICKED(IDC_CHECK2, &CDlgPolhemusConnectPro::OnBnClickedEnableStation1)
	ON_BN_CLICKED(IDC_CHECK4, &CDlgPolhemusConnectPro::OnBnClickedEnableStation2)
	ON_BN_CLICKED(IDC_CHECK5, &CDlgPolhemusConnectPro::OnBnClickedEnableStation3)
	ON_BN_CLICKED(IDC_CHECK6, &CDlgPolhemusConnectPro::OnBnClickedEnableStation4)
	ON_BN_CLICKED(IDC_BUTTON9, &CDlgPolhemusConnectPro::OnBnClickedSetStationMap)
	ON_BN_CLICKED(IDC_BUTTON10, &CDlgPolhemusConnectPro::OnBnClickedWhoAmI)
	ON_BN_CLICKED(IDC_BUTTON11, &CDlgPolhemusConnectPro::OnBnClickedGetBITErr)
	ON_BN_CLICKED(IDC_BUTTON12, &CDlgPolhemusConnectPro::OnBnClickedClearBITErr)
	ON_BN_CLICKED(IDC_BUTTON14, &CDlgPolhemusConnectPro::OnBnClickedDisableAttFilter)
	ON_BN_CLICKED(IDC_BUTTON15, &CDlgPolhemusConnectPro::OnBnClickedDisablePosFilter)
	ON_BN_CLICKED(IDC_BUTTON16, &CDlgPolhemusConnectPro::OnBnClickedSetCfgLabel)
	ON_BN_CLICKED(IDC_BUTTON19, &CDlgPolhemusConnectPro::OnBnClickedGetCfgLabel)
	ON_BN_CLICKED(IDC_BUTTON13, &CDlgPolhemusConnectPro::OnBnClickedResetCfg)
	ON_BN_CLICKED(IDC_BUTTON17, &CDlgPolhemusConnectPro::OnBnClickedSaveStartupCfg)
	ON_BN_CLICKED(IDC_BUTTON18, &CDlgPolhemusConnectPro::OnBnClickedResetTracker)
	ON_BN_CLICKED(IDC_BUTTON20, &CDlgPolhemusConnectPro::OnBnClickedGetFrameRate)
	ON_BN_CLICKED(IDC_CHECK3, &CDlgPolhemusConnectPro::OnBnClickedStartContPno)
	ON_MESSAGE(WM_PI_DATA_STARTED, OnDataStarted)
	ON_MESSAGE(WM_PI_DATA_STOPPED, OnDataStopped)
	ON_MESSAGE(WM_PI_RAWDATA_ERROR, OnDataError)
	ON_BN_CLICKED(IDC_CHECK7, &CDlgPolhemusConnectPro::OnBnClickedStartPipeExport)
	ON_BN_CLICKED(IDC_CHECK19, &CDlgPolhemusConnectPro::OnBnClickedStartSockExport)
	ON_BN_CLICKED(IDC_BUTTON21, &CDlgPolhemusConnectPro::OnBnClickedSetSStylusMode)
	ON_BN_CLICKED(IDC_BUTTON40, &CDlgPolhemusConnectPro::OnBnClickedGetSStylusMode)
	ON_BN_CLICKED(IDC_RADIO_STATION_CONFIG1, &CDlgPolhemusConnectPro::OnBnClickedCfgStations)
	ON_BN_CLICKED(IDC_RADIO_STATION_CONFIG2, &CDlgPolhemusConnectPro::OnBnClickedCfgStations)
	ON_BN_CLICKED(IDC_RADIO3, &CDlgPolhemusConnectPro::OnBnClickedCfgStations)
	ON_BN_CLICKED(IDC_RADIO4, &CDlgPolhemusConnectPro::OnBnClickedCfgStations)
	ON_BN_CLICKED(IDC_RADIO5, &CDlgPolhemusConnectPro::OnBnClickedCfgStations)
	ON_BN_CLICKED(IDC_BUTTON23, &CDlgPolhemusConnectPro::OnBnClickedGetSIncrement)
	ON_BN_CLICKED(IDC_BUTTON24, &CDlgPolhemusConnectPro::OnBnClickedSetSIncrement)
	ON_BN_CLICKED(IDC_BUTTON29, &CDlgPolhemusConnectPro::OnBnClickedGetSBoresight)
	ON_BN_CLICKED(IDC_BUTTON30, &CDlgPolhemusConnectPro::OnBnClickedSetSBoresight)
	ON_BN_CLICKED(IDC_BUTTON22, &CDlgPolhemusConnectPro::OnBnClickedClearSBoresight)
	ON_BN_CLICKED(IDC_BUTTON31, &CDlgPolhemusConnectPro::OnBnClickedSetSBAngles)
	ON_BN_CLICKED(IDC_BUTTON32, &CDlgPolhemusConnectPro::OnBnClickedBoresightSta)
	ON_BN_CLICKED(IDC_BUTTON27, &CDlgPolhemusConnectPro::OnBnClickedGetSHemisphere)
	ON_BN_CLICKED(IDC_BUTTON28, &CDlgPolhemusConnectPro::OnBnClickedSetSHemisphere)
	ON_BN_CLICKED(IDC_BUTTON25, &CDlgPolhemusConnectPro::OnBnClickedGetSSourceFrame)
	ON_BN_CLICKED(IDC_BUTTON26, &CDlgPolhemusConnectPro::OnBnClickedSetSSourceFrame)
	ON_BN_CLICKED(IDC_BUTTON33, &CDlgPolhemusConnectPro::OnBnClickedGetSAlignment)
	ON_BN_CLICKED(IDC_BUTTON34, &CDlgPolhemusConnectPro::OnBnClickedSetSAlignment)
	ON_BN_CLICKED(IDC_BUTTON35, &CDlgPolhemusConnectPro::OnBnClickedResetSAlignment)
	ON_BN_CLICKED(IDC_BUTTON36, &CDlgPolhemusConnectPro::OnBnClickedGetSTipOffset)
	ON_BN_CLICKED(IDC_BUTTON37, &CDlgPolhemusConnectPro::OnBnClickedSetSTipOffset)
	ON_BN_CLICKED(IDC_BUTTON38, &CDlgPolhemusConnectPro::OnBnClickedGetSDataList)
	ON_BN_CLICKED(IDC_BUTTON39, &CDlgPolhemusConnectPro::OnBnClickedSetSDataList)
	ON_BN_CLICKED(IDC_BUTTON41, &CDlgPolhemusConnectPro::OnBnClickedTxtCmd)
	ON_BN_CLICKED(IDC_RADIO14, &CDlgPolhemusConnectPro::OnBnClickedPreset)
	ON_BN_CLICKED(IDC_RADIO13, &CDlgPolhemusConnectPro::OnBnClickedPreset)
	ON_BN_CLICKED(IDC_RADIO12, &CDlgPolhemusConnectPro::OnBnClickedPreset)
	ON_BN_CLICKED(IDC_RADIO11, &CDlgPolhemusConnectPro::OnBnClickedPreset)
	ON_BN_CLICKED(IDC_RADIO10, &CDlgPolhemusConnectPro::OnBnClickedPreset)
	ON_BN_CLICKED(IDC_RADIO15, &CDlgPolhemusConnectPro::OnBnClickedSetSyncMode)
	ON_BN_CLICKED(IDC_RADIO16, &CDlgPolhemusConnectPro::OnBnClickedSetSyncMode)
	ON_BN_CLICKED(IDC_RADIO17, &CDlgPolhemusConnectPro::OnBnClickedSetSyncMode)
	ON_BN_CLICKED(IDC_BTN_GETSYNCMODE, &CDlgPolhemusConnectPro::OnBnClickedBtnGetsyncmode)
	ON_BN_CLICKED(IDC_BTN_FILTPRE_SET, &CDlgPolhemusConnectPro::OnBnClickedBtnFiltpreSet)

	ON_BN_CLICKED(IDC_BUTTON_EXIT, &CDlgPolhemusConnectPro::OnBnClickedButtonExit)
	ON_BN_CLICKED(IDC_POLHEMUS_PRO_PEEKCONNECT, &CDlgPolhemusConnectPro::OnBnClickedPolhemusProPeekconnect)
END_MESSAGE_MAP()


void CDlgPolhemusConnectPro::PostNcDestroy()
{

	delete this;
}

BOOL CDlgPolhemusConnectPro::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	m_font.CreateStockObject(ANSI_FIXED_FONT); //default
	m_edtOutput.SetFont(&m_font);

	PositionDlgItems();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CDlgPolhemusConnectPro::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	} else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CDlgPolhemusConnectPro::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CDlgPolhemusConnectPro::OnClose()
{
	DestroyWindow();
}

void CDlgPolhemusConnectPro::OnBnClickedDiscoverCnx()
{
	ePiCommType eType;
	CString msg;

	if (!m_bConnected)
	{
		UpdateData(TRUE);
		eType = m_ft.DiscoverCnx();

		m_bConnected = m_ft.CnxReady();

		switch (eType)
		{
		case PI_CNX_USB:
			msg.Format(_T("DiscoverCnx: USB Connection: %s\r\n"), m_ft.GetLastResultStr());
			break;
		case PI_CNX_SERIAL:
			msg.Format(_T("DiscoverCnx: Serial Connection: %s\r\n"), m_ft.GetLastResultStr());
			break;
		default:
			msg.Format(_T("DiscoverCnx result: %s\r\n"), m_ft.GetLastResultStr());
			break;
		}
		AddMsg(msg);
	} else
	{
		Disconnect();
	}

	if (m_bConnected)
	{
		InitializeDisplay();
	}

	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::Disconnect()
{
	m_ft.Disconnect();
	AddResultMsg(_T("Disconnect"));
	m_bConnected = FALSE;
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::InitializeDisplay()
{
	m_csMaxSensorsDisplay.Format(_T("%s %d"), MAXSENSORS_STRING, m_ft.MaxSensors());
	ePiTrackerType eType = m_ft.TrackerType();
	m_csTrackerTypeDisplay.Format(_T("%s %s"), TRACKERTYPE_STRING, g_szTTypePro[eType]);

	CPDImdat pdiMDat;

	pdiMDat.Empty();
	pdiMDat.Append(PDI_MODATA_POS);
	pdiMDat.Append(PDI_MODATA_ORI);
	pdiMDat.Append(PDI_MODATA_CRLF);
	m_ft.SetSDataList(-1, pdiMDat);

	OnBnClickedWhoAmI();
	OnBnClickedGetCfgLabel();
	OnBnClickedGetBITErr();
	OnBnClickedGetStationMap();
	GetDetectedStationMap();
	OnBnClickedGetFrameRate();
	OnBnClickedGetMetric();
	OnBnClickedGetAttFilter();
	OnBnClickedGetPosFilter();


	SelectStations(0);
	OnBnClickedGetSIncrement();
	OnBnClickedGetSBoresight();
	OnBnClickedGetSHemisphere();
	OnBnClickedGetSSourceFrame();
	OnBnClickedGetSAlignment();
	OnBnClickedGetSTipOffset();
	OnBnClickedGetSDataList();

	m_csStationCountDisplay.Format(_T("%s %d"), STATIONCOUNT_STRING, m_ft.StationCount());

}

VOID CDlgPolhemusConnectPro::AddMsg(CString& csMsg)
{
	m_nTextSize += csMsg.GetLength();

	INT		nCount = m_edtOutput.GetLineCount();
	INT		nLastLineIndex = m_edtOutput.LineIndex(nCount - 1);

	if (m_nTextSize >= m_nTextLimit)
	{
		//TRACE("Text Limit exceeded, textsize=%x, linecount=%d, llindex=%d\n", m_nTextSize,nCount,nLastLineIndex);
		// chop it in half by removing the first 50%
		m_edtOutput.SetSel(0, m_edtOutput.LineIndex(nCount / 2), TRUE);
		m_edtOutput.ReplaceSel(_T("\0"));

		nCount = m_edtOutput.GetLineCount();
		nLastLineIndex = m_edtOutput.LineIndex(nCount - 1);
		m_nTextSize = nLastLineIndex;
		//TRACE("Chopped: textsize=%x, linecount=%d, llindex=%d\n", m_nTextSize,nCount,nLastLineIndex);
	}

	// position cursor to end. 
	m_edtOutput.SetSel(nLastLineIndex, nLastLineIndex, TRUE);

	m_edtOutput.ReplaceSel(csMsg);
	nCount = m_edtOutput.GetLineCount();
	nLastLineIndex = m_edtOutput.LineIndex(nCount - 1);

	// position cursor at end again, and scroll
	m_edtOutput.SetSel(nLastLineIndex, nLastLineIndex);

	m_edtOutput.SetModify(FALSE);
}

VOID
CDlgPolhemusConnectPro::AddResultMsg(LPCTSTR szCmd, INT nSta)
{
	CString msg;
	if (nSta == 0)
	{
		msg.Format(_T("%s result: %s\r\n"), szCmd, m_ft.GetLastResultStr());
	} else
	{
		msg.Format(_T("%s( %d ) result: %s\r\n"), szCmd, nSta, m_ft.GetLastResultStr());
	}
	AddMsg(msg);
}




void CDlgPolhemusConnectPro::OnBnClickedClearDisplay()
{
	m_edtOutput.SetWindowText(_T(""));
}

void CDlgPolhemusConnectPro::OnBnClickedGetAttFilter()
{
	m_ft.GetAttFilter(m_AttFilter);
	AddResultMsg(_T("GetAttFilter"));
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedGetPosFilter()
{
	m_ft.GetPosFilter(m_PosFilter);
	AddResultMsg(_T("GetPosFilter"));
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSetAttFilter()
{
	UpdateData();
	m_ft.SetAttFilter(m_AttFilter);
	AddResultMsg(_T("SetAttFilter"));
	m_nFilterPreset = -1;
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSetPosFilter()
{
	UpdateData();
	m_ft.SetPosFilter(m_PosFilter);
	AddResultMsg(_T("SetPosFilter"));
	m_nFilterPreset = -1;
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSingle()
{
	PBYTE pBuf;
	DWORD dwSize;

	m_ft.LogASCII(FALSE);	// all PDI P&O is collected in binary.. 
							// For PDIfastrak, all logging/tracing is ASCII by default
							// for debug, set log output to hex 

	if (!(m_ft.ReadSinglePnoBuf(pBuf, dwSize)))
	{
		AddResultMsg(_T("ReadSinglePnoBuf"));
	} else
	{
		ParseFrame(pBuf, dwSize);
	}

	m_ft.LogASCII(TRUE);
}

void CDlgPolhemusConnectPro::ParseFrame(PBYTE pBuf, DWORD dwSize)
{
	CString	msg;
	CString tmp;
	CString err;
	INT		nItemCount;
	DWORD	i = 0;
	FT_BINHDR* pHdr;
	pHdr = (FT_BINHDR*)&pBuf[i];

	while (i < dwSize && dwSize - (DWORD)m_pdiMDat.FrameSize() >= 0 && (pHdr->rectype == '0' || pHdr->rectype == 'P'))
	{
		BYTE ucSensor = pHdr->station - '0';

		// skip rest of header
		i += sizeof(FT_BINHDR);

		FLOAT x, y, z;
		FLOAT az, el, ro, q4 = 0;
		DWORD stylusflag = 0;
		CHAR  ch1, ch2;


		msg.Empty();
		if (pHdr->err == ' ')
		{
			err = CString(_T("     "));
		} else
		{
			err.Format(_T("Err %c"), pHdr->err);
		}
		tmp.Format(_T("Sensor %d|  %s   "), ucSensor, err);
		msg += tmp;

		//nItemCount = m_pdiMDat[ucSensor-1].NumItems();
		nItemCount = m_pdiMDat.NumItems();

		for (INT j = 0; j < nItemCount; j++)
		{
			//switch(m_pdiMDat[ucSensor-1].ItemAt(j))
			switch (m_pdiMDat.ItemAt(j))
			{
			case PDI_MODATA_POS:
				x = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				y = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				z = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);
				msg += tmp;
				break;
			case PDI_MODATA_ORI:
				az = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				el = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				ro = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);
				msg += tmp;
				break;
			case PDI_MODATA_QTRN:
				az = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				el = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				ro = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				q4 = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);
				msg += tmp;
				break;

			case PDI_MODATA_DIRCOS:
				for (int n = 0; n < 3; n++)
				{
					FLOAT f1, f2, f3;
					f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
					f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
					f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);

					tmp.Format(_T("|% 8.3f % 8.3f % 8.3f |"), f1, f2, f3);
					msg += tmp;
				}
				break;

			case PDI_MODATA_STYLUS:
			case PDI_MODATA_CRLF:

				ch1 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);
				ch2 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);

				tmp.Format(_T("%c%c"), ch1, ch2);
				msg += tmp;
				break;

			default:
				break;
			}
		}
		//msg += _T("\r\n");
		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );

		AddMsg(msg);
	}
}



void CDlgPolhemusConnectPro::OnBnClickedUnits()
{
	UpdateData();

	if (!(m_ft.SetMetric((m_nPosUnits == POS_CM))))
	{
		m_nPosUnits = -1;
		UpdateData(FALSE);
	}

	AddResultMsg(_T("SetMetric"));

}

void CDlgPolhemusConnectPro::OnBnClickedGetMetric()
{
	BOOL bMetric;

	if (m_ft.GetMetric(bMetric))
	{
		m_nPosUnits = (bMetric) ? POS_CM : POS_INCHES;
	}
	AddResultMsg(_T("GetMetric"));

	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedGetStationMap()
{
	DWORD dwMap;

	if (m_ft.GetStationMap(dwMap))
	{
		for (int i = 0; i < FT_MAX_SENSORS; i++)
		{
			m_Sta[i] = (dwMap >> i) & 0x01;
		}
	}
	AddResultMsg(_T("GetStationMap"));
	m_csStationCountDisplay.Format(_T("%s %d"), STATIONCOUNT_STRING, m_ft.StationCount());

	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::GetDetectedStationMap()
{
	DWORD dwMap;

	if (m_ft.GetDetectedStationMap(dwMap))
	{
		for (int i = 0; i < FT_MAX_SENSORS; i++)
		{
			m_DetectedSta[i] = (dwMap >> i) & 0x01;
		}
	}
	AddResultMsg(_T("GetDetectedStationMap"));
	UpdateData(FALSE);

}

void CDlgPolhemusConnectPro::OnBnClickedEnableStation1()
{
	EnableStation(0);
}

void CDlgPolhemusConnectPro::OnBnClickedEnableStation2()
{
	EnableStation(1);
}

void CDlgPolhemusConnectPro::OnBnClickedEnableStation3()
{
	EnableStation(2);
}

void CDlgPolhemusConnectPro::OnBnClickedEnableStation4()
{
	EnableStation(3);
}

void CDlgPolhemusConnectPro::EnableStation(int nSta)
{
	UpdateData(TRUE);

	m_ft.EnableStation(nSta + 1, m_Sta[nSta]);
	CString msg;
	msg.Format(_T("EnableStation %d"), nSta + 1);
	AddResultMsg(msg);
}

void CDlgPolhemusConnectPro::OnBnClickedSetStationMap()
{
	UpdateData(TRUE);

	DWORD dwMap = 0;
	for (int i = 0; i < FT_MAX_SENSORS; i++)
	{
		dwMap |= m_Sta[i] << i;
	}

	m_ft.SetStationMap(dwMap);
	AddResultMsg(_T("SetStationMap"));
}

void CDlgPolhemusConnectPro::OnBnClickedWhoAmI()
{
	//TCHAR szWhoAmI[50];
	//if (m_ft.WhoAmI( szWhoAmI, 50 ))
	LPCSTR szWhoAmI;
	if (m_ft.WhoAmI(szWhoAmI))
	{
		m_csWhoAmI = CString(szWhoAmI);
	}
	AddResultMsg(_T("WhoAmI"));
	UpdateData(FALSE);

}

void CDlgPolhemusConnectPro::OnBnClickedGetBITErr()
{

	TCHAR	szBE[200];
	CString	msg;

	m_ft.GetBITErr(m_cBE);
	AddResultMsg(_T("GetBITErr"));


	m_cBE.Parse(szBE, 200);
	m_csBITErrDisplay = CString(szBE);

	AddMsg(m_csBITErrDisplay);
	UpdateData(FALSE);

}

void CDlgPolhemusConnectPro::OnBnClickedClearBITErr()
{
	m_ft.ClearBITErr(m_cBE);
	AddResultMsg(_T("ClearBITErr"));
}

void CDlgPolhemusConnectPro::OnBnClickedDisableAttFilter()
{
	m_AttFilter.Disable();
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedDisablePosFilter()
{
	m_PosFilter.Disable();
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSetCfgLabel()
{
	UpdateData();
	m_ft.SetCfgLabel(m_csCfgLabel);
	AddResultMsg(_T("SetCfgLabel"));
	OnBnClickedGetCfgLabel();
}

void CDlgPolhemusConnectPro::OnBnClickedGetCfgLabel()
{
	TCHAR szLabel[50];
	if (m_ft.GetCfgLabel(szLabel, 50))
		//LPCSTR szLabel = 0;
		//if (m_ft.GetCfgLabel( szLabel ))
	{
		m_csCfgLabel = CString(szLabel);
	}
	AddResultMsg(_T("GetCfgLabel"));
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedResetCfg()
{
	BOOL b = m_ft.ResetCfg();
	AddResultMsg(_T("ResetCfg"));

	if (b)
	{
		InitializeDisplay();
	}
}

void CDlgPolhemusConnectPro::OnBnClickedSaveStartupCfg()
{
	m_ft.SaveStartupCfg();
	AddResultMsg(_T("SaveStartupCfg"));
}

void CDlgPolhemusConnectPro::OnBnClickedResetTracker()
{
	BOOL b = m_ft.ResetTracker();
	AddResultMsg(_T("ResetTracker"));
	if (b)
	{
		Disconnect();
	}

}

void CDlgPolhemusConnectPro::OnBnClickedGetFrameRate()
{
	m_ft.GetFrameRate(m_nFRate);
	AddResultMsg(_T("GetFrameRate"));
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedStartContPno()
{
	BOOL bRes = FALSE;
	if (!m_bCont)
	{
		bRes = m_ft.StartContPno(m_hWnd);
		AddResultMsg(_T("StartContPno"));
	} else
	{
		bRes = m_ft.StopContPno();
		AddResultMsg(_T("StopContPno"));
	}

	if (bRes)
	{
		m_btnCont.EnableWindow(FALSE);
	} else
	{
		UpdateData(FALSE);
	}

}

LRESULT CDlgPolhemusConnectPro::OnDataStarted(WPARAM wP, LPARAM lP)
{
	CString     msg;
	msg.Format(_T("WM_PI_DATA_STARTED \r\n"));
	AddMsg(msg);

	m_bCont = TRUE;
	m_nLastHostFrameCount = 0;
	m_btnCont.SetWindowText(_T("StopContPno()"));
	m_btnCont.EnableWindow(TRUE);
	UpdateData(FALSE);

	m_ft.LogASCII(FALSE);

	return 0;
}

LRESULT CDlgPolhemusConnectPro::OnDataStopped(WPARAM wP, LPARAM lP)
{
	CString     msg;
	msg.Format(_T("WM_PI_DATA_STOPPED \r\n"));
	AddMsg(msg);

	m_bCont = FALSE;
	m_btnCont.SetWindowText(_T("StartContPno()"));
	m_btnCont.EnableWindow(TRUE);
	UpdateData(FALSE);

	m_ft.LogASCII(TRUE);
	return 0;
}

LRESULT CDlgPolhemusConnectPro::OnDataError(WPARAM wP, LPARAM lP)
{
	CString     msg;
	msg.Format(_T("WM_PI_RAWDATA_ERROR: %s\r\n"), m_ft.ResultStr((ePiErrCode)wP, (ePiDevError)lP));
	AddMsg(msg);

	return 0;
}


void CDlgPolhemusConnectPro::PeekCont()
{
	if (!m_bCont)
	{
		return;
	}

	PBYTE pBuf;
	DWORD dwSize;
	DWORD dwHFC;

	if (!(m_ft.LastHostFrameCount(dwHFC)))
	{
		AddResultMsg(_T("LastHostFrameCount"));
	} else if (dwHFC == m_nLastHostFrameCount)
	{
		// no new frames since last peek
	} else if (!(m_ft.LastPnoPtr(pBuf, dwSize)))
	{
		AddResultMsg(_T("LastPnoPtr"));
	} else
	{
		m_nLastHostFrameCount = dwHFC;
		ParseFrame(pBuf, dwSize);
		//CString msg;
		//msg.Format(_T("m_nLastHostFrameCount %d\r\n"), m_nLastHostFrameCount );
		//AddMsg(msg);
		UpdateData(FALSE);
	}
}


void CDlgPolhemusConnectPro::OnBnClickedStartPipeExport()
{
	UpdateData();
	CString msg;

	if (m_bPipeExport)
	{
		if (m_ft.StartPipeExport(PDI_EXPORT_PIPE_NAME))
		{
			msg.Format(_T("StartPipeExport( %s ) SUCCESS\r\n"), PDI_EXPORT_PIPE_NAME);
			m_btnPipe.SetWindowText(_T("CancelPipeExport()"));
		} else
		{
			msg.Format(_T("StartPipeExport( %s ) FAIL\r\n"), PDI_EXPORT_PIPE_NAME);
			m_bPipeExport = FALSE;
		}
	} else
	{
		if (m_ft.CancelPipeExport())
		{
			msg = CString(_T("CancelPipeExport() SUCCESS\r\n"));
			m_btnPipe.SetWindowText(_T("StartPipeExport()"));
		} else
		{
			msg = CString(_T("CancelPipeExport() FAIL\r\n"));
			m_bPipeExport = TRUE;
		}
	}
	UpdateData(FALSE);
	AddMsg(msg);
}

void CDlgPolhemusConnectPro::OnBnClickedStartSockExport()
{
	UpdateData();
	CString msg;

	if (m_bSockExport)
	{
		if (m_ft.StartUDPExport())
		{
			msg.Format(_T("StartUDPExport( %s, %hd ) SUCCESS\r\n"), PDI_EXPORT_UDP_ADDR, PDI_EXPORT_UDP_PORT);
			m_btnSock.SetWindowText(_T("CancelUDPExport()"));
		} else
		{
			msg.Format(_T("StartUDPExport( %s, %hd ) FAIL\r\n"), PDI_EXPORT_UDP_ADDR, PDI_EXPORT_UDP_PORT);
			m_bSockExport = FALSE;
		}

		if (m_bUsePDISockList)
		{
			m_pdiMDat = CPDImdat();
			m_ft.SetSDataList(-1, m_pdiMDat);
			DisplayMDat(m_pdiMDat);
		}
	} else
	{
		if (m_ft.CancelUDPExport())
		{
			msg = CString(_T("CancelUDPExport() SUCCESS\r\n"));
			m_btnSock.SetWindowText(_T("StartUDPExport()"));
		} else
		{
			msg = CString(_T("CancelUDPExport() FAIL\r\n"));
			m_bSockExport = TRUE;
		}
	}
	UpdateData(FALSE);
	AddMsg(msg);
}


void CDlgPolhemusConnectPro::OnBnClickedSetSStylusMode()
{
	UpdateData(TRUE);
	INT nSta = ParseStaSelection(FALSE);

	ePiStylusMode eMode = (ePiStylusMode)m_nStylusMode;

	if (!(m_ft.SetSStylusMode(nSta, eMode)))
	{
		m_nStylusMode = -1;
		UpdateData(FALSE);
	}

	AddResultMsg(_T("SetSStylusMode"), nSta);
}

void CDlgPolhemusConnectPro::OnBnClickedGetSStylusMode()
{
	INT nSta = ParseStaSelection(TRUE);

	ePiStylusMode eMode;

	if (!(m_ft.GetSStylusMode(nSta, eMode)))
	{
		m_nStylusMode = -1;
	} else
	{
		m_nStylusMode = (INT)eMode;
	}
	UpdateData(FALSE);
	AddResultMsg(_T("GetSStylusMode"), nSta);
}

INT CDlgPolhemusConnectPro::ParseStaSelection(BOOL bGetOp)
{
	INT nSta = 1;

	UpdateData();
	if (m_bAllStations)
	{
		// If doing a GET operation, Station Wildcard is not valid
		// so just do the GET for sta 1
		nSta = (bGetOp) ? 1 : PDI_ALL_STATIONS;
	} else
	{
		nSta = m_nSta + 1;
	}

	return nSta;
}
void CDlgPolhemusConnectPro::OnBnClickedCfgStations()
{
	UpdateData();

	m_bAllStations = (m_nSta == 4);
}

void CDlgPolhemusConnectPro::OnBnClickedGetSIncrement()
{
	INT nSta = ParseStaSelection(TRUE);
	m_ft.GetSIncrement(nSta, m_fIncrement);
	AddResultMsg(_T("GetSIncrement"), nSta);
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSetSIncrement()
{
	UpdateData(TRUE);
	INT nSta = ParseStaSelection(FALSE);
	m_ft.SetSIncrement(nSta, m_fIncrement);
	AddResultMsg(_T("SetSIncrement"), nSta);
}

void CDlgPolhemusConnectPro::OnBnClickedGetSBoresight()
{
	INT nSta = ParseStaSelection(TRUE);
	m_ft.GetSBoresight(nSta, m_oriBore);
	AddResultMsg(_T("GetSBoresight"), nSta);
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSetSBoresight()
{
	UpdateData(TRUE);
	INT nSta = ParseStaSelection(FALSE);
	m_ft.SetSBoresight(nSta, m_oriBore);
	AddResultMsg(_T("SetSBoresight"), nSta);
}

void CDlgPolhemusConnectPro::OnBnClickedClearSBoresight()
{
	UpdateData(TRUE);
	INT nSta = ParseStaSelection(FALSE);
	m_ft.ClearSBoresight(nSta);
	AddResultMsg(_T("ClearSBoresight"), nSta);
}

void CDlgPolhemusConnectPro::OnBnClickedSetSBAngles()
{
	UpdateData(TRUE);
	INT nSta = ParseStaSelection(FALSE);
	m_ft.SetSBAngles(nSta, m_oriBore);
	AddResultMsg(_T("SetSBAngles"), nSta);
}

void CDlgPolhemusConnectPro::OnBnClickedBoresightSta()
{
	INT nSta = ParseStaSelection(FALSE);
	m_ft.BoresightSta(nSta);
	AddResultMsg(_T("BoresightSta"), nSta);
}

void CDlgPolhemusConnectPro::OnBnClickedGetSHemisphere()
{
	INT nSta = ParseStaSelection(TRUE);
	m_ft.GetSHemisphere(nSta, m_vecHemisphere);
	AddResultMsg(_T("GetSHemisphere"), nSta);

	m_ft.GetSHemiTrack(nSta, m_bHemTrack);
	AddResultMsg(_T("GetSHemiTrack"), nSta);
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSetSHemisphere()
{
	UpdateData(TRUE);
	INT nSta = ParseStaSelection(FALSE);

	if (m_bHemTrack)
	{
		if (!(m_ft.SetSHemiTrack(nSta)))
		{
			m_bHemTrack = FALSE;
			UpdateData(FALSE);
		}
		AddResultMsg(_T("SetSHemiTrack"), nSta);
	} else
	{
		m_ft.SetSHemisphere(nSta, m_vecHemisphere);
		AddResultMsg(_T("SetSHemisphere"), nSta);
	}
}

void CDlgPolhemusConnectPro::OnBnClickedGetSSourceFrame()
{
	INT nSta = ParseStaSelection(TRUE);
	m_ft.GetSSourceFrame(nSta, m_oriSrcRot);
	AddResultMsg(_T("GetSSourceFrame"), nSta);
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSetSSourceFrame()
{
	UpdateData(TRUE);
	INT nSta = ParseStaSelection(FALSE);

	m_ft.SetSSourceFrame(nSta, m_oriSrcRot);
	AddResultMsg(_T("SetSSourceFrame"), nSta);
}

void CDlgPolhemusConnectPro::OnBnClickedGetSAlignment()
{
	INT nSta = ParseStaSelection(TRUE);
	m_ft.GetSAlignment(nSta, m_vecAlignO, m_vecAlignX, m_vecAlignY);
	AddResultMsg(_T("GetSAlignment"), nSta);
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSetSAlignment()
{
	UpdateData(TRUE);
	INT nSta = ParseStaSelection(FALSE);

	m_ft.SetSAlignment(nSta, m_vecAlignO, m_vecAlignX, m_vecAlignY);
	AddResultMsg(_T("SetSAlignment"), nSta);
}

void CDlgPolhemusConnectPro::OnBnClickedResetSAlignment()
{
	INT nSta = ParseStaSelection(FALSE);
	m_ft.ResetSAlignment(nSta);
	AddResultMsg(_T("ResetSAlignment"), nSta);

	OnBnClickedGetSAlignment();
}

void CDlgPolhemusConnectPro::OnSize(UINT nType, int cx, int cy)
{
	PositionDlgItems();
	CDialog::OnSize(nType, cx, cy);
	TRACE(_T("OnSize nType = %d, cx = %d, cy = %d\r\n"), nType, cx, cy);

	// TODO: Add your message handler code here
}

void CDlgPolhemusConnectPro::PositionDlgItems()
{
	if (!(::IsWindow(m_edtOutput.m_hWnd)))
	{
		return;
	}

	RECT cr, ocr;
	RECT wr, owr;
	GetClientRect(&cr);
	GetWindowRect(&wr);
	m_edtOutput.GetClientRect(&ocr);
	m_edtOutput.GetWindowRect(&owr);
	INT vwm = wr.bottom - wr.top - cr.bottom;
	INT ooffset = owr.top - wr.top - vwm;

	ocr.top = owr.top - wr.top;
	ocr.left = owr.left - wr.left;
	ocr.right = cr.right - 25;
	ocr.bottom = cr.bottom - ooffset - vwm / 2;
	m_edtOutput.SetWindowPos(NULL, ocr.left, ocr.top, ocr.right, ocr.bottom, SWP_NOMOVE);

}

void CDlgPolhemusConnectPro::OnBnClickedGetSTipOffset()
{
	INT nSta = ParseStaSelection(TRUE);
	m_ft.GetSTipOffset(nSta, m_posTipOff);
	AddResultMsg(_T("GetSTipOffset"), nSta);
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedSetSTipOffset()
{
	UpdateData(TRUE);
	INT nSta = ParseStaSelection(FALSE);
	m_ft.SetSTipOffset(nSta, m_posTipOff);
	AddResultMsg(_T("SetSTipOffset"), nSta);
	UpdateData(FALSE);
}

void CDlgPolhemusConnectPro::OnBnClickedGetSDataList()
{
	CPDImdat mdat;

	INT nSta = ParseStaSelection(TRUE);
	//m_ft.GetSDataList( nSta, m_pdiMDat[nSta-1] );
	m_ft.GetSDataList(nSta, mdat);
	AddResultMsg(_T("GetSDataList"), nSta);

	//DisplayMDat( m_pdiMDat[nSta-1] );
	DisplayMDat(mdat);
	//m_pdiMDat[nSta-1] = mdat;
	m_pdiMDat = mdat;
}

void CDlgPolhemusConnectPro::OnBnClickedSetSDataList()
{
	//Select all stations because you can't configure Stylus flag for only one station.
	SelectStations(4);

	CPDImdat mdat;
	BuildMDat(mdat);
	INT nSta = ParseStaSelection(FALSE);
	BOOL bRet = m_ft.SetSDataList(nSta, mdat);
	AddResultMsg(_T("SetSDataList"), nSta);
	m_pdiMDat = mdat;

	if (bRet)
	{
		m_pdiMDat = mdat;

		/*if (nSta < 0)
		{
			for (int i=0; i<FT_MAX_SENSORS; i++)
				m_pdiMDat[i] = mdat;
		}
		else
		{
			m_pdiMDat[nSta-1] = mdat;
		}*/
	}
}

void CDlgPolhemusConnectPro::DisplayMDat(CPDImdat& mdat)
{
	m_bDatPos = FALSE;
	m_bDatEuler = FALSE;
	m_bDatDirCos = FALSE;
	m_bDatQuat = FALSE;
	m_bDatStylus = FALSE;

	for (int i = 0; i < mdat.NumItems(); i++)
	{
		ePDIMotionData	eDat = mdat.ItemAt(i);

		switch (eDat)
		{
		case PDI_MODATA_POS:           // x, y, z Cartesion pos coords
			m_bDatPos = TRUE;
			break;
		case PDI_MODATA_ORI:           // az, el, ro Euler ori angles
			m_bDatEuler = TRUE;
			break;
		case PDI_MODATA_DIRCOS:        // Direction Cosine Matrix
			m_bDatDirCos = TRUE;
			break;
		case PDI_MODATA_QTRN:          // Orientation Quaternion
			m_bDatQuat = TRUE;
			break;
		case PDI_MODATA_STYLUS:        // Stylus Flag (32-bit)
			m_bDatStylus = TRUE;
			break;
		default:
			break;
		}
	}
	UpdateData(FALSE);
}


void CDlgPolhemusConnectPro::BuildMDat(CPDImdat& mdat)
{
	UpdateData(TRUE);

	mdat.Empty();

	if (m_bDatPos)
		mdat.Append(PDI_MODATA_POS);
	if (m_bDatEuler)
		mdat.Append(PDI_MODATA_ORI);
	if (m_bDatDirCos)
		mdat.Append(PDI_MODATA_DIRCOS);
	if (m_bDatQuat)
		mdat.Append(PDI_MODATA_QTRN);
	if (m_bDatStylus)
		mdat.Append(PDI_MODATA_STYLUS);

	mdat.Append(PDI_MODATA_CRLF);
}


void CDlgPolhemusConnectPro::SelectStations(INT nSta)
{
	UpdateData(TRUE);

	m_nSta = nSta;
	m_bAllStations = (m_nSta == 4);
	UpdateData(FALSE);

}

void CDlgPolhemusConnectPro::OnBnClickedTxtCmd()
{
	UpdateData();
	DWORD dwRspSize = PI_MAX_CMD_BUF_LEN;
	TCHAR szRsp[PI_MAX_CMD_BUF_LEN];
	BOOL  bRes;
	if (m_bTxtCmdCR)
	{
		m_csTxtCmd += _T("\r");
	}

#ifndef _UNICODE
	bRes = m_ft.TxtCmd((LPCSTR)m_csTxtCmd, dwRspSize, szRsp);
#else
	LPCWSTR pwszTxtCmd = (LPCWSTR)m_csTxtCmd;
	bRes = m_ft.TxtCmdW(pwszTxtCmd, dwRspSize, szRsp);
#endif

	AddResultMsg(_T("TxtCmd"));
	if ((dwRspSize != 0) && (bRes))
	{
		szRsp[(dwRspSize < PI_MAX_CMD_BUF_LEN) ? dwRspSize : PI_MAX_CMD_BUF_LEN - 1] = 0;
		AddMsg(CString(szRsp));
	}
}


void CDlgPolhemusConnectPro::OnBnClickedPreset()
{
	UpdateData();

	EnableFilterItems();

}


void CDlgPolhemusConnectPro::OnBnClickedSetSyncMode()
{
	UpdateData();

	if (!(m_ft.SetSyncMode((ePDIFTSyncMode)m_nSyncMode)))
	{
		m_nSyncMode = -1;
		UpdateData(FALSE);
	}

	AddResultMsg(_T("SetSyncMode()"));

}


void CDlgPolhemusConnectPro::OnBnClickedBtnGetsyncmode()
{
	ePDIFTSyncMode eSyncMode;

	if (m_ft.GetSyncMode(eSyncMode))
	{
		m_nSyncMode = (int)eSyncMode;
	}
	AddResultMsg(_T("GetSyncMode"));

	UpdateData(FALSE);
}


void CDlgPolhemusConnectPro::OnBnClickedBtnFiltpreSet()
{
	UpdateData();

	if ((ePDIFilter)m_nFilterPreset == E_PDI_FILTER_CUSTOM)
		return;


	if (!(m_ft.SetPresetFilters((ePDIFilter)m_nFilterPreset)))
	{
		m_nFilterPreset = -1;
		UpdateData(FALSE);
	}

	AddResultMsg(_T("SetPresetFilters()"));

	OnBnClickedGetAttFilter();
	OnBnClickedGetPosFilter();
}

void CDlgPolhemusConnectPro::EnableFilterItems()
{
	UpdateData();

	bool bCustom = ((ePDIFilter)m_nFilterPreset == E_PDI_FILTER_CUSTOM);

	m_btnSetPresetFilters.EnableWindow(!bCustom);

}

void CDlgPolhemusConnectPro::OnBnClickedButtonExit()
{
	if (IDYES == AfxMessageBox(_T("Close the connection?!"), MB_YESNO)) {
		Disconnect();
	}
	CDialog::OnOK();
}


void CDlgPolhemusConnectPro::OnBnClickedPolhemusProPeekconnect()
{
	PeekCont();
}
