#include "stdafx.h"
#include "MegSerialPort07WritOL.h"


CMegSerialPort07WritOL::CMegSerialPort07WritOL()
{
}


CMegSerialPort07WritOL::~CMegSerialPort07WritOL()
{
}

int CMegSerialPort07WritOL::checkInitWriteOlpEventHandle()
{

	if (!m_pOLWrite) {
		m_pOLWrite = new OVERLAPPED();
		if (!m_pOLWrite) {
			return false;
		}
	}

	if (this->m_pOLWrite->hEvent == NULL) {
		//init m_OLWrite;
		::memset(m_pOLWrite, 0, sizeof(OVERLAPPED));

		this->m_pOLWrite->hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);//false is nonsignal state;
		if (this->m_pOLWrite->hEvent == NULL) {
			this->m_sErrorLast.Format(_T("Create write ol evt err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	} else {
		if (!::ResetEvent(this->m_pOLWrite->hEvent)) {
			;//nonsignaled state = false;
			this->m_sErrorLast.Format(_T("Reset write event err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	}
	return true;
	//if (!this->isOpen()) {
	//	return false;
	//}
}

int CMegSerialPort07WritOL::closeDeleteWriteOlp(void)
{
	if (!m_pOLWrite) return false;

	if (!this->m_pOLWrite->hEvent) return true;

	if (!::CloseHandle(this->m_pOLWrite->hEvent)) {
		this->m_sErrorLast = "Close send string handle error \n";
		TRACE(this->m_sErrorLast);
		this->m_pOLWrite->hEvent = NULL;
		return false;
	} else {
		this->m_pOLWrite->hEvent = NULL;
	}

	delete m_pOLWrite;
	m_pOLWrite = NULL;

	return true;
}

int CMegSerialPort07WritOL::closeWriteOlpEventHandle(void)
{
	if (!m_pOLWrite) return false;

	if (!this->m_pOLWrite->hEvent) return true;

	if (!::CloseHandle(this->m_pOLWrite->hEvent)) {
		this->m_sErrorLast = "Close send string handle error \n";
		TRACE(this->m_sErrorLast);
		this->m_pOLWrite->hEvent = NULL;
		return false;
	} else {
		this->m_pOLWrite->hEvent = NULL;
	}
 
	return true;
}
 
int CMegSerialPort07WritOL::waitWriteOL2time(DWORD dwWaitT, DWORD &dwWrite)
{
	ASSERT(m_pOLWrite);
	ASSERT(m_pOLWrite->hEvent);

	if (!m_pOLRead) return false;

	this->m_bIsWriting = true;
	BOOL bOk = true;

	DWORD dwWFSO = ::WaitForSingleObject(m_pOLWrite->hEvent, dwWaitT);//at least 10 ms for write;
	switch (dwWFSO) {
		case WAIT_OBJECT_0://handle signaled;
			if (!::GetOverlappedResult(this->m_hCom, m_pOLWrite, &dwWrite, FALSE)) {
				this->m_sErrorLast.Format(_T("waitWriteResult2End results error:%d\n"), ::GetLastError());
				bOk = false;
			} else {
				this->m_dwWriteSizeCurnt = dwWrite;
				this->m_bStopWriting = true;
				this->m_sErrorLast = "waitTrig2SendEnd ok \n";
			}
			break;
		case WAIT_TIMEOUT: //wait time out;
			bOk = false;
			TRACE(_T("send total: %d  send current:%d \n"), this->m_dwWriteSizeTotal, this->m_dwWriteSizeCurnt);
			break;
		default:
			this->m_sErrorLast.Format(_T("writeWait2end failed: written size:%d error:%d \n"), m_dwWriteSizeCurnt, ::GetLastError());
			bOk = false;
			break;
	}


	this->m_bIsWriting = false;

	return bOk;;
}
 
int CMegSerialPort07WritOL::waitWriteOL2EndStop(DWORD dwTime)
{
	ASSERT(m_pOLWrite);
	ASSERT(m_pOLWrite->hEvent);

	if (!m_pOLRead) return false;

	this->m_bStopWriting = false;
	this->m_bIsWriting = true;
	BOOL bError = false;
	do {
		DWORD dwWFSO = ::WaitForSingleObject(m_pOLWrite->hEvent, dwTime);//at least 10 ms for write;
		switch (dwWFSO) {
			case WAIT_OBJECT_0://handle signaled;
				if (!::GetOverlappedResult(this->m_hCom, m_pOLWrite, &this->m_dwWriteSizeCurnt, FALSE)) {
					this->m_sErrorLast.Format(_T("waitWriteResult2End results error:%d\n"), ::GetLastError());
					bError = true;
				} else {
					this->m_sErrorLast = "waitTrig2SendEnd ok \n";
					this->m_bStopWriting = true;
				}
				break;
			case WAIT_TIMEOUT: //wait time out;
				TRACE(_T("send total: %d  send current:%d \n"), this->m_dwWriteSizeTotal, this->m_dwWriteSizeCurnt);
				break;
			default:
				this->m_sErrorLast.Format(_T("writeWait2end failed: written size:%d error:%d \n"), m_dwWriteSizeCurnt, ::GetLastError());
				bError = true;
				break;
		}

	} while ((!this->m_bStopWriting) && (!bError));

	this->m_bIsWriting = false;

	return bError;;
}

int CMegSerialPort07WritOL::waitWriteOL2End()
{
	this->m_bStopWriting = false;
	this->m_bIsWriting = true;
	BOOL bError = false;

	DWORD dwWFSO = ::WaitForSingleObject(m_pOLWrite->hEvent, INFINITE);//at least 10 ms for write;
	switch (dwWFSO) {
		case WAIT_OBJECT_0://handle signaled;
			if (!::GetOverlappedResult(this->m_hCom, m_pOLWrite, &this->m_dwWriteSizeCurnt, FALSE)) {
				this->m_sErrorLast.Format(_T("waitWriteResult2End results error:%d\n"), ::GetLastError());
				bError = true;
			} else {
				this->m_sErrorLast = "waitTrig2SendEnd ok \n";
				this->m_bStopWriting = true;
			}
			break;
		case WAIT_TIMEOUT: //wait time out;
			TRACE(_T("send total: %d  send current:%d \n"), this->m_dwWriteSizeTotal, this->m_dwWriteSizeCurnt);
			break;
		default:
			this->m_sErrorLast.Format(_T("writeWait2end failed: written size:%d error:%d \n"), m_dwWriteSizeCurnt, ::GetLastError());
			bError = true;
			break;
	}


	this->m_bIsWriting = false;
	return bError;;
}

int CMegSerialPort07WritOL::writeOlpCmdC(const char* pData, DWORD dwSz, DWORD nWait)
{

	if (!isOpenOlp()) return false;

	/* Create the overlapped event. Must be closed before exiting   to avoid a handle leak. */
  	if (!checkInitWriteOlpEventHandle()) return false;

 	DWORD ulBytesWritten = 0;
	BOOL bRes = FALSE;
	int nRet = 0;
 
	/* Issue write operation */
	if (!WriteFile(m_hCom, pData, dwSz, &ulBytesWritten, m_pOLWrite)) {
		if ((ERROR_IO_PENDING ==GetLastError()) && (nWait > 0)) {
 			DWORD	dwResult = WaitForSingleObject(m_pOLWrite->hEvent, nWait);/* Write is pending */
			switch (dwResult) {
				case WAIT_OBJECT_0:
					if (!GetOverlappedResult(m_hCom, m_pOLWrite, &ulBytesWritten, FALSE)) {
						nRet = COMM_ERROR_GETOVERLAPPED;
					} else {
						if (ulBytesWritten == dwSz) {
							bRes = TRUE;
						} else {
							nRet = COMM_ERROR_WRITETIMEOUT;
						} 
					} 
					break;
 				case WAIT_TIMEOUT:
					nRet = COMM_ERROR_WAITTIMEOUT;
					break;
 				default:
					nRet = COMM_ERROR_WAIT;
					break;
			} 
		} else {
 			nRet = COMM_ERROR_WRITE;
 		} 
	} else {
		/* WriteFile completed immediately */
		if (ulBytesWritten == dwSz) {
			bRes = TRUE;
		} else {
			nRet = COMM_ERROR_WRITETIMEOUT;
		}  
	} 

	if (!SetEvent(m_pOLWrite->hEvent)) {
		closeWriteOlpEventHandle();
	}
 
	if (bRes == TRUE) {
		return ulBytesWritten;
	} else {
		return 0;
	}
}

int CMegSerialPort07WritOL::writeOlpCmdUc1(const unsigned char uCmd, DWORD nWait)
{

	if (!isOpenOlp()) return false;

	/* Create the overlapped event. Must be closed before exiting   to avoid a handle leak. */
  	if (!checkInitWriteOlpEventHandle()) return false;

	DWORD dwSz = 1; //one char;
	DWORD ulBytesWritten = 0;
	BOOL bRes = FALSE;
	int nRet = 0;
 
	/* Issue write operation */
	if (!WriteFile(m_hCom, &uCmd, 1, &ulBytesWritten, m_pOLWrite)) {
		if ((ERROR_IO_PENDING ==GetLastError() ) &&  (nWait > 0)){	/* Write is pending */
			DWORD dwResult = WaitForSingleObject(m_pOLWrite->hEvent, nWait);
			switch (dwResult) {
				case WAIT_OBJECT_0:
					if (!GetOverlappedResult(m_hCom, m_pOLWrite, &ulBytesWritten, FALSE)) {
						nRet = COMM_ERROR_GETOVERLAPPED;
					} else {
						if (ulBytesWritten == dwSz) {
							bRes = TRUE;
						} else {
							nRet = COMM_ERROR_WRITETIMEOUT;
						} 
					} 
					break;
 				case WAIT_TIMEOUT:
					nRet = COMM_ERROR_WAITTIMEOUT;
					break;
 				default:
					nRet = COMM_ERROR_WAIT;
					break;
			} 
		} else {
 			nRet = COMM_ERROR_WRITE;
 		} 
	} else {
		/* WriteFile completed immediately */
		if (ulBytesWritten == dwSz) {
			bRes = TRUE;
		} else {
			nRet = COMM_ERROR_WRITETIMEOUT;
		}  
	} 

	if (!SetEvent(m_pOLWrite->hEvent)) {
		closeWriteOlpEventHandle();
	}
 
	if (bRes == TRUE) {
		return ulBytesWritten;
	} else {
		return 0;
	}
}

int CMegSerialPort07WritOL::writeOlpCmdUca(unsigned char* pData, unsigned int nLen, DWORD nWait)
{

	if (!isOpenOlp()) return false;

	/* Create the overlapped event. Must be closed before exiting   to avoid a handle leak. */
  	if (!checkInitWriteOlpEventHandle()) return false;

	DWORD ulBytesWritten = 0;
	BOOL bRes = FALSE;
	int nRet = 0;
 
	/* Issue write operation */
	if (!WriteFile(m_hCom, pData, nLen, &ulBytesWritten, m_pOLWrite)) {
		if (ERROR_IO_PENDING ==GetLastError() ) { /* Write is pending */
			DWORD dwResult = WaitForSingleObject(m_pOLWrite->hEvent, nWait);
			switch (dwResult) {
				case WAIT_OBJECT_0:
					if (!GetOverlappedResult(m_hCom, m_pOLWrite, &ulBytesWritten, FALSE)) {
						nRet = COMM_ERROR_GETOVERLAPPED;
					} else {
						if (ulBytesWritten == nLen) {
							bRes = TRUE;
						} else {
							nRet = COMM_ERROR_WRITETIMEOUT;
						} 
					} 
					break;
 				case WAIT_TIMEOUT:
					nRet = COMM_ERROR_WAITTIMEOUT;
					break;
 				default:
					nRet = COMM_ERROR_WAIT;
					break;
			} 
		} else {
 			nRet = COMM_ERROR_WRITE;
 		} 
	} else {
		/* WriteFile completed immediately */
		if (ulBytesWritten == nLen) {
			bRes = TRUE;
		} else {
			nRet = COMM_ERROR_WRITETIMEOUT;
		}  
	} 

	if (!SetEvent(m_pOLWrite->hEvent)) {
		closeWriteOlpEventHandle();
	}
 
	if (bRes == TRUE) {
		return ulBytesWritten;
	} else {
		return 0;
	}
}

int CMegSerialPort07WritOL::writeOlpTchs(TCHAR* pszString, unsigned long ulLen)
{
	OVERLAPPED	osWrite = { 0 };
	DWORD	dwResult = 0;
	unsigned long ulBytesWritten = 0;
	BOOL bRes = FALSE;
	int nRet = 0;
	if (this->m_hCom == INVALID_HANDLE_VALUE) return false;

	/* Create the overlapped event. Must be closed before exiting */
	/* to avoid a handle leak. */
	osWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (osWrite.hEvent == NULL) {
		return COMM_ERROR_CREATEEVENT;
	}

	/* Issue write operation */
	if (!WriteFile(m_hCom, pszString, ulLen, &ulBytesWritten, &osWrite)) {
		if (GetLastError() != ERROR_IO_PENDING) {
			nRet = COMM_ERROR_WRITE;
			bRes = FALSE; /* write failed, report error */
		} else {
			/* Write is pending */
			dwResult = WaitForSingleObject(osWrite.hEvent, INFINITE);
			switch (dwResult) {
				case WAIT_OBJECT_0:
					if (!GetOverlappedResult(m_hCom, &osWrite, &ulBytesWritten, FALSE)) {
						nRet = COMM_ERROR_GETOVERLAPPED;
						bRes = FALSE;
					} else {
						if (ulBytesWritten == ulLen) {
							bRes = TRUE;
						} else {
							nRet = COMM_ERROR_WRITETIMEOUT;
							bRes = FALSE;/*write operation timed out, abort.*/
						} /* else */
					} /* else */
					break;

				case WAIT_TIMEOUT:
					nRet = COMM_ERROR_WAITTIMEOUT;
					break;

				default:
					nRet = COMM_ERROR_WAIT;
					bRes = FALSE;
					break;
			} /* siwtch */
		} /* else */
	} else {
		/* WriteFile completed immediately */
		if (ulBytesWritten == ulLen) {
			bRes = TRUE;
		} else {
			nRet = COMM_ERROR_WRITETIMEOUT;
			bRes = FALSE;//write operation timed out, abort.
		} /* else */
	} /* else */

	CloseHandle(osWrite.hEvent);

	if (bRes == TRUE) {
		return ulBytesWritten;
	} else {
		return nRet;
	}
}

int CMegSerialPort07WritOL::writeOlpTch(TCHAR uch)
{
	int nRes = 0;
	TCHAR szString[1];
	szString[0] = uch;
	nRes = this->writeOlpTchs(szString, 1);
	if (nRes < 0)
		return nRes;
	else
		return COMM_OK;
}

int CMegSerialPort07WritOL::writeOLString2Port()
{
	//check condition;
	if (this->m_bIsWriting) {
		::AfxMessageBox(_T("The port is writing, please stop first!"));
		return false;
	}
	if (!this->isOpenOlp()) {
		::AfxMessageBox(_T("Please open port first"));
		return false;
	}
	//issue write;
	this->m_dwWriteSizeTotal = (DWORD)this->m_sWriteData.GetLength();
	if (this->m_dwWriteSizeTotal <= 0) {
		::AfxMessageBox(_T("No data for writing"));
		return false;
	}
	this->m_dwWriteSizeCurnt = 0;
	if (!this->checkInitWriteOlpEventHandle()) {	//prepare for writing data to port;
		return false;
	}
 
	BOOL r = true;
	if (!WriteFile(this->m_hCom, m_sWriteData, m_dwWriteSizeTotal, &m_dwWriteSizeCurnt, m_pOLWrite)) {
		DWORD dwWriteErr = ::GetLastError();
		if (ERROR_IO_PENDING != dwWriteErr) {
			this->m_sErrorLast.Format(_T("Send string to serial port failed without wait: %d \n"), dwWriteErr);
			TRACE(this->m_sErrorLast);
			r = false;
		} else {
			r = this->waitWriteOL2EndStop(this->m_dwWriteOLWaitTime);
		}
	}
	if (!::SetEvent(m_pOLWrite->hEvent)) {
		this->closeWriteOlpEventHandle();//close handle;
	}
	//TRACE(_T("end:write string:%d  %d \n"), m_dwWriteSizeTotal, m_dwWriteSizeCurnt);
	return r;
}

int CMegSerialPort07WritOL::writeOLFile()
{

	//check condition;
	if (this->m_bIsWriting) {
		::AfxMessageBox(_T("The port is writing, please stop first!"));
		return false;
	}
	if (!this->isOpenOlp()) {
		::AfxMessageBox(_T("Please open port first"));
		return false;
	}
	this->m_sWriteData.Empty();

	//open file;
	static TCHAR szFilter[] = _T("Text Files(*.txt)|*.txt|All Files(*.*)|*.*||");

	CFileDialog FileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, szFilter);

	if (FileDlg.DoModal() != IDOK) return false;

	CString path = FileDlg.GetFileName();
	CString strName = FileDlg.GetFileName();

	CFile file;
	CString s;
	try {
		if (!file.Open(path, CFile::modeRead | CFile::shareDenyNone)) {
			s.Format(_T("Open file:%s error"), strName);
			AfxMessageBox(s);
			return false;
		}

		DWORD dwLength = file.GetLength();
		LPVOID p = m_sWriteData.GetBuffer(dwLength + 1);
		DWORD dwRead = file.Read(p, dwLength);
		this->m_sWriteData.GetBufferSetLength(dwRead + 1);
		m_sWriteData.ReleaseBuffer();
		file.Close();//close file;

		writeOLString2Port();////
		/*
		DWORD dwLength = 1024;// file.GetLength();
		DWORD dwRead = 0;
		do{
		}while(dwRead==dwLength);
		*/

	} catch (...) {
		file.Close();
		s.Format(_T("Read file:%s error"), strName);
		::AfxMessageBox(s);
		return false;
	}


	return true;

}
