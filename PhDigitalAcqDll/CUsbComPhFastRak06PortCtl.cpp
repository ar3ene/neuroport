// CUsbComPhFastRak06PortCtl.cpp : implementation file
//

#include "pch.h"
#include "CUsbComPhFastRak06PortCtl.h"


// CUsbComPhFastRak06PortCtl

CUsbComPhFastRak06PortCtl::CUsbComPhFastRak06PortCtl()
{
	SetupDataList();
	CPDIfilter f;
	f.Disable();

}

CUsbComPhFastRak06PortCtl::~CUsbComPhFastRak06PortCtl()
{
}



void CUsbComPhFastRak06PortCtl::startSockExport()
{
	if (m_pDlgParent) m_pDlgParent->UpdateData();
	CString msg;

	m_bSockExport = true;
	if (m_pDev->StartTCPExport(PDI_EXPORT_TCP_ADDR, PDI_EXPORT_TCP_PORT))
	{
		msg.Format(_T("StartTCPExport( %s, %hd ) SUCCESS\r\n"), PDI_EXPORT_TCP_ADDR, PDI_EXPORT_TCP_PORT);
		//m_btnSock.SetWindowText(_T("CancelTCPExport()"));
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
	AddMsg(msg);	
	//	m_sMsg = msg;//
	//if (m_pDlgParent) {
	//	m_pDlgParent->PostMessageW(WM_TRACK_UPDATE_INFOCTL);// UpdateData(false);
	//}
   
}

void CUsbComPhFastRak06PortCtl::stopSockExport()
{
	if (m_pDlgParent) m_pDlgParent->UpdateData();
	CString msg;
	if (m_pDev->CancelTCPExport())
	{
		msg = CString(_T("CancelTCPExport() SUCCESS\r\n"));
		//m_btnSock.SetWindowText(_T("StartTCPExport()"));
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
	if (m_pDlgParent) m_pDlgParent->UpdateData(FALSE);
	AddMsg(msg);
}

int CUsbComPhFastRak06PortCtl::resetTracker()
{
	if (m_pDlgParent) m_pDlgParent->UpdateData();
	CString msg;
	if (m_pDev->ResetTracker())
	{
		msg = CString(_T("ResetTracker() SUCCESS\r\n"));
		//m_btnSock.SetWindowText(_T("StartTCPExport()"));
	} else
	{
		msg = CString(_T("ResetTracker() FAIL\r\n"));
	}

	if (m_pDlgParent) m_pDlgParent->UpdateData(FALSE);
	AddMsg(msg);

	return 0;
}

VOID CUsbComPhFastRak06PortCtl::Connect()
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
			msg.Format(_T("USB Connection: %s : %s \r\n"), m_pDev->GetLastResultStr(), g_szTTypeUsb[m_pDev->TrackerType()]);
			break;
		case PI_CNX_SERIAL:
			m_sLink = "Serial";
			msg.Format(_T("Serial Connection: %s : %s\r\n"), m_pDev->GetLastResultStr(), g_szTTypeUsb[m_pDev->TrackerType()]);
			break;
		default:
			msg.Format(_T("Link: %s : %s\r\n"), m_pDev->GetLastResultStr(), g_szTTypeUsb[m_pDev->TrackerType()]);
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

VOID CUsbComPhFastRak06PortCtl::Disconnect()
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

VOID CUsbComPhFastRak06PortCtl::SetupDataList(VOID)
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

VOID CUsbComPhFastRak06PortCtl::SetupDevice(VOID)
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
CUsbComPhFastRak06PortCtl::UpdateStationMap()
{
	m_pDev->GetStationMap(m_dwStationMap);
	AddResultMsg(_T("GetStationMap"));

	CString msg;
	msg.Format(_T("ActiveStationMap: %#x\r\n"), m_dwStationMap);
	AddMsg(msg);
}

VOID CUsbComPhFastRak06PortCtl::ToggleCont(VOID)
{

	if (!m_bCont)
	{
		StartCont();
	} else
	{
		StopCont();
	}
}

VOID CUsbComPhFastRak06PortCtl::StartCont(VOID)
{
	ASSERT(m_pDlgParent);
	CString msg;

	if (m_pDev->StartContPno(m_pDlgParent->m_hWnd))
	{
		m_bCont = TRUE;
	} else
	{
		m_bCont = FALSE;
	}
	AddResultMsg(_T("StartContPno"));

	if(m_pDlgParent) m_pDlgParent->UpdateData(FALSE);

}

VOID CUsbComPhFastRak06PortCtl::StopCont(VOID)
{
	CString msg;

	m_timeStop = CTime::GetCurrentTime();


	if (m_pDev->StopContPno())
	{
		m_bCont = FALSE;
	}
	AddResultMsg(_T("StopContPno"));
	if (m_pDlgParent)m_pDlgParent->UpdateData(FALSE);
}

VOID CUsbComPhFastRak06PortCtl::ToggleStyPno(VOID)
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
	if (m_pDlgParent)m_pDlgParent->UpdateData(FALSE);

}

VOID CUsbComPhFastRak06PortCtl::StartStyPno(VOID)
{
	ASSERT(m_pDlgParent);
	CString msg;

	if (!m_bCont)
	{
		if (m_pDlgParent)m_pDlgParent->UpdateData(true);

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

	if (m_pDev->StartStylusPno(m_pDlgParent->m_hWnd))
	{
		m_bStyPno = TRUE;
	} else
	{
		m_bStyPno = FALSE;
	}
	AddResultMsg(_T("StartStylusPno"));

	if (m_pDlgParent)m_pDlgParent->UpdateData(FALSE);
}

VOID CUsbComPhFastRak06PortCtl::StopStyPno(VOID)
{
	CString msg;

	m_timeStop = CTime::GetCurrentTime();

	if (m_pDev->StopStylusPno())
	{
		m_bStyPno = FALSE;
	}
	AddResultMsg(_T("StopStylusPno"));
	if (m_pDlgParent)m_pDlgParent->UpdateData(FALSE);

	//UpdateData(FALSE);
}

VOID
CUsbComPhFastRak06PortCtl::ClearStyMode(VOID)
{
	m_pDev->SetSStylusMode(-1, PI_STYMODE_MOUSE);
	AddResultMsg(_T("SetSStylusMode -1 PI_STYMODE_MOUSE"));
}

VOID CUsbComPhFastRak06PortCtl::ToggleCapture(VOID)
{

	if (m_bCapture)
	{
		StartCapture(m_nDurationSec);
	} else
	{
		StopCapture();
	}
	CString s;
	s.Format(_T("ToggleCapture:%d"), m_bCapture);
	AddMsg(s);//	AddResultMsg(s);
	if (m_pDlgParent)m_pDlgParent->UpdateData(FALSE);
	//UpdateData(false);
}

VOID CUsbComPhFastRak06PortCtl::StartCapture(int nDurationSec)
{
	ASSERT(m_pDlgParent);
	m_nDurationSec = nDurationSec;

	m_pDev->SetPnoBuffer(m_pPhUsbBuf, BUFFER_SIZE);
	m_pDev->ResetHostFrameCount();
	m_pDev->ResetFrameCount();
	AddResultMsg(_T("ResetFrameCount"));
	m_pDev->ResetTimeStamp();
	AddResultMsg(_T("ResetTimeStamp"));

	if (m_pDev->StartContPno(m_pDlgParent->m_hWnd))
	{
		m_bCapture = TRUE;
	}
	AddResultMsg(_T("Start Capture...\n"));
}

VOID CUsbComPhFastRak06PortCtl::StopCapture(VOID)
{
	CString msg;

	m_timeStop = CTime::GetCurrentTime();

	StopCaptureTimer();

	m_pDev->StopContPno();

	AddResultMsg(_T("Stop Capture..."));
}



VOID
CUsbComPhFastRak06PortCtl::StartCaptureTimer(VOID)
{
	ASSERT(m_pDlgParent);

	CString msg;
	// only enough buffer to record 5 minutes.
	// to alter this, change BUFFER_SIZE definition
	//UINT seconds = m_nDurationSec;// *(m_bSec ? 1 : 60);
	if (m_nDurationSec > TEST_RECORD_MINUTES * 60)
	{
		msg.Format(_T("!!!! NOT ENOUGH BUFFER TO RECORD %d seconds:\r\n\tg_pPhUsbBuf[BUFFER_SIZE=%d] holds at most %d seconds, %d sensors, framesize %d bytes at %d frames per second\r\n"),
			m_nDurationSec, BUFFER_SIZE, TEST_RECORD_MINUTES * 60, TEST_SENSOR_COUNT, TEST_FRAME_SIZE, TEST_UPDATE_RATE_PER_SEC);
		AddMsg(msg);
		AfxMessageBox(msg);
		m_nDurationSec = TEST_RECORD_MINUTES * 60;
	} else if (m_nDurationSec < 1) {
		m_nDurationSec = 1;
	}

	UINT uElapseMs = m_nDurationSec * 1000;//milliseconds;
	if (uElapseMs < USER_TIMER_MINIMUM)uElapseMs = USER_TIMER_MINIMUM;
	if (uElapseMs > USER_TIMER_MAXIMUM) uElapseMs = USER_TIMER_MAXIMUM;

	m_uIDTimer = ::SetTimer(m_pDlgParent->m_hWnd, PH_USBCOM_TIMEID_EVENT, uElapseMs, 0);

	msg.Format(_T("CDlgPolhemusConnectBsc::StartCaptureTimer %d seconds: m_uIDTimer = 0x%x\r\n"),
		m_nDurationSec, m_uIDTimer);
	AddMsg(msg);

	if (0 == m_uIDTimer)
	{
		StopCont();
		msg.Format(_T("Timer error!\r\n"));
		AddMsg(msg);
		errorMsg(_T("timer"));
	}
}

VOID
CUsbComPhFastRak06PortCtl::StopCaptureTimer(VOID)
{
	ASSERT(m_pDlgParent);
	if (m_uIDTimer)
	{
		CString msg;
		if (!(::KillTimer(m_pDlgParent->m_hWnd, m_uIDTimer)))
		{
			msg.Format(_T("KillTimer error!\r\n"));
			AddMsg(msg);
		} else
		{
			msg.Format(_T("Timer %x stopped\r\n"), m_uIDTimer);
			AddMsg(msg);
		}
	}
}


int CUsbComPhFastRak06PortCtl::onRawDataReady(WPARAM wP, LPARAM lP)
{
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
			m_pFirstUsbCapFrm = (PBYTE)lP;
			m_uFirstUsbCapFrmSize = (DWORD)wP;
			AddMsg(CString("First Captured Frame:\r\n"));

			startParsePnoBuf((PBYTE)lP, (DWORD)wP, false);
		} else if ((m_dwContFrameCount % 10) == 0)
		{
			m_csFCount.Format(_T("%d"), m_dwContFrameCount);

			CTime currTime = CTime::GetCurrentTime();
			CTimeSpan  ts = currTime - m_timeStart;
			m_csElapsed = ts.Format("%M:%S");
			AddMsg(_T("Capture") + m_csElapsed + _T("\n"));
			if(m_pDlgParent) m_pDlgParent->UpdateData(FALSE);

		}
		return 0;
	}

	if (((PBYTE)lP == m_pPhUsbBuf) && (m_dwContFrameCount > 1))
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
		startParsePnoBuf((PBYTE)lP, (DWORD)wP, false);

		//TRACE("CDlgPolhemusConnectBsc::OnRawDataReady parsing frame %d, dwSize = %d, pBuf = %x\r\n", m_dwContFrameCount, wP, lP);
		//TRACE("CDlgPolhemusConnectBsc::OnRawDataReady parsing %dth frame %d\r\n", m_dwContFrameCount, (m_dwContFrameCount % 3));
		m_csFCount.Format(_T("%d"), m_dwContFrameCount);
		//CString s = m_csFCount;
		//AddMsg(s);
		updateData(FALSE);
	}


	return 0;
}

int CUsbComPhFastRak06PortCtl::onDataStarted(WPARAM wP, LPARAM lP)
{

	//TRACE0("CDlgPolhemusConnectBsc::OnDataStarted\n");
	CString     msg;
	msg.Format(_T("onDataStarted\r\n"));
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

	//EnableButtons();

	updateData(false);//	UpdateData(FALSE);

	return 0;
}

int CUsbComPhFastRak06PortCtl::onDataStopped(WPARAM wP, LPARAM lP)
{

	//TRACE0("CDlgPolhemusConnectBsc::OnDataStopped\n");
	CString     msg;

	CTimeSpan  ts = m_timeStop - m_timeStart;
	CString    s = ts.Format("%M:%S");
	msg.Format(_T("OnDataStopped: time elapsed %s,  %d frames collected, %d bytes, %d frames dropped, %d frames displayed\r\n"),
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
		startParsePnoBuf(pLast, dwSizeLast, false);

		if (!(m_pDev->LastHostFrameCount(m_dwContFrameCount)))
		{
			AddMsg(CString(_T("Error reading LastHostFrameCount\r\n")));
		}
		m_csFCount.Format(_T("%d"), dwLastHostFC);


		if (m_pFirstUsbCapFrm)
		{
			PLIBPATCAP_FRAME pFirstCap = (PLIBPATCAP_FRAME)m_pFirstUsbCapFrm;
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

		startParsePnoBuf(m_pPhUsbBuf, m_dwContSize, false);
	}

	if (m_bStyPno)
	{
		ClearStyMode();
	}

	m_bCont = FALSE;
	m_bStyPno = FALSE;
	m_bCapture = FALSE;

	//EnableButtons();

	updateData(FALSE);

	return 0;

}

int CUsbComPhFastRak06PortCtl::onDataError(WPARAM wP, LPARAM lP)
{
	CString     msg;
	msg.Format(_T("onDataError received: %s\r\n"),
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

int CUsbComPhFastRak06PortCtl::onDataWarning(WPARAM wP, LPARAM lP)
{
	CString     msg;
	msg.Format(_T("onDataWarning received: %s\r\n"),
		m_pDev->ResultStr((ePiErrCode)wP, (ePiDevError)lP));
	AddMsg(msg);

	return 0;
}


int CUsbComPhFastRak06PortCtl::readOnePnoBuf() //CLxyzRxyz& poq, CPhRxxFloatSet& rxxFloatSet, CString& sData)
{
	if (m_dwStationMap == 0)
	{
		m_pDev->GetStationMap(m_dwStationMap);
		TRACE(_T("GetStationMap \n"));
		TRACE(_T("ActiveStationMap: %#x\r\n"), m_dwStationMap);
	}

	//m_pDev->ReadSinglePno( m_hWnd );
	//poq.zeroPt();
	//rxxFloatSet.zeroPts();
	//sData.Empty();

	PBYTE pBuf = 0;
	DWORD dwSize = 0;
	if (m_pDev->ReadSinglePnoBuf(pBuf, dwSize))
	{
		return startParsePnoBuf(pBuf, dwSize, true);// poq, rxxFloatSet, sData);
		TRACE(_T("ReadSinglePno ok \r\n"));
	}

	TRACE(_T("ReadSinglePno failed \r\n"));

	return true;
	//{
	//	CString	msg;
	//	CString tmp;
	//	INT		nItemCount = m_pdiMDat.NumItems();
	//	DWORD	i = 0, s = 0;
	//	while (i < dwSize)
	//	{
	//		BYTE ucSensor = pBuf[i + 2];

	//		// skip rest of header
	//		i += 8;

	//		FLOAT x, y, z;
	//		FLOAT az, el, ro, q4 = 0;
	//		DWORD fc = 0;
	//		DWORD ts = 0;
	//		DWORD digio = 0;
	//		CHAR  ch1, ch2;

	//		msg.Empty();
	//		tmp.Format(_T("Sensor %d|  "), ucSensor);
	//		msg += tmp;
	//		switch (s) {
	//		case 0:
	//			rxxFloatSet.m_Rstylus.m_nRxID = ucSensor;
	//			break;
	//		case 1:
	//			rxxFloatSet.m_Rfixed.m_nRxID = ucSensor;
	//			break;
	//		}


	//		BOOL bCRLFinOL = FALSE;

	//		for (INT j = 0; j < nItemCount; j++)
	//		{
	//			switch (m_pdiMDat.ItemAt(j))
	//			{
	//			case PDI_MODATA_TIMESTAMP:
	//				ts = *((DWORD*)&pBuf[i]);
	//				i += sizeof(DWORD);

	//				tmp.Format(_T("% 10d mSec|  "), ts);
	//				msg += tmp;

	//				break;

	//			case PDI_MODATA_POS:
	//				x = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				y = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				z = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);

	//				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);	//x, y, z Cartesion pos coords
	//				msg += tmp;
	//				////by jing
	//				//poq.m_fLX = x;
	//				//poq.m_fLY = y;
	//				//poq.m_fLZ = z;
	//				//poq.m_bSetPos = true;
	//				switch (s) {
	//				case 0:
	//					rxxFloatSet.m_Rstylus.m_fLX = x;
	//					rxxFloatSet.m_Rstylus.m_fLY = y;
	//					rxxFloatSet.m_Rstylus.m_fLZ = z;
	//					break;
	//				case 1:
	//					rxxFloatSet.m_Rfixed.m_fLX = x;
	//					rxxFloatSet.m_Rfixed.m_fLY = y;
	//					rxxFloatSet.m_Rfixed.m_fLZ = z;
	//					break;
	//				}
	//				break;
	//			case PDI_MODATA_ORI:
	//				az = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				el = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				ro = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);

	//				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);	 //az, el, ro Euler ori angles
	//				msg += tmp;
	//				//by jing
	//				//poq.m_fRX = az;
	//				//poq.m_fRY = el;
	//				//poq.m_fRZ = ro;
	//				//poq.m_bSetOrn = true;
	//				switch (s) {
	//				case 0:
	//					rxxFloatSet.m_Rstylus.m_fA = az;
	//					rxxFloatSet.m_Rstylus.m_fE = el;
	//					rxxFloatSet.m_Rstylus.m_fR = ro;
	//					break;
	//				case 1:
	//					rxxFloatSet.m_Rfixed.m_fA = az;
	//					rxxFloatSet.m_Rfixed.m_fE = el;
	//					rxxFloatSet.m_Rfixed.m_fR = ro;
	//					break;
	//				}
	//				break;
	//			case PDI_MODATA_QTRN:
	//				az = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				el = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				ro = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				q4 = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);

	//				tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);	//Orientation Quaternion
	//				msg += tmp;
	//				////by jing
	//				//poq.m_fAz = az;
	//				//poq.m_fEl = el;
	//				//poq.m_fRo = ro;
	//				//poq.m_fQ4 = q4;
	//				//poq.m_bSetQua = true;

	//				break;

	//			case PDI_MODATA_DIRCOS:
	//				for (int n = 0; n < 3; n++)
	//				{
	//					FLOAT f1, f2, f3;
	//					f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
	//					f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
	//					f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);

	//					tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3); //Direction Cosine Matrix
	//					msg += tmp;

	//					//poq.m_fDcx[n] = f1;
	//					//poq.m_fDcy[n] = f2;
	//					//poq.m_fDcz[n] = f3;

	//				}
	//				break;


	//			case PDI_MODATA_FRAMECOUNT:
	//				fc = *((DWORD*)&pBuf[i]);
	//				i += sizeof(DWORD);

	//				tmp.Format(_T("%05d|  "), fc);
	//				msg += tmp;

	//				break;
	//			case PDI_MODATA_DIGIO:
	//				digio = *((DWORD*)&pBuf[i]);
	//				i += sizeof(DWORD);

	//				tmp.Format(_T("0x%08x|  "), digio);
	//				msg += tmp;
	//				break;

	//			case PDI_MODATA_CRLF:

	//				ch1 = *((CHAR*)&pBuf[i]);
	//				i += sizeof(CHAR);
	//				ch2 = *((CHAR*)&pBuf[i]);
	//				i += sizeof(CHAR);

	//				tmp.Format(_T("%c%c"), ch1, ch2);
	//				msg += tmp;
	//				bCRLFinOL = TRUE;
	//				break;

	//			default:
	//				break;
	//			}
	//		}

	//		s++;
	//		if (!bCRLFinOL)
	//			msg += _T("\r\n");

	//		sData += msg;
	//		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
	//		TRACE(msg);
	//	}
	//	m_dwFramesDisplayed++;

	//	if (s >= 2) {
	//		//read all the position and oreintation;
	//		poq.m_fLX = rxxFloatSet.m_Rstylus.m_fLX - rxxFloatSet.m_Rfixed.m_fLX;
	//		poq.m_fLY = rxxFloatSet.m_Rstylus.m_fLY - rxxFloatSet.m_Rfixed.m_fLY;
	//		poq.m_fLZ = rxxFloatSet.m_Rstylus.m_fLZ - rxxFloatSet.m_Rfixed.m_fLZ;
	//		poq.m_fRX = rxxFloatSet.m_Rstylus.m_fA;//Azimuth
	//		poq.m_fRY = rxxFloatSet.m_Rstylus.m_fE;//Elevation
	//		poq.m_fRZ = rxxFloatSet.m_Rstylus.m_fR;//Roll
	//		poq.m_nMark = true;
	//		return true;// TRACE(_T("ReadSinglePno \r\n"));
	//	}
	//}
}

int CUsbComPhFastRak06PortCtl::readLastPnoBuf() //CLxyzRxyz& poq, CPhRxxFloatSet& rxxFloatSet, CString& sData)
{
	//if (m_dwStationMap == 0)
	//{
	//	m_pDev->GetStationMap(m_dwStationMap);
	//	TRACE(_T("GetStationMap \n"));
	//	TRACE(_T("ActiveStationMap: %#x\r\n"), m_dwStationMap);
	//}

	//m_pDev->ReadSinglePno( m_hWnd );
	//poq.zeroPt();
	//rxxFloatSet.zeroPts();
	//sData.Empty();

	PBYTE pBuf = 0;
	DWORD dwSize = 0;
	if (m_pDev->LastPnoPtr(pBuf, dwSize))
	{
		return startParsePnoBuf(pBuf, dwSize, true);// , poq, rxxFloatSet, sData);
		TRACE(_T("ReadLastPno ok \r\n"));

	}
	TRACE(_T("ReadLastPno failed \r\n"));

	return false;
	//{
	//	CString	msg;
	//	CString tmp;
	//	INT		nItemCount = m_pdiMDat.NumItems();
	//	DWORD	i = 0, s = 0;
	//	while (i < dwSize)
	//	{
	//		BYTE ucSensor = pBuf[i + 2];

	//		// skip rest of header
	//		i += 8;

	//		FLOAT x, y, z;
	//		FLOAT az, el, ro, q4 = 0;
	//		DWORD fc = 0;
	//		DWORD ts = 0;
	//		DWORD digio = 0;
	//		CHAR  ch1, ch2;

	//		msg.Empty();
	//		tmp.Format(_T("Sensor %d|  "), ucSensor);
	//		msg += tmp;
	//		switch (s) {
	//		case 0:
	//			rxxFloatSet.m_Rstylus.m_nRxID = ucSensor;
	//			break;
	//		case 1:
	//			rxxFloatSet.m_Rfixed.m_nRxID = ucSensor;
	//			break;
	//		}


	//		BOOL bCRLFinOL = FALSE;

	//		for (INT j = 0; j < nItemCount; j++)
	//		{
	//			switch (m_pdiMDat.ItemAt(j))
	//			{
	//			case PDI_MODATA_TIMESTAMP:
	//				ts = *((DWORD*)&pBuf[i]);
	//				i += sizeof(DWORD);

	//				tmp.Format(_T("% 10d mSec|  "), ts);
	//				msg += tmp;

	//				break;

	//			case PDI_MODATA_POS:
	//				x = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				y = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				z = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);

	//				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);	//x, y, z Cartesion pos coords
	//				msg += tmp;
	//				////by jing
	//				//poq.m_fLX = x;
	//				//poq.m_fLY = y;
	//				//poq.m_fLZ = z;
	//				//poq.m_bSetPos = true;
	//				switch (s) {
	//				case 0:
	//					rxxFloatSet.m_Rstylus.m_fLX = x;
	//					rxxFloatSet.m_Rstylus.m_fLY = y;
	//					rxxFloatSet.m_Rstylus.m_fLZ = z;
	//					break;
	//				case 1:
	//					rxxFloatSet.m_Rfixed.m_fLX = x;
	//					rxxFloatSet.m_Rfixed.m_fLY = y;
	//					rxxFloatSet.m_Rfixed.m_fLZ = z;
	//					break;
	//				}
	//				break;
	//			case PDI_MODATA_ORI:
	//				az = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				el = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				ro = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);

	//				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);	 //az, el, ro Euler ori angles
	//				msg += tmp;
	//				//by jing
	//				//poq.m_fRX = az;
	//				//poq.m_fRY = el;
	//				//poq.m_fRZ = ro;
	//				//poq.m_bSetOrn = true;
	//				switch (s) {
	//				case 0:
	//					rxxFloatSet.m_Rstylus.m_fA = az;
	//					rxxFloatSet.m_Rstylus.m_fE = el;
	//					rxxFloatSet.m_Rstylus.m_fR = ro;
	//					break;
	//				case 1:
	//					rxxFloatSet.m_Rfixed.m_fA = az;
	//					rxxFloatSet.m_Rfixed.m_fE = el;
	//					rxxFloatSet.m_Rfixed.m_fR = ro;
	//					break;
	//				}
	//				break;
	//			case PDI_MODATA_QTRN:
	//				az = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				el = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				ro = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);
	//				q4 = *((PFLOAT)&pBuf[i]);
	//				i += sizeof(FLOAT);

	//				tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);	//Orientation Quaternion
	//				msg += tmp;
	//				////by jing
	//				//poq.m_fAz = az;
	//				//poq.m_fEl = el;
	//				//poq.m_fRo = ro;
	//				//poq.m_fQ4 = q4;
	//				//poq.m_bSetQua = true;

	//				break;

	//			case PDI_MODATA_DIRCOS:
	//				for (int n = 0; n < 3; n++)
	//				{
	//					FLOAT f1, f2, f3;
	//					f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
	//					f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
	//					f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);

	//					tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3); //Direction Cosine Matrix
	//					msg += tmp;

	//					//poq.m_fDcx[n] = f1;
	//					//poq.m_fDcy[n] = f2;
	//					//poq.m_fDcz[n] = f3;

	//				}
	//				break;


	//			case PDI_MODATA_FRAMECOUNT:
	//				fc = *((DWORD*)&pBuf[i]);
	//				i += sizeof(DWORD);

	//				tmp.Format(_T("%05d|  "), fc);
	//				msg += tmp;

	//				break;
	//			case PDI_MODATA_DIGIO:
	//				digio = *((DWORD*)&pBuf[i]);
	//				i += sizeof(DWORD);

	//				tmp.Format(_T("0x%08x|  "), digio);
	//				msg += tmp;
	//				break;

	//			case PDI_MODATA_CRLF:

	//				ch1 = *((CHAR*)&pBuf[i]);
	//				i += sizeof(CHAR);
	//				ch2 = *((CHAR*)&pBuf[i]);
	//				i += sizeof(CHAR);

	//				tmp.Format(_T("%c%c"), ch1, ch2);
	//				msg += tmp;
	//				bCRLFinOL = TRUE;
	//				break;

	//			default:
	//				break;
	//			}
	//		}

	//		s++;
	//		if (!bCRLFinOL)
	//			msg += _T("\r\n");

	//		sData += msg;
	//		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
	//		TRACE(msg);
	//	}
	//	m_dwFramesDisplayed++;

	//	if (s >= 2) {
	//		//read all the position and oreintation;
	//		poq.m_fLX = rxxFloatSet.m_Rstylus.m_fLX - rxxFloatSet.m_Rfixed.m_fLX;
	//		poq.m_fLY = rxxFloatSet.m_Rstylus.m_fLY - rxxFloatSet.m_Rfixed.m_fLY;
	//		poq.m_fLZ = rxxFloatSet.m_Rstylus.m_fLZ - rxxFloatSet.m_Rfixed.m_fLZ;
	//		poq.m_fRX = rxxFloatSet.m_Rstylus.m_fA;//Azimuth
	//		poq.m_fRY = rxxFloatSet.m_Rstylus.m_fE;//Elevation
	//		poq.m_fRZ = rxxFloatSet.m_Rstylus.m_fR;//Roll
	//		poq.m_nMark = true;
	//		return true;// TRACE(_T("ReadSinglePno \r\n"));
	//	}
	//}
	//TRACE(_T("ReadSinglePno \r\n"));

	//return true;
}


int CUsbComPhFastRak06PortCtl::stopAll()
{
	this->StopCapture();
	this->StopCaptureTimer();
	this->StopCont();
	this->StopStyPno();

	return m_bCnxReady;
}
