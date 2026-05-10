// CPolhemusPipexj.cpp : implementation file
//

#include "pch.h"
#include "CPolhemusPipexj.h"
#include "PADK140/Inc/PDI.h"

//Assume output data list is LIBERTY/PATRIOT system default: PDI_ODATA_POS, PDI_ODATA_ORI, PDI_ODATA_CRLF
#define BUFFER_SIZE	16*(12+12+2)

CPDImdat    g_pdiMDat;
DWORD		g_dwFrameSize;

#define ESC	0x1b
 
CPolhemusPipexj::CPolhemusPipexj()
{

}

CPolhemusPipexj::~CPolhemusPipexj()
{
}



int CPolhemusPipexj::test(int argc, char* argv[])
{
	// Assume pipe is started already
	//::SetConsoleTitle(_T("PDIpipe"));

	// Also assume that data stream will be in this format:
	// Note: This means that the tracker output data list must
	//	be configured this way through some other means.
	//  This program does not control the tracker; it only 
	//  captures the formatted data off the pipe.
	// If the tracker output data is not properly configured,
	//  the DisplayFrame() function in this program will produce
	//  incorrect/unpredictable results.
	g_pdiMDat.Empty();
	g_pdiMDat.Append(PDI_MODATA_FRAMECOUNT);
	g_pdiMDat.Append(PDI_MODATA_POS);
	g_pdiMDat.Append(PDI_MODATA_ORI);
#ifndef _G4
	g_dwFrameSize = 8 + 12 + 12 + 4;
#else
	g_dwFrameSize = sizeof(G4_HUBDATA);
#endif

	DisplayExpectedFormat();

	HANDLE	hndPipe = 0;
	HANDLE	hndReadEvent = 0;

	// Try to connect to named pipe 
	hndPipe = CreateFile(				// connect to pipe         
		PDI_EXPORT_PIPE_NAME,			// pipe name 
		GENERIC_READ,					// read access only
		0,								// no sharing 
		NULL,							// no security attributes
		OPEN_EXISTING,					// open existing pipe 
		FILE_FLAG_OVERLAPPED,			// open in overlapped (asynchronous) mode               
		NULL							// no template file  
	);

	TCHAR msg[200];
	DWORD dwErr;
	// Connected?
	if (hndPipe == INVALID_HANDLE_VALUE)
	{
		dwErr = ::GetLastError();
		if (dwErr == ERROR_PIPE_BUSY)
		{
		}
		//_stprintf_s(msg, _countof(msg), _T("PDIpipe: CreateFile (pipe) %s failed: %d, %s\n"), PDI_EXPORT_PIPE_NAME, dwErr, _wcserror(dwErr));
		TRACE(_T("PDIpipe: CreateFile(pipe) % s failed : % d\n"), PDI_EXPORT_PIPE_NAME, dwErr);//	tcout << tstring(msg);
		OutputDebugString(msg);
		hndPipe = 0;
	} else if (!(hndReadEvent = CreateEvent(NULL,   // no security attributes 
		TRUE,   // manual reset event 
		FALSE,  // not signaled 
		NULL))) // no name 

	{
		dwErr = ::GetLastError();
		//_stprintf_s(msg, _countof(msg), _T("PDIpipe: CreateEvent (read) failed: %x, %s\n"), dwErr, _wcserror(dwErr));
		TRACE(_T("PDIpipe: CreateEvent (read) failed: %x, %s\n"), dwErr);// tcout << tstring(msg);
		OutputDebugString(msg);
		hndReadEvent = 0;
	} else
	{
		// Connection succeeded
		_stprintf_s(msg, _countof(msg), _T("PDIpipe: CreateFile (pipe) %s succeeded\n"), PDI_EXPORT_PIPE_NAME);
		TRACE(msg);// tcout << tstring(msg);
		OutputDebugString(msg);

		ReadPipe(hndPipe, hndReadEvent);
	}

	if (hndPipe != 0)
	{
		::CloseHandle(hndPipe);
	}
	if (hndReadEvent != 0)
	{
		CloseHandle(hndReadEvent);
	}

	//tcout << _T("\n\nPress any key to exit. ") << endl;
	//_getch();

	return 0;
}

VOID CPolhemusPipexj::ReadPipe(HANDLE hndPipe, HANDLE hndReadEvent)
{
	BOOL		bExit = FALSE;
	OVERLAPPED	ov;

	memset((PVOID)&ov, 0, sizeof(OVERLAPPED));
	ov.hEvent = hndReadEvent;

	BYTE buf[BUFFER_SIZE];
	DWORD dwSize;
	TCHAR msg[200];

	TRACE(_T("\nReady to read data from pipe\r\n"));
	TRACE(_T("\nPress ESC to stop.\r\n"));

	//tcout << _T("\nPress any key to start.\r\n");
	//_getch();
	TRACE(_T("\n Reading..\r\n\r\n"));

	do
	{
		DWORD dwReadCount = 0;
		DWORD dwErr;

		dwSize = g_dwFrameSize;

		if (!(::ReadFile(hndPipe, buf, dwSize, &dwReadCount, &ov)))
		{
			dwErr = ::GetLastError();
			if (dwErr != ERROR_IO_PENDING)
			{
				//_stprintf_s(msg, _countof(msg), _T("PDIpipe: ReadFile (pipe) failed: %x, %s\n"), dwErr, _wcserror(dwErr));
				TRACE(_T("PDIpipe: ReadFile (pipe) failed: %x, %s\n"), dwErr);// tcout << tstring(msg);
				OutputDebugString(msg);
			} else
			{
				SetLastError(NO_ERROR);
			}
		}

		BOOL bDataReady = FALSE;

		switch (::WaitForSingleObject(hndReadEvent, 500))
		{
		default:
		case WAIT_FAILED:
			break;
		case WAIT_TIMEOUT:
			OutputDebugString(_T("ReadPipe: TO\r\n"));
			if (!(::CancelIo(hndPipe)))
			{
			} else if (!(::ResetEvent(hndReadEvent)))
			{
			}
			break;
		case WAIT_OBJECT_0:
			if (!(::GetOverlappedResult(hndPipe, &ov, &dwReadCount, TRUE)))
			{
				if (::GetLastError() != ERROR_IO_INCOMPLETE)
				{
					TRACE(_T("PDIpipe: GetOverlappedResult (pipe) error: %x \n"), dwErr);// _wcserror_s(dwErr));
 					OutputDebugString(msg);
				} else
				{
					::SetLastError(NO_ERROR);
					bDataReady = TRUE;
				}
			} else
			{
				bDataReady = TRUE;
			}
			break;
		}

		if (bDataReady)
		{
#ifndef _G4
			DisplayFrame(buf, dwReadCount);
#else
			DisplayG4NativeFrame(buf, dwReadCount);
#endif
		}

	/*	if (_kbhit())
		{
			int key = _getch();
			if (key == ESC)
			{
				bExit = TRUE;
			}
		}
		*/

	} while (!bExit);
}

VOID CPolhemusPipexj::DisplayFrame(PBYTE pBuf, DWORD dwReadCount)
{

	TCHAR	szFrame[200];
	INT		nItemCount = g_pdiMDat.NumItems();
	DWORD	i = 0;

	TRACE(_T("\r\nDisplayFrame %d bytes read:"), dwReadCount);// << _T("  ") << endl;
	/*for (DWORD i=0; i< min(16, dwReadCount); i++)
	{
		sprintf( szFrame, "%x ", pBuf[i]);
		cout << string(szFrame);
	}
	cout << endl;*/

	while (i < dwReadCount)
	{
		BINHDR* pHdr = (BINHDR*)(&pBuf[i]);
		_stprintf_s(szFrame, _countof(szFrame), _T("%4x Sensor %d:  "), pHdr->preamble, pHdr->station);
		//TRACE(tstring(szFrame));

		// skip rest of header
		i += sizeof(BINHDR);

		DWORD dwData;
		PFLOAT pData;
		BOOL bCRLF = FALSE;

		for (INT j = 0; j < nItemCount; j++)
		{
			switch (g_pdiMDat.ItemAt(j))
			{
			case PDI_MODATA_POS:
			case PDI_MODATA_POS_EP:
				pData = (PFLOAT)(&pBuf[i]);
				_stprintf_s(szFrame, _countof(szFrame), _T("%+011.6f %+011.6f %+011.6f   "), pData[0], pData[1], pData[2]);
				i += sizeof(PDI3vec);
				break;

			case PDI_MODATA_ORI:
			case PDI_MODATA_ORI_EP:
				pData = (PFLOAT)(&pBuf[i]);
				_stprintf_s(szFrame, _countof(szFrame), _T("%+011.6f %+011.6f %+011.6f   "), pData[0], pData[1], pData[2]);
				i += sizeof(PDI3vec);
				break;

			case PDI_MODATA_FRAMECOUNT:
			case PDI_MODATA_TIMESTAMP:
			case PDI_MODATA_STYLUS:
			case PDI_MODATA_DISTLEV:
			case PDI_MODATA_EXTSYNC:
				dwData = *((DWORD*)&pBuf[i]);
				_stprintf_s(szFrame, _countof(szFrame), _T("%6d   "), dwData);
				i += sizeof(DWORD);
				break;

			case PDI_MODATA_DIRCOS:
				_stprintf_s(szFrame, _countof(szFrame), _T("[DIRCOS DATA HERE]   "));
				i += sizeof(PDIdircos);
				break;

			case PDI_MODATA_QTRN:
				_stprintf_s(szFrame, _countof(szFrame), _T("[QUATERNION DATA HERE]   "));
				i += sizeof(PDIqtrn);
				break;

			case PDI_MODATA_DIGIO:
				dwData = *((DWORD*)&pBuf[i]);
				_stprintf_s(szFrame, _countof(szFrame), _T("%#6x   "), dwData);
				i += sizeof(DWORD);
				break;

			case PDI_ODATA_SPACE:
				_stprintf_s(szFrame, _countof(szFrame), _T(" "));
				i += 1;
				break;

			case PDI_MODATA_CRLF:
				_stprintf_s(szFrame, _countof(szFrame), _T("\r\n"));
				i += 2;
				bCRLF = TRUE;
				break;

			default:
				break;
			}
			TRACE(szFrame);// tcout << tstring(szFrame);
		}
		//if (!bCRLF)
		//{
		//	tcout << endl;
		//}
	}
}


VOID	CPolhemusPipexj::DisplayExpectedFormat(VOID)
{
	INT		nItemCount = g_pdiMDat.NumItems();

	//tcout << _T("Expected Frame Format: ");

	for (INT j = 0; j < nItemCount; j++)
	{
		switch (g_pdiMDat.ItemAt(j))
		{
		case PDI_MODATA_POS:
		case PDI_MODATA_POS_EP:
			TRACE("POS ");
			break;

		case PDI_MODATA_ORI:
		case PDI_MODATA_ORI_EP:
			TRACE("ORI ");
			break;

		case PDI_MODATA_FRAMECOUNT:
			TRACE("FC ");
			break;

		case PDI_MODATA_TIMESTAMP:
			TRACE("TS ");
			break;

		case PDI_MODATA_STYLUS:
			TRACE("STY ");
			break;

		case PDI_MODATA_DISTLEV:
			TRACE("DIST ");
			break;

		case PDI_MODATA_EXTSYNC:
			TRACE("SYNC ");
			break;

		case PDI_MODATA_DIRCOS:
			TRACE("DIRCOS ");
			break;

		case PDI_MODATA_QTRN:
			TRACE("QTRN ");
			break;

		case PDI_MODATA_DIGIO:
			TRACE("G4 DIGIO ");
			break;

		case PDI_ODATA_SPACE:
			TRACE("SPACE ");
			break;

		case PDI_MODATA_CRLF:
			TRACE("CRLF ");
			break;

		default:
			break;
		}
	}

	//tcout << _T(" ") << g_dwFrameSize << _T(" bytes.") << endl;
}

void DisplayG4NativeFrame(PBYTE pBuf, DWORD dwSize)
{
	if ((!pBuf) || (!dwSize))
	{
	} else
	{
		DWORD i = 0;
		LPG4_HUBDATA	pHubFrame;

		TCHAR	szFrame[200];
		while (i < dwSize)
		{
			pHubFrame = (LPG4_HUBDATA)(&pBuf[i]);

			i += sizeof(G4_HUBDATA);

			UINT	nHubID = pHubFrame->nHubID;
			UINT	nFrameNum = pHubFrame->nFrameCount;
			UINT	nSensorMap = pHubFrame->dwSensorMap;
			UINT	nDigIO = pHubFrame->dwDigIO;

			UINT	nSensMask = 1;

			for (int j = 0; j < G4_MAX_SENSORS_PER_HUB; j++)
			{
				if (((nSensMask << j) & nSensorMap) != 0)
				{
					G4_SENSORDATA* pSD = &(pHubFrame->sd[j]);
					//if (m_ePNOOriUnits == E_PDI_ORI_QUATERNION)
					//{
					_stprintf_s(szFrame, _countof(szFrame), _T("%3d %3d|  %05d|  0x%04x|  % 7.3f % 7.3f % 7.3f| % 8.4f % 8.4f % 8.4f % 8.4f\r\n"),
						pHubFrame->nHubID, pSD->nSnsID,
						pHubFrame->nFrameCount, pHubFrame->dwDigIO,
						pSD->pos[0], pSD->pos[1], pSD->pos[2],
						pSD->ori[0], pSD->ori[1], pSD->ori[2], pSD->ori[3]);
					//}
					//else
					//{
				//		///sprintf(szFrame, "%+011.6f %+011.6f %+011.6f   ", pData[0], pData[1], pData[2]);
					//	sprintf(szFrame,_T("%3d %3d|  %05d|  0x%04x|  % 7.3f % 7.3f % 7.3f| % 8.3f % 8.3f % 8.3f\r\n"),
					//			pHubFrame->nHubID, pSD->nSnsID,
					//			pHubFrame->nFrameCount, pHubFrame->dwDigIO,
					//			pSD->pos[0], pSD->pos[1], pSD->pos[2],
					//			pSD->ori[0], pSD->ori[1], pSD->ori[2] );
					//}
					//tcout << tstring(szFrame) << endl;
				}
			}

		} // end while dwsize
	}
}

