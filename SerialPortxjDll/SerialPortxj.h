#pragma once

#include <winbase.h>
#include "SPReadDataSet.h" //by jing
#include "SerialPortDefinexj.h"


class  AFX_EXT_CLASS CSerialPortxj  : public CObject  //
{
public:
	CSerialPortxj();
	virtual ~CSerialPortxj();
public:
	HANDLE m_hCom; //open more than one port?
	DCB m_dcb;
	COMSTAT m_comStat;
	COMMPROP m_commProp;
	COMMTIMEOUTS m_comTimeOuts;

	BOOL m_bRtsCts;//hardware handshaking

	BOOL m_bIsReading;
	BOOL m_bStopReading;

	BOOL m_bIsWriting;
	BOOL m_bStopWriting;

	DWORD m_uDigitrackSystem;

	UINT  m_uCommEvtWaitTime;
	BOOL m_bWaitWaitEvtHandle;
	BOOL m_bWaitCommEvt;
	DWORD m_dwEvtMask;
	DWORD m_dwEvtWait;
	DWORD m_dwEvtWaitLast;

	DWORD m_dwComErr;
	DWORD m_dwModemStat;

	DWORD m_dwReadBuff;  // size of input buffer
	DWORD m_dwReadSizeCurnt;
	DWORD m_dwReadSizeTotal;
	DWORD m_dwReadWaitOLTime;

	DWORD m_dwWriteBuff; // size of output buffer
	DWORD m_dwWriteSizeCurnt;
	DWORD m_dwWriteSizeTotal;
	DWORD m_dwWriteWaitOLTime;

	unsigned long m_ulSerBreakDelay;	// delay after a serial break 
	TCHAR m_gruchInputBuffer[NDI_READ_BUFFER_SIZE];	/* input buffer */
	int		m_nIndexBuffer;	/* index of buffer */
	int		m_nNumBytes;	/* number of bytes read or sent */


	CString m_staPortName[NUM_PORTNAME];
	CString m_stCurrentPortName;
	CString m_strEvtWaitLog;
	CString m_sErrorLast;
	CString m_sEvtW;
	CString m_sReadData;
	CString m_sWriteData;


	OVERLAPPED m_OLEvt;//this event is open and close at the class construction;
	OVERLAPPED m_OLWrite;
	OVERLAPPED m_OLRead;

	CWinThread  *m_pSPReadT;
	CSPReadDataSet m_RDS;

public:
	int closeComDefORW();
	int closeComRead();
	int openComDefORW();
	int openComORW(CString portName=_T("COM1"));
	int purgeComDefORW();
	int isSerialPortOpening();
	CString getLastError() const;
	int purgeComRead();
	int clearReadErr();
	int getReadInQueSize();
	int setSerialPortHandle(const HANDLE hCom);
	int serialFlush();
	int initSerialPort();
	int serialBreak(void);
 	int openSelectCom(int nID);
};

 