#include "stdafx.h"
#include "MegSerialPort00Bsc.h"


CMegSerialPort00open::CMegSerialPort00open()
{
}


CMegSerialPort00open::~CMegSerialPort00open()
{
	this->closeComDefORW();

}



int CMegSerialPort00open::open4settings()
{
	//check condition, if opened close it;
	if (!this->closeComDefORW()) {
		::AfxMessageBox(_T("Can't close opening port"));
		return false;
	}
	if (!accessFlag2ioMode()) return false;
	attributeFlag2synchMode();

	m_hCom = CreateFile(m_stCurrentPortName,
						m_dwDesiredAccess,
						0,                    // exclusive access
						NULL,                 // no security attrs
						OPEN_EXISTING,        // must exist for com;
						m_dwFlagsAndAttributes, // non-overlapped I/O or synchronized I/O;FILE_ATTRIBUTE_NORMAL
						NULL);

	if (INVALID_HANDLE_VALUE == m_hCom) {
		CString temp;
		temp.Format(_T("Open %s err: code:%d \n"), m_stCurrentPortName, ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	} else {
		//m_dwFlagsAndAttributes = 0;
		//m_dwDesiredAccess = GENERIC_WRITE | GENERIC_READ;
		//m_nReadWriteMode = ComReadWrite;

		//m_nSynchMode = COM_SYNCH_BLOCK;

	}

	//	TRACE(_T("openComWriteOL ok\n"));
	return true;
}

int CMegSerialPort00open::openOlpRW(CString portName, BOOL bSilent)
{
	//check condition, if opened close it;
	if (!this->closeComDefORW()) {
		::AfxMessageBox(_T("Can't close opening port"));
		return false;
	}


	m_hCom = CreateFile(portName,
						GENERIC_WRITE | GENERIC_READ,
						0,                    // exclusive access
						0,//NULL,                 // no security attrs
						OPEN_EXISTING,        // must exist for com;
						FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, // non-overlapped I/O or synchronized I/O;
						NULL);

	if (INVALID_HANDLE_VALUE == m_hCom) {
		CString temp;
		temp.Format(_T("Open %s err: code:%d \n"), portName, ::GetLastError());
		::AfxMessageBox(temp);

		this->m_hCom = INVALID_HANDLE_VALUE;

		return false;
	} else {
		this->m_stCurrentPortName = portName;
		m_dwDesiredAccess = GENERIC_WRITE | GENERIC_READ;
		m_nReadWriteMode = ComReadWrite;

		m_dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED;
		m_nSynchMode = COM_ASYNCH_OVLP;
		m_bOpenSyn = false;
	}

	//	TRACE(_T("openComWriteOL ok\n"));
	return true;
	/*
	CreateFileW(
	_In_ LPCWSTR lpFileName,
	_In_ DWORD dwDesiredAccess,
	_In_ DWORD dwShareMode,
	_In_opt_ LPSECURITY_ATTRIBUTES lpSecurityAttributes,
	_In_ DWORD dwCreationDisposition,
	_In_ DWORD dwFlagsAndAttributes,
	_In_opt_ HANDLE hTemplateFile
	);

	*/
}

int CMegSerialPort00open::openOlp()
{
	//check condition, if opened close it;
	if (!this->closeComDefORW()) {
		::AfxMessageBox(_T("Can't close opening port"));
		return false;
	}


	m_hCom = CreateFile(m_stCurrentPortName,
						GENERIC_WRITE | GENERIC_READ,
						0,                    // exclusive access
						0,//NULL,                 // no security attrs
						OPEN_EXISTING,        // must exist for com;
						FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, // non-overlapped I/O or synchronized I/O;
						NULL);

	if (INVALID_HANDLE_VALUE == m_hCom) {
		CString temp;
		temp.Format(_T("Open %s \n %s\n"), m_stCurrentPortName, getLastErrorAsString(false));
		::AfxMessageBox(temp);
  
		return false;
	} else {
		m_dwDesiredAccess = GENERIC_WRITE | GENERIC_READ;
		m_nReadWriteMode = ComReadWrite;

		m_dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED;
		m_nSynchMode = COM_ASYNCH_OVLP;
		m_bOpenSyn = false;
	}

	//	TRACE(_T("openComWriteOL ok\n"));
	return true;
}


int CMegSerialPort00open::openSync()
{
	//check condition, if opened close it;
	if (!this->closeComDefORW()) {
		::AfxMessageBox(_T("Can't close opening port"));
		return false;
	}

	if (!accessFlag2ioMode())return false;
	attributeFlag2synchMode();

	m_hCom = CreateFile(m_stCurrentPortName,
						GENERIC_WRITE | GENERIC_READ,
						0,                    // exclusive access
						0,//NULL,               // no security attrs
						OPEN_EXISTING,        // must exist for com;
						FILE_ATTRIBUTE_NORMAL, // overlapped I/O or synchronized I/O;
						NULL);

	if (INVALID_HANDLE_VALUE == m_hCom) {
		CString temp;
		temp.Format(_T("Open %s err: code:%d \n"), m_stCurrentPortName, ::GetLastError());
		::AfxMessageBox(temp);

		this->m_hCom = INVALID_HANDLE_VALUE;

		return false;
	} else {
		m_dwDesiredAccess = GENERIC_WRITE | GENERIC_READ;
		m_nReadWriteMode = ComReadWrite;

		m_dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL;
		m_nSynchMode = COM_SYNCH_BLOCK;
		m_bOpenSyn = true;

	}


	//	TRACE(_T("openComWriteOL ok\n"));
	return true;
}

int CMegSerialPort00open::openSynRW(ATL::CAtlString sPort, BOOL bSilent)
{
	//check condition, if opened close it;
	if (!this->closeComDefORW()) {
		::AfxMessageBox(_T("Can't close opening port"));
		return false;
	}
	if (!accessFlag2ioMode()) return false;

	m_hCom = CreateFile(sPort,
						GENERIC_READ | GENERIC_WRITE,
						0,                    // exclusive access
						nullptr,                 // no security attrs
						OPEN_EXISTING,        // must exist for com;
						0, // non-overlapped I/O or synchronized I/O;FILE_ATTRIBUTE_NORMAL
						nullptr);
	m_stCurrentPortName = sPort;
	if (INVALID_HANDLE_VALUE == m_hCom) {
		CString temp = getLastErrorAsString(true);
		if (!bSilent){
			::AfxMessageBox(temp);
		}
 		this->m_hCom = INVALID_HANDLE_VALUE;
 		return false;
	} else {
		m_dwDesiredAccess = GENERIC_WRITE | GENERIC_READ;
		m_dwDesiredAccess = GENERIC_READ | GENERIC_WRITE;
		m_nReadWriteMode = ComReadWrite;

		m_dwFlagsAndAttributes = 0;
		m_nSynchMode = COM_SYNCH_BLOCK;
		m_bOpenSyn = true;
	}

	//	TRACE(_T("openComWriteOL ok\n"));
	return true;
}

int CMegSerialPort00open::openRW(CString portName, BOOL bSynWR, BOOL bSilent)
{
	//check condition, if opened close it;
	if (!this->closeComDefORW()) {
		::AfxMessageBox(_T("Can't close opening port"));
		return false;
	}
	if(-1 == bSynWR){
		bSynWR = m_bOpenSyn;
	} else {
		m_bOpenSyn = bSynWR;
	}

	if (bSynWR) {
		m_hCom = CreateFile(portName,
							GENERIC_READ | GENERIC_WRITE,
							0,                    // exclusive access
							nullptr,                 // no security attrs
							OPEN_EXISTING,        // must exist for com;
							FILE_ATTRIBUTE_NORMAL, // non-overlapped I/O or synchronized I/O;FILE_ATTRIBUTE_NORMAL
							nullptr);
	} else {
		m_hCom = CreateFile(portName,
							GENERIC_READ | GENERIC_WRITE,
							0,                    // exclusive access
							nullptr,                 // no security attrs
							OPEN_EXISTING,        // must exist for com;
							FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, // non-overlapped I/O or synchronized I/O;FILE_ATTRIBUTE_NORMAL
							nullptr);

	}
	m_stCurrentPortName = portName;
	if (INVALID_HANDLE_VALUE == m_hCom) {
		CString temp = "Open " + portName + " error:" + getLastErrorAsString(false);
		if (!bSilent) {
			::AfxMessageBox(temp);
		} else {
			TRACE(temp);
		}
		this->m_hCom = INVALID_HANDLE_VALUE;
		return false;
	} else {
		m_dwDesiredAccess = GENERIC_WRITE | GENERIC_READ;
		m_nReadWriteMode = ComReadWrite;

		if (bSynWR) {
			m_dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL;
			m_nSynchMode = COM_SYNCH_BLOCK;
			m_bOpenSyn = true;
		} else {
			m_dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED;
			m_nSynchMode = COM_ASYNCH_OVLP;
			m_bOpenSyn = false;
		}
	}

	//	TRACE(_T("openComWriteOL ok\n"));
	return true;
}


int CMegSerialPort00open::isOpen()
{
	if (this->m_hCom != INVALID_HANDLE_VALUE) {
		return true;
	}

	//	TRACE(_T("m_hCom == INVALID_HANDLE_VALUE or m_bIsSPOpening false\n"));
	return false;
}

int CMegSerialPort00open::isOpenSyn()
{
	if (!isOpen()) return false;

	if (COM_SYNCH_NONE == m_nSynchMode) return false;//not setup

	if ((m_dwFlagsAndAttributes & FILE_FLAG_OVERLAPPED) &&
		(COM_ASYNCH_OVLP == m_nSynchMode)) { //asynchronized, overlapped;
		return false;
	}

	if (COM_SYNCH_BLOCK == m_nSynchMode) return true;

	return false;
}

int CMegSerialPort00open::isOpenOlp()
{
	if (!isOpen()) return false;

	if (COM_SYNCH_NONE == m_nSynchMode) return false;//not setup

	if ((m_dwFlagsAndAttributes & FILE_FLAG_OVERLAPPED) &&
		(COM_ASYNCH_OVLP == m_nSynchMode)) { //asynchronized, overlapped;
		return true;
	}

 
	return false;
}


int CMegSerialPort00open::closeComDefORW()
{
	BOOL r = true;
	//check condition, close port and set opening to false;
	if (INVALID_HANDLE_VALUE != m_hCom) {
		/*
		if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
		TRACE(_T("closeComDefORW err:%d\n"), ::GetLastError());
		}
		if(!this->purgeComDefORW()){
		r= false;
		}*/

		if (!::CloseHandle(m_hCom)) {
			DWORD err = ::GetLastError();
			CString s;
			s.Format(_T("CMegSerialPort00open::closeComDefORW: error:%d"), err);
			::AfxMessageBox(s);
			r = false;
		}
		m_hCom = INVALID_HANDLE_VALUE;//prevent further use;
	}

	return r;
}

int CMegSerialPort00open::closeComRead()
{
	if (m_hCom != INVALID_HANDLE_VALUE) {

		this->purgeAll();

		if (::CloseHandle(m_hCom)) {
			m_hCom = INVALID_HANDLE_VALUE;
			TRACE(_T("closeComRead ok\n"));
			return true;
		} else {
			CString temp;
			temp.Format(_T("Close com err:%d\n"), ::GetLastError());
			::AfxMessageBox(temp);
			return false;
		}
	}
	return true;
}

int CMegSerialPort00open::close()
{
	if (m_hCom != INVALID_HANDLE_VALUE) {
		if (::CloseHandle(m_hCom)) {
			m_hCom = INVALID_HANDLE_VALUE;
			TRACE(_T("closeComRead ok\n"));
			return true;
		} else {
			CString temp;
			temp.Format(_T("Close com err:%d\n"), ::GetLastError());
			TRACE(temp);
			m_sErrorLast += temp;
			return false;
		}
	}
	return true;
	//::AfxMessageBox(temp);
}


int CMegSerialPort00open::breadDownCom()
{
	m_bConnected = FALSE;
	if (m_hCom == INVALID_HANDLE_VALUE) return TRUE;
	if (!PurgeComm(m_hCom, PURGE_FLAGS))  TRACE("PurgeComm failed..");
	if (!EscapeCommFunction(m_hCom, CLRDTR)) TRACE("EscapeCommFunction failed");
	CloseHandle(m_hCom);
	m_hCom = INVALID_HANDLE_VALUE;

	return TRUE;
}
