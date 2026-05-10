// CDlgPolhemusConnectBsc.cpp : implementation file
//

#include "pch.h"
#include "CDlgPolhemusConnectBsc.h"
#include "afxdialogex.h"
//#include "PDImfc.h"
#include <Winsock2.h>
#include <Ws2tcpip.h>
#include "CPhAcqDefines.h"

//#define _USING_TIMER
//#define IS_LIBPAT(eT) ((eT == PI_TRK_LIBERTY) || (eT == PI_TRK_PATRIOT) || (eT == PI_TRK_LATUS) || (eT == PI_TRK_PALATUS))
//
//#define BUFFER_SIZE_30SEC 0x1FA400   // 30 seconds of xyzaer+fc 8 sensors at 240 hz 
//#define TEST_FRAME_SIZE	42			 // xyzaer+fc+ts+crlf = 42 bytes
//#define TEST_SENSOR_COUNT 3
//#define TEST_UPDATE_RATE_PER_SEC 240
//#define TEST_BYTES_PER_SEC (TEST_FRAME_SIZE * TEST_SENSOR_COUNT * TEST_UPDATE_RATE_PER_SEC)
//#define TEST_BYTES_PER_MIN (TEST_BYTES_PER_SEC * 60)
//#define TEST_OVERFLOW (TEST_BYTES_PER_SEC * 30)
//
//#define TEST_RECORD_MINUTES 5
//#define BUFFER_SIZE_5MIN   ((TEST_BYTES_PER_MIN) * TEST_RECORD_MINUTES) + TEST_OVERFLOW          // xyzaer+fc 3 sensors at 240hz
//#define BUFFER_SIZE BUFFER_SIZE_5MIN
//BYTE	g_pMotionBuf[0x0800];  // 2K worth of data.  == 73 frames of XYZAER
BYTE	g_pMotionBuf[BUFFER_SIZE];
PBYTE g_pFirstCapturedFrame = 0;
DWORD g_dwFirstCapturedFrameSize = 0;
//// This structure matches output frame of Liberty/Patriot/LATUS/PatW frames ONLY
//typedef struct {
//	BINHDR hdr;
//	DWORD  dwFC;
//	DWORD  dwTS;
//	PDI3vec pos;
//	PDI3vec euler;
//	CHAR   crlf[2];
//} LIBPAT_CAP_FRAME, * PLIBPATCAP_FRAME;

LPCTSTR g_szTType[PI_TRK_MAX + 1] = {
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
IMPLEMENT_DYNAMIC(CDlgPolhemusConnectBsc, CDialogEx)

CDlgPolhemusConnectBsc::CDlgPolhemusConnectBsc(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_POLHEMUS_CONNECT_BSC, pParent)
	, m_bSockExport(FALSE)
	, m_nDuration(10)
	, m_csElapsed(_T("00:00"))
	, m_bSec(TRUE)
	, m_eTrackerType(PI_TRK_UNKNOWN)
	, m_bUsePDIsockList(FALSE)
{
	m_bCnxReady = FALSE;
	m_bCont = FALSE;
	m_csFCount = _T("");
	m_bStyPno = FALSE;
	m_bCapture = FALSE;
	m_nStylus = 1;
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON_POLHEMUS_ACQ);
	m_dwStationMap = 0;
	SetupDataList();

	m_nTextSize = 0;
	m_nTextLimit = 0x2000;
	m_dwContFrameCount = 0;
	m_dwFramesDisplayed = 0;
	m_dwOverflowCount = 0;

	CPDIfilter f;
	f.Disable();

	m_pdiDev.Trace(TRUE);
	m_pdiDev.SetPnoBuffer(g_pMotionBuf, BUFFER_SIZE);

	m_pdiG4.SetPnoBuffer(g_pMotionBuf, BUFFER_SIZE);

	m_pdiFT.SetPnoBuffer(g_pMotionBuf, BUFFER_SIZE);
	m_pdiFT.EmulateLibertyPno(TRUE);
	m_pdiFT.Trace(TRUE, 9);
	m_pdiFT.Log(TRUE);

	m_pDev = &m_pdiDev;

	m_pdiSer.SetPDISerialPort(1);
	m_pdiSer.SetBaudRate(PI_BR_115200);

	m_pLastBuf = 0;
	m_sDlgPhBscTitle = "Polhemus connection (Basic)";
	m_sLink = "No connection";
	m_sDevice = "No device";
	m_pDlgParent = NULL;

}

CDlgPolhemusConnectBsc::~CDlgPolhemusConnectBsc()
{
}

void CDlgPolhemusConnectBsc::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_BTN_PNO, m_btnSinglePno);
	DDX_Check(pDX, IDC_CHK_SOCK, m_bSockExport);
	DDX_Control(pDX, IDC_CHK_SOCK, m_btnSock);
	DDX_Control(pDX, IDC_CHK_CAPTURE, m_chkCapture);
	DDX_Control(pDX, IDC_EDT_STYLUSSTA, m_edtStylus);
	DDX_Control(pDX, IDC_CHK_STYPNO, m_chkStyPno);
	DDX_Control(pDX, IDC_CHK_CONT, m_chkCont);
	DDX_Control(pDX, IDC_CHK_CONNECT, m_chkConnect);
	DDX_Control(pDX, IDC_EDT_OUTPUT, m_edtOutput);
	DDX_Check(pDX, IDC_CHK_CONNECT, m_bCnxReady);
	DDX_Check(pDX, IDC_CHK_CONT, m_bCont);
	DDX_Text(pDX, IDC_EDT_FCOUNT, m_csFCount);
	DDX_Check(pDX, IDC_CHK_STYPNO, m_bStyPno);
	DDX_Check(pDX, IDC_CHK_CAPTURE, m_bCapture);
	DDX_Text(pDX, IDC_EDT_STYLUSSTA, m_nStylus);
	DDV_MinMaxInt(pDX, m_nStylus, 1, 8);
	DDX_Text(pDX, IDC_EDIT1, m_nDuration);
	DDX_Text(pDX, IDC_STC_ELAPSEDT, m_csElapsed);
	DDX_Radio(pDX, IDC_RADIO_BAC_MIN, m_bSec);
	DDX_Check(pDX, IDC_CHK_PDISOCK, m_bUsePDIsockList);

}


BEGIN_MESSAGE_MAP(CDlgPolhemusConnectBsc, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_PNO, OnBtnPno)
	ON_BN_CLICKED(IDC_CHK_CONT, OnChkCont)
	ON_BN_CLICKED(IDC_CHK_CONNECT, OnChkConnect)
	ON_MESSAGE(WM_PI_RAWDATA_READY, OnRawDataReady)
	ON_MESSAGE(WM_PI_DATA_STARTED, OnDataStarted)
	ON_MESSAGE(WM_PI_DATA_STOPPED, OnDataStopped)
	//ON_MESSAGE(WM_PI_RAWDATA_ERROR, OnDataError )
	ON_MESSAGE(WM_PI_RAWDATA_WARNING, OnDataWarning)
	ON_WM_TIMER()
	ON_WM_SIZE()
	ON_WM_CANCELMODE()
	ON_BN_CLICKED(IDC_CHK_STYPNO, OnChkStypno)
	ON_BN_CLICKED(IDC_CHK_CAPTURE, OnChkCapture)
	ON_BN_CLICKED(IDC_CHK_SOCK, OnBnSockExport)
	ON_BN_CLICKED(IDC_BTN_CLEAR, &CDlgPolhemusConnectBsc::OnBnClickedBtnClear)
	ON_BN_CLICKED(IDOK, &CDlgPolhemusConnectBsc::OnBnClickedOk)

	ON_BN_CLICKED(ID_POLHEMUS_BSK_PEEK, &CDlgPolhemusConnectBsc::OnBnClickedPolhemusBskPeek)
	ON_BN_CLICKED(IDC_CHK_DISCONNECT, &CDlgPolhemusConnectBsc::OnBnClickedChkDisconnect)
END_MESSAGE_MAP()



BOOL CDlgPolhemusConnectBsc::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	m_font.CreateStockObject(ANSI_FIXED_FONT); //default
	m_edtOutput.SetFont(&m_font);

	return TRUE;  

	// Add "About..." menu item to system menu.

	//// IDM_ABOUTBOX must be in the system command range.
	//ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	//ASSERT(IDM_ABOUTBOX < 0xF000);

	//CMenu* pSysMenu = GetSystemMenu(FALSE);
	//if (pSysMenu != NULL)
	//{
	//	CString strAboutMenu;
	//	strAboutMenu.LoadString(IDS_ABOUTBOX);
	//	if (!strAboutMenu.IsEmpty())
	//	{
	//		pSysMenu->AppendMenu(MF_SEPARATOR);
	//		pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
	//	}
	//}

}
//
//void CDlgPolhemusConnectBsc::OnSysCommand(UINT nID, LPARAM lParam)
//{
//	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
//	{
//		CAboutDlg dlgAbout;
//		dlgAbout.DoModal();
//	} else
//	{
//		CDialog::OnSysCommand(nID, lParam);
//	}
//}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CDlgPolhemusConnectBsc::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);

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

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CDlgPolhemusConnectBsc::OnQueryDragIcon()
{
	return (HCURSOR)m_hIcon;
}

void CDlgPolhemusConnectBsc::OnChkConnect()
{
	Connect();
	UpdateData(TRUE);

	//if (m_chkConnect.GetCheck() == 1)
	//{
	//	Connect();
	//} else
	//{
	//	Disconnect();
	//}
}


void CDlgPolhemusConnectBsc::OnBnClickedChkDisconnect()
{
	Disconnect();
	UpdateData(TRUE);
 }

void CDlgPolhemusConnectBsc::OnBtnPno()
{
	CString msg;
	if (m_dwStationMap == 0)
	{
		UpdateStationMap();
	}

	//m_pDev->ReadSinglePno( m_hWnd );
	PBYTE pBuf = 0;
	DWORD dwSize = 0;
	if (m_pDev->ReadSinglePnoBuf(pBuf, dwSize))
	{
		ParseFrame(pBuf, dwSize);
	}
	AddResultMsg(_T("Read Single Polhemus dataset \n"));
}

void CDlgPolhemusConnectBsc::startSockExport()
{
	UpdateData();
	CString msg;

	m_bSockExport = true;
	if (m_pDev->StartTCPExport(PDI_EXPORT_TCP_ADDR, PDI_EXPORT_TCP_PORT))
	{
		msg.Format(_T("StartTCPExport( %s, %hd ) SUCCESS\r\n"), PDI_EXPORT_TCP_ADDR, PDI_EXPORT_TCP_PORT);
		m_btnSock.SetWindowText(_T("CancelTCPExport()"));
	} else
	{
		msg.Format(_T("StartTCPExport( %s, %hd ) FAIL\r\n"), PDI_EXPORT_TCP_ADDR, PDI_EXPORT_TCP_PORT);
		m_bSockExport = FALSE;
	}


	// ALTERNATIVE usage: Pass ULONG inet address instead of string
	//
	// convert ulong sock addr to network order here only for conversion to text for display
	//struct sockaddr_in sa;
	//sa.sin_addr.s_addr = htonl(PDI_EXPORT_TCP_ADDR_INET);
	//TCHAR tszIPaddr[20];
	//InetNtop(AF_INET, &sa.sin_addr, tszIPaddr, 20);
	//
	//if (m_pDev->StartTCPExport(PDI_EXPORT_TCP_ADDR_INET, PDI_EXPORT_TCP_PORT))
	//{
	//	msg.Format(_T("StartTCPExport( %x (%s), %hd ) SUCCESS\r\n"), PDI_EXPORT_TCP_ADDR_INET, tszIPaddr, PDI_EXPORT_TCP_PORT);
	//	m_btnSock.SetWindowText(_T("CancelTCPExport()"));
	//}
	//else
	//{
	//	msg.Format(_T("StartTCPExport( %x (%s), %hd ) FAIL\r\n"), PDI_EXPORT_TCP_ADDR_INET, tszIPaddr, PDI_EXPORT_TCP_PORT);
	//	m_bSockExport = FALSE;
	//}

	if (m_bUsePDIsockList)
	{
		// Now set the output data list to default for PDIsock to parse:
		//	Note: For G4 this will not affect PDIsock parsing because only NATIVE G4 data is exported
		m_pdiMDat = CPDImdat();
		m_pDev->SetSDataList(-1, m_pdiMDat);
		AddResultMsg(_T("SetSDataList to default"));
	}
	UpdateData(FALSE);
	AddMsg(msg);

}
void CDlgPolhemusConnectBsc::stopSockExport()
{
	UpdateData();
	CString msg;
	if (m_pDev->CancelTCPExport())
	{
		msg = CString(_T("CancelTCPExport() SUCCESS\r\n"));
		m_btnSock.SetWindowText(_T("StartTCPExport()"));
	} else
	{
		msg = CString(_T("CancelTCPExport() FAIL\r\n"));
		m_bSockExport = TRUE;
	}
	if (m_bUsePDIsockList)
	{
		// Now restore the output data list:
		SetupDataList();
		m_pDev->SetSDataList(-1, m_pdiMDat);
		AddResultMsg(_T("SetSDataList"));
	}
	UpdateData(FALSE);
	AddMsg(msg);
}

void CDlgPolhemusConnectBsc::OnBnSockExport()
{
	UpdateData();
	CString msg;

	if (m_bSockExport)
	{
		if (m_pDev->StartTCPExport(PDI_EXPORT_TCP_ADDR, PDI_EXPORT_TCP_PORT))
		{
			msg.Format(_T("StartTCPExport( %s, %hd ) SUCCESS\r\n"), PDI_EXPORT_TCP_ADDR, PDI_EXPORT_TCP_PORT);
			m_btnSock.SetWindowText(_T("CancelTCPExport()"));
		} else
		{
			msg.Format(_T("StartTCPExport( %s, %hd ) FAIL\r\n"), PDI_EXPORT_TCP_ADDR, PDI_EXPORT_TCP_PORT);
			m_bSockExport = FALSE;
		}


		// ALTERNATIVE usage: Pass ULONG inet address instead of string
		//
		// convert ulong sock addr to network order here only for conversion to text for display
		//struct sockaddr_in sa;
		//sa.sin_addr.s_addr = htonl(PDI_EXPORT_TCP_ADDR_INET);
		//TCHAR tszIPaddr[20];
		//InetNtop(AF_INET, &sa.sin_addr, tszIPaddr, 20);
		//
		//if (m_pDev->StartTCPExport(PDI_EXPORT_TCP_ADDR_INET, PDI_EXPORT_TCP_PORT))
		//{
		//	msg.Format(_T("StartTCPExport( %x (%s), %hd ) SUCCESS\r\n"), PDI_EXPORT_TCP_ADDR_INET, tszIPaddr, PDI_EXPORT_TCP_PORT);
		//	m_btnSock.SetWindowText(_T("CancelTCPExport()"));
		//}
		//else
		//{
		//	msg.Format(_T("StartTCPExport( %x (%s), %hd ) FAIL\r\n"), PDI_EXPORT_TCP_ADDR_INET, tszIPaddr, PDI_EXPORT_TCP_PORT);
		//	m_bSockExport = FALSE;
		//}

		if (m_bUsePDIsockList)
		{
			// Now set the output data list to default for PDIsock to parse:
			//	Note: For G4 this will not affect PDIsock parsing because only NATIVE G4 data is exported
			m_pdiMDat = CPDImdat();
			m_pDev->SetSDataList(-1, m_pdiMDat);
			AddResultMsg(_T("SetSDataList to default"));
		}
	} else
	{
		if (m_pDev->CancelTCPExport())
		{
			msg = CString(_T("CancelTCPExport() SUCCESS\r\n"));
			m_btnSock.SetWindowText(_T("StartTCPExport()"));
		} else
		{
			msg = CString(_T("CancelTCPExport() FAIL\r\n"));
			m_bSockExport = TRUE;
		}
		if (m_bUsePDIsockList)
		{
			// Now restore the output data list:
			SetupDataList();
			m_pDev->SetSDataList(-1, m_pdiMDat);
			AddResultMsg(_T("SetSDataList"));
		}
	}
	UpdateData(FALSE);
	AddMsg(msg);
}

void CDlgPolhemusConnectBsc::OnChkCont()
{
	ToggleCont();

	UpdateData(FALSE);
}
LRESULT
CDlgPolhemusConnectBsc::OnRawDataReady(WPARAM wP, LPARAM lP)
{
	CString     msg;
	msg.Format(_T("WM_PI_RAWDATA_READY \r\n"));
	AddMsg(msg);

	m_dwContFrameCount++;
	m_dwContSize += (DWORD)wP;

	//if (!(m_pDev->LastHostFrameCount( m_dwContFrameCount )))
	//{
	//	//CString msg;
	//	AddMsg(CString(_T("Error reading LastHostFrameCount\r\n")));
	//}



	if (m_bCapture)
	{
		if (m_dwContFrameCount == 1)
		{
			g_pFirstCapturedFrame = (PBYTE)lP;
			g_dwFirstCapturedFrameSize = (DWORD)wP;
			AddMsg(CString("First Captured Frame:\r\n"));
			ParseFrame((PBYTE)lP, (DWORD)wP);
		} else if ((m_dwContFrameCount % 10) == 0)
		{
			m_csFCount.Format(_T("%d"), m_dwContFrameCount);

			CTime currTime = CTime::GetCurrentTime();
			CTimeSpan  ts = currTime - m_timeStart;
			m_csElapsed = ts.Format("%M:%S");
			AddMsg(_T("Capture") + m_csElapsed + _T("\n"));
			UpdateData(FALSE);

		}
		return 0;
	}

	if (((PBYTE)lP == g_pMotionBuf) && (m_dwContFrameCount > 1))
	{
		CString msg;
		msg.Format(_T("Wrapping at frame %d\r\n"), m_dwContFrameCount);
		AddMsg(msg);
	}
	//if (m_bCapture)
	//{
	//	if (m_dwContFrameCount == 1)
	//	{
	//		ParseFrame((PBYTE)lP, (DWORD)wP);
	//	}
	//}

	if (((m_bCont) && ((m_dwContFrameCount % 3) == 0)) ||
		(m_bStyPno) ||
		(!m_bCont))
	{
		// display only every 3rd frame if continuous.. 
		ParseFrame((PBYTE)lP, (DWORD)wP);

		//TRACE("CDlgPolhemusConnectBsc::OnRawDataReady parsing frame %d, dwSize = %d, pBuf = %x\r\n", m_dwContFrameCount, wP, lP);
		//TRACE("CDlgPolhemusConnectBsc::OnRawDataReady parsing %dth frame %d\r\n", m_dwContFrameCount, (m_dwContFrameCount % 3));
		m_csFCount.Format(_T("%d"), m_dwContFrameCount);
		UpdateData(FALSE);
	}


	return 0;
}

VOID
CDlgPolhemusConnectBsc::OnTimer(UINT_PTR nIDEvent)
{
	TRACE1("OnTimer: nIDEvent = %x\n", nIDEvent);

	/*PBYTE	pBuf;
	DWORD	dwSize;*/

	StopCapture();
}

int CDlgPolhemusConnectBsc::readOnePnoBuf(CLxyzRxyz& poq,  CPhRxxFloatSet& rxxFloatSet, CString& sData)
{
	if (m_dwStationMap == 0)
	{
		m_pDev->GetStationMap(m_dwStationMap);
		TRACE(_T("GetStationMap \n"));
		TRACE(_T("ActiveStationMap: %#x\r\n"), m_dwStationMap);
 	}

	//m_pDev->ReadSinglePno( m_hWnd );
	poq.zeroPt();
	rxxFloatSet.zeroPts();
	sData.Empty();

	PBYTE pBuf = 0;
	DWORD dwSize = 0;
	if (m_pDev->ReadSinglePnoBuf(pBuf, dwSize))
	{
		CString	msg;
		CString tmp;
		INT		nItemCount = m_pdiMDat.NumItems();
		DWORD	i = 0, s=0;
 		while (i < dwSize)
		{
			BYTE ucSensor = pBuf[i + 2];

			// skip rest of header
			i += 8;

			FLOAT x, y, z;
			FLOAT az, el, ro, q4 = 0;
			DWORD fc = 0;
			DWORD ts = 0;
			DWORD digio = 0;
			CHAR  ch1, ch2;

			msg.Empty();
			tmp.Format(_T("Sensor %d|  "), ucSensor);
			msg += tmp;
			switch (s) {
			case 0:
				rxxFloatSet.m_Rstylus.m_nRxID = ucSensor;
				break;
			case 1:
				rxxFloatSet.m_Rfixed.m_nRxID = ucSensor;
				break;
			}
 

			BOOL bCRLFinOL = FALSE;

			for (INT j = 0; j < nItemCount; j++)
			{
				switch (m_pdiMDat.ItemAt(j))
				{
				case PDI_MODATA_TIMESTAMP:
					ts = *((DWORD*)&pBuf[i]);
					i += sizeof(DWORD);

					tmp.Format(_T("% 10d mSec|  "), ts);
					msg += tmp;

					break;

				case PDI_MODATA_POS:
					x = *((PFLOAT)&pBuf[i]);
					i += sizeof(FLOAT);
					y = *((PFLOAT)&pBuf[i]);
					i += sizeof(FLOAT);
					z = *((PFLOAT)&pBuf[i]);
					i += sizeof(FLOAT);

					tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);	//x, y, z Cartesion pos coords
					msg += tmp;
					////by jing
					//poq.m_fLX = x;
					//poq.m_fLY = y;
					//poq.m_fLZ = z;
					//poq.m_bSetPos = true;
					switch (s) {
					case 0:
						rxxFloatSet.m_Rstylus.m_fLX = x;  
						rxxFloatSet.m_Rstylus.m_fLY = y;
						rxxFloatSet.m_Rstylus.m_fLZ = z;
							break;
					case 1:
						rxxFloatSet.m_Rfixed.m_fLX = x;
						rxxFloatSet.m_Rfixed.m_fLY = y;
						rxxFloatSet.m_Rfixed.m_fLZ = z;
						break;
					}
					break;
				case PDI_MODATA_ORI:
					az = *((PFLOAT)&pBuf[i]);
					i += sizeof(FLOAT);
					el = *((PFLOAT)&pBuf[i]);
					i += sizeof(FLOAT);
					ro = *((PFLOAT)&pBuf[i]);
					i += sizeof(FLOAT);

					tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);	 //az, el, ro Euler ori angles
					msg += tmp;
					//by jing
					//poq.m_fRX = az;
					//poq.m_fRY = el;
					//poq.m_fRZ = ro;
					//poq.m_bSetOrn = true;
					switch (s) {
					case 0:
						rxxFloatSet.m_Rstylus.m_fA = az;
						rxxFloatSet.m_Rstylus.m_fE = el;
						rxxFloatSet.m_Rstylus.m_fR = ro;
 						break;
					case 1:
						rxxFloatSet.m_Rfixed.m_fA = az;
						rxxFloatSet.m_Rfixed.m_fE = el;
						rxxFloatSet.m_Rfixed.m_fR = ro;
						break;
					}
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

					tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);	//Orientation Quaternion
					msg += tmp;
					////by jing
					//poq.m_fAz = az;
					//poq.m_fEl = el;
					//poq.m_fRo = ro;
					//poq.m_fQ4 = q4;
					//poq.m_bSetQua = true;

					break;

				case PDI_MODATA_DIRCOS:
					for (int n = 0; n < 3; n++)
					{
						FLOAT f1, f2, f3;
						f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
						f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
						f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);

						tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3); //Direction Cosine Matrix
						msg += tmp;

						//poq.m_fDcx[n] = f1;
						//poq.m_fDcy[n] = f2;
						//poq.m_fDcz[n] = f3;

					}
					break;


				case PDI_MODATA_FRAMECOUNT:
					fc = *((DWORD*)&pBuf[i]);
					i += sizeof(DWORD);

					tmp.Format(_T("%05d|  "), fc);
					msg += tmp;

					break;
				case PDI_MODATA_DIGIO:
					digio = *((DWORD*)&pBuf[i]);
					i += sizeof(DWORD);

					tmp.Format(_T("0x%08x|  "), digio);
					msg += tmp;
					break;

				case PDI_MODATA_CRLF:

					ch1 = *((CHAR*)&pBuf[i]);
					i += sizeof(CHAR);
					ch2 = *((CHAR*)&pBuf[i]);
					i += sizeof(CHAR);

					tmp.Format(_T("%c%c"), ch1, ch2);
					msg += tmp;
					bCRLFinOL = TRUE;
					break;

				default:
					break;
				}
			}

			s++;
			if (!bCRLFinOL)
				msg += _T("\r\n");

			sData += msg;
			//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
 			TRACE(msg);
		}
		m_dwFramesDisplayed++;

		if (s >= 2) {
			//read all the position and oreintation;
			poq.m_fLX = rxxFloatSet.m_Rstylus.m_fLX - rxxFloatSet.m_Rfixed.m_fLX;
			poq.m_fLY = rxxFloatSet.m_Rstylus.m_fLY - rxxFloatSet.m_Rfixed.m_fLY;
			poq.m_fLZ = rxxFloatSet.m_Rstylus.m_fLZ - rxxFloatSet.m_Rfixed.m_fLZ;
			poq.m_fRX = rxxFloatSet.m_Rstylus.m_fA;//Azimuth
			poq.m_fRY = rxxFloatSet.m_Rstylus.m_fE;//Elevation
			poq.m_fRZ = rxxFloatSet.m_Rstylus.m_fR;//Roll
			poq.m_nMark = true;
			return true;// TRACE(_T("ReadSinglePno \r\n"));
		}
	}
	TRACE(_T("ReadSinglePno \r\n"));

	return true;
}

VOID
CDlgPolhemusConnectBsc::ParseFrame(PBYTE pBuf, DWORD dwSize, BOOL bToFile/*=FALSE*/)
{
	CString	msg;
	CString tmp;
	INT		nItemCount = m_pdiMDat.NumItems();
	DWORD	i = 0, s=0;

	CPhRxxFloatSet* pItmSet = new CPhRxxFloatSet();
	if (!pItmSet) {
		AfxMessageBox(_T("Initialize dataset memory failed?!"));
		return;
	}

	while (i < dwSize)
	{
 		BYTE ucSensor = pBuf[i + 2];

		// skip rest of header
		i += 8;

		FLOAT x, y, z;
		FLOAT az, el, ro, q4 = 0;
		DWORD fc = 0;
		DWORD ts = 0;
		DWORD digio = 0;
		CHAR  ch1, ch2;

		msg.Empty();
		tmp.Format(_T("Sensor %d|  "), ucSensor);
		msg += tmp;
		switch (s) {
		case 0:
			pItmSet->m_Rstylus.m_nRxID = ucSensor;
			break;
		case 1:
			pItmSet->m_Rfixed.m_nRxID = ucSensor;
			break;
		}
		BOOL bCRLFinOL = FALSE;

		for (INT j = 0; j < nItemCount; j++)
		{
			switch (m_pdiMDat.ItemAt(j))
			{
			case PDI_MODATA_TIMESTAMP:
				ts = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				tmp.Format(_T("% 10d mSec|  "), ts);
				msg += tmp;

				break;

			case PDI_MODATA_POS:
				x = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				y = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				z = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);
				msg += tmp;

				switch (s) {
				case 0:
					pItmSet->m_Rstylus.m_fLX = x;
					pItmSet->m_Rstylus.m_fLY = y;
					pItmSet->m_Rstylus.m_fLZ = z;
					break;
				case 1:
					pItmSet->m_Rfixed.m_fLX = x;
					pItmSet->m_Rfixed.m_fLY = y;
					pItmSet->m_Rfixed.m_fLZ = z;
					break;
				}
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

				switch (s) {
				case 0:
					pItmSet->m_Rstylus.m_fA = az;
					pItmSet->m_Rstylus.m_fE = el;
					pItmSet->m_Rstylus.m_fR = ro;
					break;
				case 1:
					pItmSet->m_Rfixed.m_fA = az;
					pItmSet->m_Rfixed.m_fE = el;
					pItmSet->m_Rfixed.m_fR = ro;
					break;
				}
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

					tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3);
					msg += tmp;
				}
				break;


			case PDI_MODATA_FRAMECOUNT:
				fc = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				tmp.Format(_T("%05d|  "), fc);
				msg += tmp;

				break;
			case PDI_MODATA_DIGIO:
				digio = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				tmp.Format(_T("0x%08x|  "), digio);
				msg += tmp;
				break;

			case PDI_MODATA_CRLF:

				ch1 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);
				ch2 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);

				tmp.Format(_T("%c%c"), ch1, ch2);
				msg += tmp;
				bCRLFinOL = TRUE;
				break;

			default:
				break;
			}
		}

		if (!bCRLFinOL)
			msg += _T("\r\n");

			AddMsg(msg);
		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
		//if (bFile)
		//{
		//	file.Write((PVOID)(LPCTSTR)msg, msg.GetLength() * sizeof(TCHAR));
		//} else
		//{
		//	AddMsg(msg);
		//}
	}
	m_dwFramesDisplayed++;
	if (s >= 2) {
		//read all the position and oreintation;
		CLxyzRxyz* poq = new CLxyzRxyz();

		poq->m_fLX = pItmSet->m_Rstylus.m_fLX - pItmSet->m_Rfixed.m_fLX;
		poq->m_fLY = pItmSet->m_Rstylus.m_fLY - pItmSet->m_Rfixed.m_fLY;
		poq->m_fLZ = pItmSet->m_Rstylus.m_fLZ - pItmSet->m_Rfixed.m_fLZ;
		poq->m_fRX = pItmSet->m_Rstylus.m_fA;//Azimuth
		poq->m_fRY = pItmSet->m_Rstylus.m_fE;//Elevation
		poq->m_fRZ = pItmSet->m_Rstylus.m_fR;//Roll
		poq->m_nMark = true;
		if (m_pDlgParent) {
			m_pDlgParent->PostMessageW(WM_TRACK_STYLUSPOX_SEND, (WPARAM)poq, (LPARAM)pItmSet);
 		}
		 // TRACE(_T("ReadSinglePno \r\n"));
	}
	//BOOL	bFile = bToFile;
	//CFileDialog fdlg(TRUE, CString(_T("txt")), NULL, OFN_OVERWRITEPROMPT, CString(_T("Text Files (*.txt)|*.txt|All Files (*.*)|*.*||")), this);
	//CFile	file;

	//if (bToFile)
	//{
	//	if (IDOK == fdlg.DoModal())
	//	{
	//		bFile = file.Open(fdlg.GetPathName(), CFile::modeCreate | CFile::modeReadWrite);
	//	} else
	//	{
	//		bFile = FALSE;
	//	}

	//	if (!bFile)
	//		return;
	//}
	//if (bFile)
	//{
	//	file.Close();

	//	//if (::AfxMessageBox(_T("View File?"), MB_YESNO) == IDYES)
	//	//{
	//	//	CString str;
	//	//	str.Format(_T("notepad.exe %s"), (LPCTSTR)fdlg.GetPathName());
	//	//	// AfxGetApp()->LaunchApp(str);
	//	//	//((CPDImfcApp*)::AfxGetApp)->LaunchApp(str);
	//	//}
	//}
}

LRESULT
CDlgPolhemusConnectBsc::OnDataStarted(WPARAM wP, LPARAM lP)
{
	//TRACE0("CDlgPolhemusConnectBsc::OnDataStarted\n");
	CString     msg;
	msg.Format(_T("WM_PI_DATA_STARTED\r\n"));
	AddMsg(msg);

	//m_bCont = TRUE;
	m_dwContFrameCount = 0;
	m_dwFramesDisplayed = 0;
	m_dwOverflowCount = 0;
	m_dwContSize = 0;

	if (m_bCapture)
	{
		StartCaptureTimer();
	}

	m_timeStart = CTime::GetCurrentTime();

	EnableButtons();

	UpdateData(FALSE);

	return 0;
}

VOID
CDlgPolhemusConnectBsc::StartCaptureTimer(VOID)
{
	CString msg;
	// only enough buffer to record 5 minutes.
	// to alter this, change BUFFER_SIZE definition
	UINT seconds = m_nDuration * (m_bSec ? 1 : 60);
	if (seconds > TEST_RECORD_MINUTES * 60)
	{
		msg.Format(_T("!!!! NOT ENOUGH BUFFER TO RECORD %d seconds:\r\n\tg_pMotionBuf[BUFFER_SIZE=%d] holds at most %d seconds, %d sensors, framesize %d bytes at %d frames per second\r\n"),
			seconds, BUFFER_SIZE, TEST_RECORD_MINUTES * 60, TEST_SENSOR_COUNT, TEST_FRAME_SIZE, TEST_UPDATE_RATE_PER_SEC);
		AddMsg(msg);
		seconds = TEST_RECORD_MINUTES * 60;
	}
	m_uIDTimer = ::SetTimer(m_hWnd, 1, seconds * 1000, 0);
	//m_uIDTimer = ::SetTimer(m_hWnd, 1, 10000, 0);
	msg.Format(_T("CDlgPolhemusConnectBsc::StartCaptureTimer %d seconds: m_uIDTimer = 0x%x\r\n"), seconds, m_uIDTimer);
	AddMsg(msg);
	if (!m_uIDTimer)
	{
		msg.Format(_T("Timer error!\r\n"));
		AddMsg(msg);
		StopCont();
	}
}

VOID
CDlgPolhemusConnectBsc::StopCaptureTimer(VOID)
{
	if (m_uIDTimer)
	{
		CString msg;
		if (!(::KillTimer(m_hWnd, m_uIDTimer)))
		{
			msg.Format(_T("KillTimer error!\r\n"));
			AddMsg(msg);
		} else
		{
			msg.Format(_T("Timer %x stopped\r\n"), m_uIDTimer);
		}
	}
}

LRESULT
CDlgPolhemusConnectBsc::OnDataStopped(WPARAM wP, LPARAM lP)
{
	//TRACE0("CDlgPolhemusConnectBsc::OnDataStopped\n");
	CString     msg;

	CTimeSpan  ts = m_timeStop - m_timeStart;
	CString    s = ts.Format("%M:%S");
	msg.Format(_T("WM_PI_DATA_STOPPED: time elapsed %s,  %d frames collected, %d bytes, %d frames dropped, %d frames displayed\r\n"),
		(LPCTSTR)s, m_dwContFrameCount, m_dwContSize, m_dwOverflowCount, m_dwFramesDisplayed);
	AddMsg(msg);

	DWORD dwLastHostFC = 0;

	if (!(m_pDev->LastHostFrameCount(dwLastHostFC)))
	{
		AddResultMsg(_T("LastHostFrameCount"));
	}

	PBYTE pLast;
	DWORD dwSizeLast;
	m_pDev->LastPnoPtr(pLast, dwSizeLast);

	if (m_bCapture)
	{
		ParseFrame(pLast, dwSizeLast, FALSE);

		if (!(m_pDev->LastHostFrameCount(m_dwContFrameCount)))
		{
			AddMsg(CString(_T("Error reading LastHostFrameCount\r\n")));
		}
		m_csFCount.Format(_T("%d"), dwLastHostFC);


		if (g_pFirstCapturedFrame)
		{
			PLIBPATCAP_FRAME pFirstCap = (PLIBPATCAP_FRAME)g_pFirstCapturedFrame;
			PLIBPATCAP_FRAME pLastCap = (PLIBPATCAP_FRAME)pLast;
			DWORD dwFCdiff = pLastCap->dwFC - pFirstCap->dwFC;
			DWORD dwTSdiff = pLastCap->dwTS - pFirstCap->dwTS;

			m_dwContSize = (DWORD)((ptrdiff_t)pLastCap - (ptrdiff_t)pFirstCap + dwSizeLast);

			if (IS_LIBPAT(m_eTrackerType))
			{
				CString msg;
				msg.Format(_T("\r\nCapture : % 05d|  % 10d mSec / %d Sec , Byte Count = %d, HostFrameCount %d"),
					dwFCdiff, dwTSdiff, dwTSdiff / 1000, m_dwContSize, dwLastHostFC);
				AddMsg(msg);
			}

		}

		ParseFrame(g_pMotionBuf, m_dwContSize, TRUE);
	}

	if (m_bStyPno)
	{
		ClearStyMode();
	}

	m_bCont = FALSE;
	m_bStyPno = FALSE;
	m_bCapture = FALSE;

	EnableButtons();

	UpdateData(FALSE);

	return 0;
}

LRESULT
CDlgPolhemusConnectBsc::OnDataError(WPARAM wP, LPARAM lP)
{
	CString     msg;
	msg.Format(_T("WM_PI_RAWDATA_ERROR received: %s\r\n"),
		m_pDev->ResultStr((ePiErrCode)wP, (ePiDevError)lP));
	AddMsg(msg);

	if (((IS_PI_SYS_ERROR(wP)) || IS_PI_DEVICE_ERROR(wP)) && m_bCont)
	{
		ToggleCont();
	}

	if ((ePiErrCode)wP == PI_HOST_OVERFLOW_ERROR)
	{
		m_dwOverflowCount++;
	}

	return 0;
}

LRESULT
CDlgPolhemusConnectBsc::OnDataWarning(WPARAM wP, LPARAM lP)
{
	CString     msg;
	msg.Format(_T("WM_PI_RAWDATA_WARNING received: %s\r\n"),
		m_pDev->ResultStr((ePiErrCode)wP, (ePiDevError)lP));
	AddMsg(msg);

	return 0;
}

VOID CDlgPolhemusConnectBsc::Connect()
{
	m_sDevice = "None";
	m_sLink = "None";
	CString msg;
	if (!(m_pDev->CnxReady()))
	{
		m_pDev = &m_pdiDev;

		ePiCommType eType;
		BOOL	bAgain = FALSE;

		do
		{
			m_pDev->SetSerialIF(&m_pdiSer);
			eType = m_pDev->DiscoverCnx(FALSE);
			AddResultMsg(_T("DiscoverCnx"));
			bAgain = FALSE;

			if (eType < 0)
			{
				ePiErrCode eErr = m_pDev->GetLastResult();
				switch (eErr)
				{
				case PI_API_G4_DEV:
				{
					m_pDev = &m_pdiG4;
					m_sDevice = "G4 Device";

					CFileDialog filedlg(TRUE, _T(""), _T("*.g4c"), OFN_NOCHANGEDIR);
					if (filedlg.DoModal() == IDOK)
					{
						CString strCalFilePath = filedlg.GetPathName();
						m_pdiG4.SetSrcCalFilePath(strCalFilePath);
						bAgain = TRUE;
					}

				}
				break;
				case PI_API_FT_DEV:
				{
					m_pDev = &m_pdiFT;
					bAgain = TRUE;
					m_sDevice = "FasTrak";
				}
				break;
				default:
					break;
				}
			}

		} while (bAgain);


		switch (eType)
		{
		case PI_CNX_USB:
			m_sLink = "USB";
			msg.Format(_T("USB Connection: %s : %s \r\n"), m_pDev->GetLastResultStr(), g_szTType[m_pDev->TrackerType()]);
			break;
		case PI_CNX_SERIAL:
				m_sLink = "Serial";
		msg.Format(_T("Serial Connection: %s : %s\r\n"), m_pDev->GetLastResultStr(), g_szTType[m_pDev->TrackerType()]);
			break;
		default:
			msg.Format(_T("Link: %s : %s\r\n"), m_pDev->GetLastResultStr(), g_szTType[m_pDev->TrackerType()]);
			m_sLink = msg;
			break;
		}
		m_bCnxReady = m_pDev->CnxReady();
		AddMsg(msg);

		if (m_bCnxReady)
		{
			SetupDevice();
		}
	} else
	{
		msg.Format(_T("Already connected\r\n"));
		m_bCnxReady = TRUE;
		AddMsg(msg);
	}

}

VOID CDlgPolhemusConnectBsc::Disconnect()
{
	CString msg;
	if (!(m_pdiDev.CnxReady()))
	{
		msg.Format(_T("Already disconnected\r\n"));
		m_bCnxReady = FALSE;
	} else
	{
		m_pdiDev.Disconnect();
		m_bCnxReady = m_pdiDev.CnxReady();
		msg.Format(_T("Disconnect result: %s\r\n"), m_pdiDev.GetLastResultStr());
	}
	AddMsg(msg);
}

VOID CDlgPolhemusConnectBsc::SetupDataList(VOID)
{
	if (IS_FT(m_eTrackerType))
	{
		// For FasTrak, return to default data list.  FT does not support frame count or timestamp.
 		m_pdiMDat = CPDImdat();
		//add by jing
		CString msg;
 		msg.Format(_T("FasTrak does not support frame count or timestamp\r\n"));
		AddMsg(msg);
 	} else
	{
		m_pdiMDat.Empty();
		m_dwFrameSize = 8;  // size of binary header

		m_pdiMDat.Append(PDI_MODATA_FRAMECOUNT);
		m_dwFrameSize += 4;   // size of Frame Count

		if (m_eTrackerType != PI_TRK_G4)
		{
			m_pdiMDat.Append(PDI_MODATA_TIMESTAMP);
			m_dwFrameSize += 4;   // size of TimeStamp
		}

		//m_pdiMDat.Append( PDI_MODATA_DIGIO );
		//m_dwFrameSize += 4;

		m_pdiMDat.Append(PDI_MODATA_POS);
		m_dwFrameSize += 12;

		m_pdiMDat.Append(PDI_MODATA_ORI);
		m_dwFrameSize += 12;

		//m_pdiMDat.Append( PDI_MODATA_QTRN );
		//m_dwFrameSize += 16;

		//m_pdiMDat.Append( PDI_MODATA_DIRCOS );
		//m_dwFrameSize += 36;

		// G4 Legacy mode does not support the CRLF
		if (m_eTrackerType != PI_TRK_G4)
		{
			m_pdiMDat.Append(PDI_MODATA_CRLF);
			m_dwFrameSize += 2;
		}
	}
	INT		nItemCount = m_pdiMDat.NumItems();
	CString msg;
	msg.Format(_T("PdiMData nItemCount:%d \r\n"), nItemCount);
	AddMsg(msg);

	//INT i = 0;
}

VOID CDlgPolhemusConnectBsc::SetupDevice(VOID)
{
	CString msg;

	m_eTrackerType = m_pDev->TrackerType();

	SetupDataList();

	// Set Datalist using wildcard station num -1
	BOOL bResult = m_pDev->SetSDataList(-1, m_pdiMDat);
	AddResultMsg(_T("SetSDataList"));

	if (!bResult)
	{
		m_pDev->GetSDataList(1, m_pdiMDat);
		AddResultMsg(_T("GetSDataList"));
	}

	INT		nItemCount = m_pdiMDat.NumItems();
	INT i = 0;

	//m_pDev->SetFrameRate( PI_FRATE_240 );
	//AddResultMsg(_T("SetFrameRate"));

	//m_pDev->SetMetric( TRUE );
	//AddResultMsg(_T("SetMetric"));

	CPDIbiterr cBE;
	m_pDev->GetBITErrs(cBE);
	AddResultMsg(_T("GetBITErrs"));

	TCHAR sz[200] = { 0 };
	cBE.Parse(sz, 200);
	msg.Format(_T("BIT Errors: %s\r\n"), sz);
	AddMsg(msg);

	if (!(cBE.IsClear()))
	{
		m_pDev->ClearBITErrs();
		AddResultMsg(_T("ClearBITErrs"));
	}

	UpdateStationMap();
}

VOID
CDlgPolhemusConnectBsc::UpdateStationMap()
{
	m_pDev->GetStationMap(m_dwStationMap);
	AddResultMsg(_T("GetStationMap"));

	CString msg;
	msg.Format(_T("ActiveStationMap: %#x\r\n"), m_dwStationMap);
	AddMsg(msg);
}

VOID CDlgPolhemusConnectBsc::ToggleCont(VOID)
{

	if (!m_bCont)
	{
		StartCont();
	} else
	{
		StopCont();
	}
}

VOID
CDlgPolhemusConnectBsc::EnableButtons(VOID)
{
	if (m_bCapture) {
		m_chkCapture.SetWindowTextW(_T("Stop Capture"));
	} else {
		m_chkCapture.SetWindowTextW(_T("Start capture"));
	}
	m_chkCapture.EnableWindow(!m_bCont && !m_bStyPno);

	if (m_bCont) {
		m_chkCont.SetWindowTextW(_T("Discontinue read..."));
	} else {
  		m_chkCont.SetWindowTextW(_T("Continue read..."));
	}
	m_chkCont.EnableWindow(!m_bCapture);
	if (m_bStyPno) {
		m_chkStyPno.SetWindowTextW(_T("Stop stylus"));
	} else {
		m_chkStyPno.SetWindowTextW(_T("Start stylus"));
 	}
	m_chkStyPno.EnableWindow(!m_bCapture);

	if ((m_bCont) || (m_bStyPno) || (m_bCapture)) {
 		m_btnSinglePno.SetWindowTextW(_T("Cannot read"));
	} else {
 		m_btnSinglePno.SetWindowTextW(_T("Read one data"));
	}
	m_btnSinglePno.EnableWindow(!m_bCont && !m_bStyPno && !m_bCapture);
	if (m_bCnxReady) {
		m_sDlgPhBscTitle.Format(_T("Polhemus %s <-> %s (Basic)"), m_sLink, m_sDevice);
	} else {
		m_sDlgPhBscTitle.Format(_T("Polhemus %s -x- %s (Basic)"), m_sLink, m_sDevice);
	}
	SetWindowTextW(m_sDlgPhBscTitle);
}

VOID CDlgPolhemusConnectBsc::StartCont(VOID)
{
	CString msg;

	if (m_pDev->StartContPno(m_hWnd))
	{
		m_bCont = TRUE;
	} else
	{
		m_bCont = FALSE;
	}
	AddResultMsg(_T("StartContPno"));

	UpdateData(FALSE);

}

VOID CDlgPolhemusConnectBsc::StopCont(VOID)
{
	CString msg;

	m_timeStop = CTime::GetCurrentTime();


	if (m_pDev->StopContPno())
	{
		m_bCont = FALSE;
	}
	AddResultMsg(_T("StopContPno"));
	UpdateData(FALSE);
}

VOID CDlgPolhemusConnectBsc::ToggleStyPno(VOID)
{

	if (!m_bStyPno)
	{
		StartStyPno();
	} else
	{
		StopStyPno();
	}
	CString s;
	s.Format(_T("Toggle StyPno:%d"), m_bStyPno);
	AddResultMsg(s);
	UpdateData(FALSE);

}

VOID CDlgPolhemusConnectBsc::StartStyPno(VOID)
{
	CString msg;

	if (!m_bCont)
	{
		UpdateData(TRUE);
		UpdateStationMap();

		if (((1 << (m_nStylus - 1)) & (m_dwStationMap)) == 0)
		{
			msg.Format(_T("Stylus Station %d is not an active Station."), m_nStylus);
			::AfxMessageBox(msg, MB_OK | MB_ICONSTOP);
			m_bStyPno = FALSE;
			return;
		}

		ClearStyMode();

		m_pDev->SetSStylusMode(m_nStylus, PI_STYMODE_POINT);
		msg.Format(_T("SetStylusMode %d PI_STYMODE_POINT"), m_nStylus);
		AddResultMsg(msg);
	}

	if (m_pDev->StartStylusPno(m_hWnd))
	{
		m_bStyPno = TRUE;
	} else
	{
		m_bStyPno = FALSE;
	}
	AddResultMsg(_T("StartStylusPno"));

	UpdateData(FALSE);
}

VOID CDlgPolhemusConnectBsc::StopStyPno(VOID)
{
	CString msg;

	m_timeStop = CTime::GetCurrentTime();

	if (m_pDev->StopStylusPno())
	{
		m_bStyPno = FALSE;
	}
	AddResultMsg(_T("StopStylusPno"));

	UpdateData(FALSE);
}

VOID
CDlgPolhemusConnectBsc::ClearStyMode(VOID)
{
	m_pDev->SetSStylusMode(-1, PI_STYMODE_MOUSE);
	AddResultMsg(_T("SetSStylusMode -1 PI_STYMODE_MOUSE"));
}

VOID CDlgPolhemusConnectBsc::ToggleCapture(VOID)
{

	if (m_bCapture)
	{
		StartCapture();
	} else
	{
		StopCapture();
	}
	CString s;
	s.Format(_T("ToggleCapture:%d"), m_bCapture);
	AddResultMsg(s);
	UpdateData(false);
}

VOID CDlgPolhemusConnectBsc::StartCapture(VOID)
{
	CString msg;

	m_pDev->SetPnoBuffer(g_pMotionBuf, BUFFER_SIZE);
	m_pDev->ResetHostFrameCount();
	m_pDev->ResetFrameCount();
	AddResultMsg(_T("ResetFrameCount"));
	m_pDev->ResetTimeStamp();
	AddResultMsg(_T("ResetTimeStamp"));

	if (m_pDev->StartContPno(m_hWnd))
	{
		m_bCapture = TRUE;
	}
	AddResultMsg(_T("Start Capture...\n"));
}

VOID CDlgPolhemusConnectBsc::StopCapture(VOID)
{
	CString msg;

	m_timeStop = CTime::GetCurrentTime();

	StopCaptureTimer();

	m_pDev->StopContPno();

	AddResultMsg(_T("Stop Capture..."));
}


VOID CDlgPolhemusConnectBsc::AddMsg(CString& csMsg)
{
	if (!m_edtOutput.m_hWnd)	return;
	if (!m_edtOutput.IsWindowVisible()) return;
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
	if (this->IsWindowVisible()) { //add by jing
		m_edtOutput.SetSel(nLastLineIndex, nLastLineIndex, TRUE);

		m_edtOutput.ReplaceSel(csMsg);
		nCount = m_edtOutput.GetLineCount();
		nLastLineIndex = m_edtOutput.LineIndex(nCount - 1);

		// position cursor at end again, and scroll
		m_edtOutput.SetSel(nLastLineIndex, nLastLineIndex);

		m_edtOutput.SetModify(FALSE);
	}

}

VOID
CDlgPolhemusConnectBsc::AddResultMsg(LPCTSTR szCmd)
{
	CString msg;

	// FT TEST
	//msg.Format(_T("%s result: %s\r\n"), szCmd, m_pdiFT.GetLastResultStr() );
	msg.Format(_T("%s result: %s\r\n"), szCmd, m_pDev->GetLastResultStr());
	AddMsg(msg);
}


void CDlgPolhemusConnectBsc::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	PositionDlgItems();
}

void CDlgPolhemusConnectBsc::OnCancelMode()
{
	CDialog::OnCancelMode();

	PositionDlgItems();

}

VOID CDlgPolhemusConnectBsc::PositionDlgItems(VOID)
{
	if (!(::IsWindow(m_edtOutput.m_hWnd)))
	{
		return;
	}

	RECT  cr, ocr;

	GetClientRect(&cr);
	m_edtOutput.GetClientRect(&ocr);

	// Cmd Edit
	ocr.right = cr.right - (20);
	ocr.bottom = cr.bottom - 105;
	m_edtOutput.SetWindowPos(NULL, 0, 0, ocr.right, ocr.bottom, SWP_NOMOVE);

}

void CDlgPolhemusConnectBsc::OnChkStypno()
{
	ToggleStyPno();

	UpdateData(FALSE);
}

void CDlgPolhemusConnectBsc::OnChkCapture()
{
	UpdateData(TRUE);
	ToggleCapture();

}


void CDlgPolhemusConnectBsc::OnBnClickedBtnClear()
{
	m_edtOutput.SetWindowText(_T(""));
}


void CDlgPolhemusConnectBsc::OnBnClickedOk()
{
	if (IDYES == AfxMessageBox(_T("Close the connection?!"), MB_YESNO)) {
		Disconnect();
	}
	CDialog::OnOK();
}


void CDlgPolhemusConnectBsc::OnBnClickedPolhemusBskPeek()
{
 	PBYTE pBuf;
	DWORD dwSize;

	if (!(m_pDev->LastPnoPtr(pBuf, dwSize)))
	{
		AddResultMsg(CString(_T("ReadSinglePnoBuf")));
	} else if (pBuf != m_pLastBuf)
	{
		ParseFrame(pBuf, dwSize);
		m_pLastBuf = pBuf;
	}

	EnableButtons();
	UpdateData(false);

}
