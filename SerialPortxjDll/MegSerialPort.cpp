#include "stdafx.h"
#include <windows.h>
#include <strsafe.h>

#include "MegSerialPort.h"

#define SP_SET _T("SERIAL_PORT_SET")
#define SP_ETY _T("PORT_PARAM")

CMegSerialPort::CMegSerialPort()
	: m_bRtsCts(false)
	, m_bStopWriting(FALSE)
	, m_uDigitrackSystem(EEG_BCI_OPEN_CYTON_DAISY)
	, m_nReadWriteMode(0)
	, m_nSynchMode(0)
	, m_sMessage(_T(""))
	, m_nParityBits(0)
	, m_sLinkDeviceType(_T(""))
	, m_nLinkDeviceID(0)
	, m_nListItemID(0)
	, m_bConnected(0)
	, m_bOpenSyn(0)
{
	m_pOLEvt = NULL;
	m_pOLWrite = NULL;
	m_pOLRead = NULL;

	m_dwDesiredAccess = GENERIC_WRITE | GENERIC_READ;
	m_dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED;
	m_dwComPurgeFlag = PURGE_TXCLEAR | PURGE_RXCLEAR;

	this->m_uCommEvtWaitTime = 100;
	this->initSerialPort();
	CString s = ::AfxGetApp()->GetProfileString(SP_SET, SP_ETY, _T("COM1"));
	if ((s.GetLength() >= 4) && (s.GetLength() <= 5)) {
		m_stCurrentPortName = s;
	}
}


CMegSerialPort::~CMegSerialPort()
{
	cleanOverlpEvtReadWrite(true, true, true);

	::AfxGetApp()->WriteProfileString(SP_SET, SP_ETY, this->m_stCurrentPortName);

}

int CMegSerialPort::initSerialPort()
{
	////this function call be construct for initialization;
	////or call by reset the default value;
	this->m_hCom = INVALID_HANDLE_VALUE;
 

	this->m_stCurrentPortName. Format(_T("\\\\.\\COM%u"), 1);  
	////
	//init DCB;
	ZeroMemory(&this->m_dcb, sizeof(this->m_dcb));
	this->m_dcb.DCBlength = sizeof(DCB);

	this->m_dcb.BaudRate = CBR_9600;
	this->m_dcb.ByteSize = 8;
	this->m_dcb.Parity = NOPARITY;
	this->m_dcb.StopBits = ONESTOPBIT;
	this->m_dcb.fBinary = true; //false does not work in win32;
	this->m_dcb.fDtrControl = DTR_CONTROL_ENABLE;
	this->m_dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;

	//com timeout;
	m_comTimeOuts.ReadIntervalTimeout = 1000;////Set read timeout to BAUDRATE( ? ) ;
	m_comTimeOuts.ReadTotalTimeoutMultiplier = 500;
	m_comTimeOuts.ReadTotalTimeoutConstant = 5000;  
	m_comTimeOuts.WriteTotalTimeoutMultiplier = 500; // Set write timeout;
	m_comTimeOuts.WriteTotalTimeoutConstant = 2000;

	this->m_dwComErr = 0;
	this->m_dwEvtMask = EV_BREAK | EV_CTS | EV_DSR | EV_ERR | EV_RING | EV_RLSD | EV_RXCHAR | EV_RXFLAG | EV_TXEMPTY;
	this->m_dwEvtWait = 0;
	this->m_dwModemStat = 0;

	this->m_dwReadBuff = COM_BUFSZ_READ_DEFAULT;
	this->m_dwWriteBuff = COM_BUFSZ_WRIT_DEFAULT;
	this->m_dwEvtWaitLast = EV_EVENT2;
	return true;
}

int CMegSerialPort::purgeComDefORW()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::PurgeComm(m_hCom, m_dwComPurgeFlag);// PURGE_RXABORT | PURGE_RXCLEAR | PURGE_TXABORT | PURGE_TXCLEAR);
	if (!pc) {
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	} else {
		m_dwComPurgeFlagUsed = m_dwComPurgeFlag;
	}
	//TRACE(_T("Purge serial port ok \n"));

	return true;
}

int CMegSerialPort::purgeAll()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::PurgeComm(m_hCom, PURGE_RXABORT | PURGE_RXCLEAR | PURGE_TXABORT | PURGE_TXCLEAR);
	if (!pc) {
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	} else {
		m_dwComPurgeFlagUsed = PURGE_RXABORT | PURGE_RXCLEAR | PURGE_TXABORT | PURGE_TXCLEAR;
	}
	//TRACE(_T("Purge serial port ok \n"));

	return true;
}

int CMegSerialPort::purgeRead()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::PurgeComm(m_hCom, PURGE_RXABORT | PURGE_RXCLEAR);
	if (!pc) {
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	} else {
		m_dwComPurgeFlagUsed = PURGE_RXABORT | PURGE_RXCLEAR;
	}
	//TRACE(_T("Purge serial port ok \n"));

	return true;
}
int CMegSerialPort::purgeWrite()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::PurgeComm(m_hCom, PURGE_TXABORT | PURGE_TXCLEAR);
	if (!pc) {
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	} else {
		m_dwComPurgeFlagUsed = PURGE_TXABORT | PURGE_TXCLEAR;
	}
	//TRACE(_T("Purge serial port ok \n"));

	return true;
}

int CMegSerialPort::abortRead()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::PurgeComm(m_hCom, PURGE_RXABORT);

	if (!pc) {
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		TRACE(temp);
		//::AfxMessageBox(temp);
		return false;
	} else {
		m_dwComPurgeFlagUsed = PURGE_RXABORT ;
	}
	TRACE(_T("Purge serial port ok \n"));
	//this->m_bIsReading = false;

	return true;
}

int CMegSerialPort::abortWrite()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::PurgeComm(m_hCom, PURGE_TXABORT);

	if (!pc) {
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		TRACE(temp);
		//::AfxMessageBox(temp);
		return false;
	} else {
		m_dwComPurgeFlagUsed = PURGE_TXABORT;
	}
	TRACE(_T("Purge serial port ok \n"));
	//this->m_bIsReading = false;

	return true;
}

int CMegSerialPort::clearBufRead()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::PurgeComm(m_hCom, PURGE_RXCLEAR);

	if (!pc) {
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		TRACE(temp);
		//::AfxMessageBox(temp);
		return false;
	} else {
		m_dwComPurgeFlagUsed = PURGE_RXCLEAR;

	}
	TRACE(_T("Purge serial port ok \n"));
	//this->m_bIsReading = false;

	return true;
}

int CMegSerialPort::clearBufWrite()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::PurgeComm(m_hCom, PURGE_TXCLEAR);

	if (!pc) {
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		TRACE(temp);
		//::AfxMessageBox(temp);
		return false;
	} else {
		m_dwComPurgeFlagUsed = PURGE_TXCLEAR;

	}
	TRACE(_T("Purge serial port ok \n"));
	//this->m_bIsReading = false;

	return true;
}

int CMegSerialPort::clearBuf()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::PurgeComm(m_hCom, PURGE_TXCLEAR | PURGE_RXCLEAR);

	if (!pc) {
		getLastErrorAsString(true);
		return false;
	} else {
		m_dwComPurgeFlagUsed = PURGE_TXCLEAR | PURGE_RXCLEAR;
		TRACE(_T("Purge serial port ok \n"));
	}

	return true;
}

CString CMegSerialPort::getLastError() const
{
	return this->m_sErrorLast;
}

int CMegSerialPort::flushSyn()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::FlushFileBuffers(m_hCom);
	if (!pc) {
		CString temp;
		temp.Format(_T("Flush port buffers error:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}
	//TRACE(_T("Purge serial port ok \n"));

	return true;

}

int CMegSerialPort::flushSend()
{
	if (m_hCom == INVALID_HANDLE_VALUE) return false;

	//1. Flush synchronically without return before complete
	BOOL pc = ::FlushFileBuffers(m_hCom);
	if (!pc) {
		CString temp;
		temp.Format(_T("Flush port buffers error:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}
	//TRACE(_T("Purge serial port ok \n"));

	//2. purge to ensure sent out;
	pc = ::PurgeComm(m_hCom, PURGE_TXABORT | PURGE_TXCLEAR);
	if (!pc) {
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	} else {
		m_dwComPurgeFlagUsed = PURGE_TXABORT | PURGE_TXCLEAR;
	}

	return true;

}


int CMegSerialPort::suspend(void)
{
	if (m_hCom == INVALID_HANDLE_VALUE) {
		return COMM_NOT_INITIALIZED;
	}

	if (!SetCommBreak(m_hCom)) {
		return COMM_ERROR_SETBREAK;
	}
 
	return COMM_OK;
}

int CMegSerialPort::resume(void)
{
	if (m_hCom == INVALID_HANDLE_VALUE) {
		return COMM_NOT_INITIALIZED;
	}
 
	if (!ClearCommBreak(m_hCom)) {
		return COMM_ERROR_CLEARBREAK;
	}

	return COMM_OK;
}

int CMegSerialPort::serialBreak(void)
{
	if (m_hCom == INVALID_HANDLE_VALUE) {
		return COMM_NOT_INITIALIZED;
	}

	if (!SetCommBreak(m_hCom)) {
		return COMM_ERROR_SETBREAK;
	}

	Sleep(m_ulSerBreakDelay);

	if (!ClearCommBreak(m_hCom)) {
		return COMM_ERROR_CLEARBREAK;
	}

	return COMM_OK;
}

int CMegSerialPort::clearReadErr()
{

	if (!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)) {
		TRACE(_T("clearReadErr err:%d\n"), ::GetLastError());
		return false;
	}

	return true;

}

int CMegSerialPort::getReadInQueSize()
{


	if (!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)) {
		TRACE(_T("getReadInQueSize err:%d\n"), ::GetLastError());
		return false;
	}
	/*
	// only try to read number of bytes in queue
	this->m_dwReadSizeTotal = this->m_comStat.cbInQue;
	//TRACE(_T("Read in queue:%d\n"), m_dwReadSizeTotal);
	*/
	return this->m_comStat.cbInQue;

}
//int CMegSerialPort::setSerialPortHandle(const HANDLE hCom)
//{
//	if (!this->closeComDefORW()) {
//		return false;
//	}
//
//	this->m_hCom = hCom;
//	if (m_hCom == INVALID_HANDLE_VALUE) {
//		TRACE(_T("m_hCom is INVALID_HANDLE_VALUE \n"));
//		return false;
//	}
//
//	return true;
//}


int CMegSerialPort::accessFlag2ioMode()
{
	if ((m_dwDesiredAccess & GENERIC_READ) && (m_dwDesiredAccess& GENERIC_WRITE)) {
		m_nReadWriteMode = ComReadWrite;
	} else if (m_dwDesiredAccess & GENERIC_READ) {
		m_nReadWriteMode = ComReadOnly;
	} else if (m_dwDesiredAccess & GENERIC_WRITE) {
		m_nReadWriteMode = ComWriteOnly;
	} else {
		m_nReadWriteMode = COM_IO_NONE;
		return false;
	}
	return true;
}


int CMegSerialPort::attributeFlag2synchMode()
{
	if (m_dwFlagsAndAttributes & FILE_FLAG_OVERLAPPED) {
		m_nSynchMode = COM_ASYNCH_OVLP;
		m_bOpenSyn = false;
	} else {
		m_nSynchMode = COM_SYNCH_BLOCK;
		m_bOpenSyn = false;
 	}
	return true;
}


int CMegSerialPort::getErrorMsg(LPTSTR lpszFunction, BOOL bShowMsg)
{
	// Retrieve the system error message for the last-error code

	LPVOID lpMsgBuf;
	LPVOID lpDisplayBuf;
	DWORD dw = GetLastError();

	FormatMessage(
		FORMAT_MESSAGE_ALLOCATE_BUFFER |
		FORMAT_MESSAGE_FROM_SYSTEM |
		FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL,
		dw,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&lpMsgBuf,
		0, NULL);

	// Display the error message and exit the process

	lpDisplayBuf = (LPVOID)LocalAlloc(LMEM_ZEROINIT,
									  (lstrlen((LPCTSTR)lpMsgBuf) + lstrlen((LPCTSTR)lpszFunction) + 40) * sizeof(TCHAR));
	StringCchPrintf((LPTSTR)lpDisplayBuf,
					LocalSize(lpDisplayBuf) / sizeof(TCHAR),
					TEXT("%s failed with error %d: %s"),
					lpszFunction, dw, lpMsgBuf);
	if (bShowMsg) {
		MessageBox(NULL, (LPCTSTR)lpDisplayBuf, TEXT("Error"), MB_OK);
	} else {
		m_sErrorLast += CString((LPCTSTR)lpDisplayBuf);

		CString s((LPCTSTR)lpDisplayBuf);
		TRACE(s + "\n");
	}

	LocalFree(lpMsgBuf);
	LocalFree(lpDisplayBuf);
	return true;
//	ExitProcess(dw);
}


CString CMegSerialPort::getErrorMsg4OpenPort(DWORD dwError, int bGetError)
{
	if (bGetError) {
		dwError = GetLastError();
	}
	//Check to see if the error was because some other app had the port open or a general failure
	switch (dwError) {
		case ERROR_ACCESS_DENIED:
			m_sErrorLast = "Open serial port: Access denied";
			break;
		case ERROR_GEN_FAILURE:
			m_sErrorLast = "Open serial port: general failure";
			break;
		case  ERROR_SHARING_VIOLATION:
			m_sErrorLast = "Open serial port: Sharing violation";
			break;
		case ERROR_SEM_TIMEOUT:
			m_sErrorLast = "Open serial port: Sem timeout";
			break;
		default:
			m_sErrorLast = ("Open serial port: unknown error or failure\n");
	}

	return m_sErrorLast;
}


int CMegSerialPort::cleanOverlpEvtReadWrite(int bEvt, int bRead, int bWrite)
{
	if (bEvt) {
		if (m_pOLEvt) {
			delete m_pOLEvt;
			m_pOLEvt = NULL;
		}
	}
	if (bRead) {
		if (m_pOLWrite) {
			delete m_pOLWrite;
			m_pOLWrite = NULL;
		}
	}

	if (bWrite) {
		if (m_pOLRead) {
			delete m_pOLRead;
			m_pOLRead = NULL;
		}
	}

	return true;
}


CString CMegSerialPort::GetErrorMessage(DWORD dwErrorCode)
{
 
	wchar_t buf[256];
	FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				   NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
				   buf, (sizeof(buf) / sizeof(wchar_t)), NULL);

	return CString(buf);
//											 
//#include <Windows.h>
//#include <system_error>
//#include <memory>
//#include <string>
//	typedef std::basic_string<TCHAR> String;
//
//	LPTSTR psz{ nullptr };
//	const DWORD cchMsg = FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM
//									   | FORMAT_MESSAGE_IGNORE_INSERTS
//									   | FORMAT_MESSAGE_ALLOCATE_BUFFER,
//									   NULL, // (not used with FORMAT_MESSAGE_FROM_SYSTEM)
//									   dwErrorCode,
//									   MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
//									   reinterpret_cast<LPTSTR>(&psz),
//									   0,
//									   NULL);
//	if (cchMsg > 0) {
//		// Assign buffer to smart pointer with custom deleter so that memory gets released
//		// in case String's c'tor throws an exception.
//		auto deleter = [](void* p) { ::LocalFree(p); };
//		std::unique_ptr<TCHAR, decltype(deleter)> ptrBuffer(psz, deleter);
//		return String(ptrBuffer.get(), cchMsg);
//	} else {
//		auto error_code{ ::GetLastError() };
//		throw std::system_error(error_code, std::system_category(), "Failed to retrieve error message string.");
//	}
}


CString CMegSerialPort::getLastErrorAsString(int nTrace)
{
	//Get the error message, if any.
	DWORD errorMessageID = ::GetLastError();
	if (errorMessageID == 0)
		return CString(); //No error message has been recorded

	wchar_t buf[MAX_PATH] = { 0 };
	FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM |
				   FORMAT_MESSAGE_IGNORE_INSERTS,
				   NULL,
				   GetLastError(),
				   MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
				   buf,
				   (sizeof(buf) / sizeof(wchar_t)),
				   NULL);

	m_sErrorLast= CString(buf);
	if (nTrace) {
		TRACE(m_sErrorLast);	// + "\n"
	}
	return m_sErrorLast;

	//char messageBuffer[MAX_PATH];// = nullptr;
	//size_t size = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM |
	//							 FORMAT_MESSAGE_IGNORE_INSERTS,		//  FORMAT_MESSAGE_ALLOCATE_BUFFER | 
	//							 NULL,
	//							 errorMessageID, 
	//							 MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), 
	//							 (LPSTR)&messageBuffer,
	//							 0, 
	//							 NULL);
 //  
	//CString message(messageBuffer, size);
	//m_sErrorLast = (message);// +"\n");
	//if (nTrace) {
	//	TRACE(m_sErrorLast);	// + "\n"
	//}

	////Free the buffer.
	//LocalFree(messageBuffer);




}
