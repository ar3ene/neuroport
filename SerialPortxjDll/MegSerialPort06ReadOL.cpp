#include "stdafx.h"
#include "MegSerialPort06ReadOL.h"


CMegSerialPort06ReadOL::CMegSerialPort06ReadOL()
{
	this->m_dwReadOLWaitTime = 160;//10 times the polhemus rates;
	this->m_dwReadOLWaitTime = COM_READOVLP_WAITIME;

	//this->m_OLRead.hEvent = NULL;
	//this->m_OLRead.Offset = 0;
	//this->m_OLRead.OffsetHigh = 0;
	//this->m_bStopReading = false;
}


CMegSerialPort06ReadOL::~CMegSerialPort06ReadOL()
{
	this->m_bStopReading = false;
	closeDeleteReadOlp();
}


int CMegSerialPort06ReadOL::checkInitReadOlpEventHandle()
{
	//check condition;
 
	if (!m_pOLRead) {
		m_pOLRead = new OVERLAPPED();
		if (!m_pOLRead) return false;
	}

	if (m_pOLRead->hEvent == NULL) {
		//init m_OLReading;
		::memset(m_pOLRead, 0, sizeof(OVERLAPPED));

		m_pOLRead->hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
		if (m_pOLRead->hEvent == NULL) {
			this->m_sErrorLast.Format(_T("Create read port OL event err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	} else {
		if (!::ResetEvent(m_pOLRead->hEvent)) {//nonsignaled state = false;
			this->m_sErrorLast.Format(_T("%s Reset read event:%d \n"), m_stCurrentPortName, getLastErrorAsString(false));
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	}

	return true;

}
int CMegSerialPort06ReadOL::closeReadOlpEventHandle(void)
{
	if (!m_pOLRead) return false;

	if (!m_pOLRead->hEvent) return false;

	if (!::CloseHandle(m_pOLRead->hEvent)) {
		getLastErrorAsString(true);
		m_pOLRead->hEvent = NULL;
		return false;
	} else {
		m_pOLRead->hEvent = NULL;
	}

	return true;
}


DWORD CMegSerialPort06ReadOL::waitReadOlpCheck2StopError(DWORD dwTime)
{
	ASSERT(m_pOLRead);
	ASSERT(m_pOLRead->hEvent);

	if (!m_pOLRead) return false;

	this->m_bStopReading = false;
	this->m_bIsReading = true;
	m_dwReadOLWaitTime = dwTime;
	DWORD dwRead = 0;
	BOOL bError = false;
	do {
		DWORD dwWFSO = ::WaitForSingleObject(m_pOLRead->hEvent, dwTime);//at least 10 ms for write;INFINITE = will return only when the object is signaled
		switch (dwWFSO) {
			case WAIT_OBJECT_0://handle signaled;
				if (!::GetOverlappedResult(this->m_hCom, m_pOLRead, &dwRead, FALSE)) {
					this->m_sErrorLast.Format(_T("waitWriteResult2End results error:%d\n"), ::GetLastError());
					bError = true;
				} else {
					m_dwReadSizeCurnt = dwRead;
					this->m_sErrorLast = "waitTrig2SendEnd ok \n";
					this->m_bStopReading = true;
				}
				break;
			case WAIT_TIMEOUT: //wait time out;
				TRACE(_T("Read total: %d  read current:%d \n"), this->m_dwReadSizeTotal, this->m_dwReadSizeCurnt);
				break;
			case WAIT_ABANDONED:
				bError = true;
				TRACE(_T("The specified object is a mutex object that was not released by the thread that owned the mutex object before the owning thread terminated. Ownership of the mutex object is granted to the calling thread and the mutex state is set to nonsignaled. If the mutex was protecting persistent state information, you should check it for consistency \n"));
 				break;
			case WAIT_FAILED:
				bError = true;
				TRACE("The function has failed. To get extended error information, call GetLastError \n ");
				break;
			default:
				this->m_sErrorLast.Format(_T("readWait2end failed: error:%d \n"), ::GetLastError());
				bError = true;
		}

	} while ((!this->m_bStopReading) && (!bError));

	this->m_bIsReading = false;
	//TRACE(this->m_sErrorLast);
	return dwRead;;
}

int CMegSerialPort06ReadOL::checkReadOLLoop()
{
	while ((INVALID_HANDLE_VALUE != m_hCom) && (m_bIsReading)) {
		int wr = this->waitReadOlpCheck2StopError(m_dwReadOLWaitTime);
		switch (wr) {
			case 1://read successful;
				return true;
			case 2: //read err, and cleared;
				return false;
			case 3://still on reading,err, because wait to end;;
				break;
			default:
				return false;
		}
	}
	return false;

}

int CMegSerialPort06ReadOL::getReadOLInfo(DWORD &nRead)
{
	nRead = 0;
	if (!m_pOLRead) return false;
	this->m_bIsReading = true;

	BOOL olr = ::GetOverlappedResult(m_hCom, m_pOLRead, &nRead, FALSE);
	if (olr) {	
		m_dwReadSizeCurnt = nRead;
		this->m_bIsReading = false;
		TRACE(_T("Read completed successfully\n"));		   
		return 1;
	} else {
		DWORD olr = ::GetLastError();
		if (ERROR_IO_INCOMPLETE == olr) {
			TRACE(_T("Read is still pending\n"));
			this->m_bIsReading = false;
			return 2;
		}
		this->clearReadErr();
		this->m_bIsReading = false;
		return 0;
	}
	return false;
}

int CMegSerialPort06ReadOL::getReadOLInfo2End(DWORD &nRead)
{
	nRead = 0;
	if (!m_pOLRead) return false;
	if (!this->m_bIsReading) return false;

	BOOL olr = ::GetOverlappedResult(m_hCom, m_pOLRead, &nRead, true);
	if (olr) { 
		m_dwReadSizeCurnt = nRead;
		this->m_bIsReading = false;
 		TRACE(_T("Read completed successfully\n"));
		return 1;
	} else {
		this->clearReadErr();
		this->m_bIsReading = false;
		return 0;
	}
	return false;

}

int CMegSerialPort06ReadOL::waitReadGetResultOL2End()
{
	if (!m_pOLRead) return false;
	if (!m_bIsReading) return false;
	//get the final result;
	DWORD dwWFSO = ::WaitForSingleObject(m_pOLRead->hEvent, m_dwReadOLWaitTime);

	switch (dwWFSO) {
		//Read completed
		case WAIT_OBJECT_0:
			//Read operation finished, check the results;
			//TRUE indicate it is not return untill getOverlappedResult end;
			if (::GetOverlappedResult(m_hCom, m_pOLRead, &m_dwReadSizeCurnt, TRUE)) {
				TRACE(_T("Read completed successfully\n"));
				this->m_bIsReading = false;
				return true;
			} else {
				if (this->clearReadErr()) {
					this->m_bIsReading = false;
					return true;
				}
			}
		case WAIT_TIMEOUT:
			TRACE(_T("wait time out\n"));//should not occur, since wait for INFINITE;
			return false;
		default:
			TRACE(_T("waiting read-event OL err:%d \n"), ::GetLastError());
			return false;
	}

	return false;
}

int CMegSerialPort06ReadOL::waitReadOLTime()
{
	if (!m_pOLRead) return false;
	if (!m_bIsReading) return false;
	//get the final result;
	DWORD dwWFSO = ::WaitForSingleObject(m_pOLRead->hEvent, m_dwReadOLWaitTime);

	switch (dwWFSO) {
		//Read completed
		case WAIT_OBJECT_0:
			//Read time out, check the results;
			//FALSE indicate it is  return before operation end;
			if (::GetOverlappedResult(m_hCom, m_pOLRead, &m_dwReadSizeCurnt, FALSE)) {
				TRACE(_T("Read completed successfully\n"));
				this->m_bIsReading = false;
				return 1;
			} else {
				this->clearReadErr();
				this->m_bIsReading = false;
				return 2;
			}
		case WAIT_TIMEOUT:
			TRACE(_T("wait time out\n"));
			this->m_bIsReading = true;
			return 3;
		default:
			TRACE(_T("waiting read-event OL err:%d \n"), ::GetLastError());
			return -1;
	}

	return false;
}

int CMegSerialPort06ReadOL::waitReadOL2EndR(DWORD &nRead)
{
	ASSERT(m_pOLRead);
	ASSERT(m_pOLRead->hEvent);

	if (!m_pOLRead) return false;

	this->m_bIsReading = true;

	DWORD dwWFSO = ::WaitForSingleObject(m_pOLRead->hEvent, INFINITE);

	this->m_bIsReading = false;
	switch (dwWFSO) {
		//Read completed
		case WAIT_OBJECT_0:
			//Read operation finished, check the results;
			//TRUE indicate it is not return untill getOverlappedResult end;
			if (::GetOverlappedResult(m_hCom, m_pOLRead, &nRead, FALSE)) {
				TRACE(_T("Read completed successfully\n"));
				return true;
			} else {
				if (this->clearReadErr()) {
					this->m_bIsReading = false;
					return true;
				}
			}
		case WAIT_TIMEOUT:
			TRACE(_T("wait time out\n"));//should not occur, since wait for INFINITE;
			return false;
		case WAIT_ABANDONED:
			TRACE(_T("The specified object is a mutex object that was not released by the thread that owned the mutex object before the owning thread terminated. Ownership of the mutex object is granted to the calling thread and the mutex state is set to nonsignaled. If the mutex was protecting persistent state information, you should check it for consistency \n"));
			break;
		case WAIT_FAILED:
			TRACE("The function has failed. To get extended error information, call GetLastError \n ");
			break;
		default:
			TRACE(_T("waiting read-event OL err:%d \n"), ::GetLastError());
			return false;
	}

	return false;
}

int CMegSerialPort06ReadOL::waitReadOLTimedR(DWORD dwWaitT, DWORD &dwReaded)
{
	dwReaded = 0;

	ASSERT(m_pOLRead);
	ASSERT(m_pOLRead->hEvent);
	if (!ResetEvent(m_pOLRead->hEvent)) {
		TRACE("Reset error! \n");
		return false;
	}

	if (!m_pOLRead) return false;

	this->m_bStopReading = false;//mark this as false to read, if any one change it, then stop waiting;
	this->m_bIsReading = true;
	//get the final result;
	m_dwReadOLWaitTime = dwWaitT;
	DWORD dwWFSO = ::WaitForSingleObject(m_pOLRead->hEvent, dwWaitT);

	switch (dwWFSO) {//Read completed
		case WAIT_OBJECT_0://Read time out, check the results;
			if (::GetOverlappedResult(m_hCom, m_pOLRead, &dwReaded, FALSE)) {//FALSE indicate it is  return before operation end;
				this->m_bIsReading = false;
				//TRACE(_T("Read completed successfully\n"));
				return 1;
			} else {
				this->clearReadErr();
				this->m_bIsReading = false;
				return 2;
			}
			break;
		case WAIT_TIMEOUT:
			TRACE(_T("wait time out\n"));
			this->m_bIsReading = true;
			return 3;
		case WAIT_ABANDONED:
			TRACE(_T("The specified object is a mutex object that was not released by the thread that owned the mutex object before the owning thread terminated. Ownership of the mutex object is granted to the calling thread and the mutex state is set to nonsignaled. If the mutex was protecting persistent state information, you should check it for consistency \n"));
			return -1;
			break;
		case WAIT_FAILED:
			TRACE("The function has failed. To get extended error information, call GetLastError \n ");
			return -1;
			break;
		default:
			TRACE(_T("waiting read-event OL err:%d \n"), ::GetLastError());
			return -1;
	}

	return false;

}

int CMegSerialPort06ReadOL::waitReadOlp2Stop(DWORD dwWaitT, DWORD &dwReaded)
{
	ASSERT(m_pOLRead);
	ASSERT(m_pOLRead->hEvent);

	if (!m_pOLRead) return false;

	this->m_bStopReading = false;//mark this as false to read, if any one change it, then stop waiting;
	this->m_bIsReading = true;
	m_dwReadOLWaitTime = dwWaitT;

	DWORD dwWFSO;

	while ((!this->m_bStopReading) && (this->m_hCom) && (m_pOLRead->hEvent)) {

		dwWFSO = ::WaitForSingleObject(m_pOLRead->hEvent, dwWaitT);

		switch (dwWFSO) {
			case WAIT_OBJECT_0:
				//Read time out, check the results;
				//FALSE indicate it is  return before operation end;
				if (::GetOverlappedResult(m_hCom, m_pOLRead, &dwReaded, FALSE)) {
					//TRACE(_T("Read completed successfully\n"));
					this->m_bIsReading = false;
					return true;
				}
				break;
			case WAIT_TIMEOUT:
				//TRACE(_T("wait time out\n"));
				//this->m_bIsReading = true;
				continue;
				break;
			default:
				TRACE(_T("waiting read-event OL err:%d \n"), ::GetLastError());
				break;
		}
	}

	this->clearReadErr();
	this->purgeAll();
	this->m_bIsReading = false;
	dwReaded = 0;

	return false;
}

int CMegSerialPort06ReadOL::waitEvtCharReadOlp()
{
	if (!isOpenOlp()) return false;

	if (!this->getEvtMask()) return false;

	if ((m_dwEvtMask & EV_RXCHAR) != EV_RXCHAR) {
		CString tem;
		tem.Format(_T("EV_RXCHAR has not been set \n"));
		::AfxMessageBox(tem);
		return false;
	}
	//if(!this->initReadOLEvt(true)) return false;
	if (!this->checkInitReadOlpEventHandle()) return false;
	//wait sync does not return until one of the specified events or an error occurs. 
	while (!m_bStopReading){// m_hCom != INVALID_HANDLE_VALUE) {
		BOOL we = ::WaitCommEvent(m_hCom, &m_dwEvtWait, m_pOLRead);
		if (!we) {
			if (ERROR_IO_PENDING != we) {
				CString temp;
				temp.Format(_T("Wait com evt err:%d \n"), ::GetLastError());
				::AfxMessageBox(temp);
				return false;
			} else {
				//TRACE(_T("Waiting  for the event...\n"));
				continue;
			}
		}

		if ((m_dwEvtWait & EV_RXCHAR) == EV_RXCHAR) {
			return true;
		}
		TRACE(_T("no new  data into queue\n"));
		this->traceComEvtWait();
	}

	return false;
}

int CMegSerialPort06ReadOL::readPurgeCleanOlp()
{
	if (!isOpenOlp()) return false;// if ((this->m_bIsReading) || (this->m_hCom == INVALID_HANDLE_VALUE)) return false;
	//now is reading, do not make new, or serial port has closed, return;
	if (!m_pOLRead) return false;

	this->m_bIsReading = true; //make sure now it is not reading;
	BOOL bRS = ::ReadFile(m_hCom, m_RDS.m_pDataBuff, m_dwReadSizeTotal, &m_dwReadSizeCurnt, m_pOLRead);//

	if (!bRS) {
		DWORD dwErr = ::GetLastError();
		if (ERROR_IO_PENDING != dwErr) {
			TRACE(_T("readSerialPortDefault err:%d\n"), ::GetLastError());
			this->m_dwReadSizeCurnt = 0;
			this->m_bIsReading = false;
			if (!this->clearReadErr()) return false;
			this->purgeAll();
		} else {
			if (!this->waitReadOlp2Stop(m_dwReadSizeCurnt/2, m_dwReadSizeCurnt)) return false;
		}
	}

	//move the initReadOL to waitChar function;
	//here will close the event handle;
	if (!::CloseHandle(m_pOLRead->hEvent)) {
		m_pOLRead->hEvent = NULL;
		delete m_pOLRead;
		m_pOLRead = NULL;
		//TRACE(_T("Close OverLapped reading event handle err:%d \n"), ::GetLastError());
		return false;
	}


	return true;
}

int CMegSerialPort06ReadOL::readPurgeOlp()
{
	if (!isOpenOlp()) return false;
 	if (this->m_bIsReading) return false;
 
	ClearCommError(m_hCom, &m_dwComErr, &m_comStat);
	DWORD dwToRead = COM_READ_BUF_SZ, dwRead=0;
	dwToRead = min(dwToRead, (DWORD)m_comStat.cbInQue);
	if (dwToRead <= 0) return FALSE;
 
	if (!m_pOLRead) return false;
	this->m_bIsReading = true; //now is reading, do not make new, or serial port has closed, return;	
	memset(m_pOLRead, 0, sizeof(OVERLAPPED));
	m_pOLRead->hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	BOOL bReadStatus = ReadFile(m_hCom, m_chReadBuffer, dwToRead, &dwRead, m_pOLRead);

	if (!bReadStatus) {// if the ReadFile function returns FALSE
		if (GetLastError() == ERROR_IO_PENDING) {// GetLastError() function returns ERROR_IO_PENDING, indicating that the serial port is reading
			WaitForSingleObject(m_pOLRead->hEvent, m_dwReadOLWaitTime);
			// Wait until the read operation is completed or the delay has reached 2 seconds using the WaitForSingleObject function
			// When the serial read operation is completed, m_osRead's hEvent event becomes a signal
			PurgeComm(m_hCom, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR);
			return dwRead;
		} else {
			return 0;
		}
	} 

	PurgeComm(m_hCom, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR);
	return dwRead;
}

int CMegSerialPort06ReadOL::stopOLReading()
{
	this->m_bStopReading = true;
	return true;
}


int CMegSerialPort06ReadOL::getCharsOL(TCHAR* pszString, DWORD ulMaxLen, DWORD& nRead)
{
	if (!isOpenOlp()) return false;

	DWORD dwResult = 0, nWaitRead = 0, dwErrors = 0;
	DWORD ulBytesToRead = 0;
	COMSTAT		comStat = { 0 };
	BOOL	bRes = FALSE;//	bWaitingOnRead = FALSE,
	int	  nRet = 0;

	if (!ClearCommError(m_hCom, &dwErrors, &comStat))
		return false;

	if (comStat.cbInQue < ulMaxLen)
		ulBytesToRead = comStat.cbInQue;
	else
		ulBytesToRead = ulMaxLen;

	if (!checkInitReadOlpEventHandle()) return false;

	m_bIsReading = true;
	/* Issue read operation */
	if (!ReadFile(m_hCom, pszString, ulBytesToRead, &nRead, m_pOLRead)) {
		if (GetLastError() != ERROR_IO_PENDING) {
			nRet = COMM_ERROR_READ;
			bRes = FALSE; /* read failed, report error */
		} else { /* if */
			m_bIsReading = TRUE;// bWaitingOnRead = TRUE;
		}
	} else {  	/* read completed immediately */
		bRes = TRUE;
	} /* else */

	//detection of completion	 bWaitingOnRead
	dwResult = WaitForSingleObject(m_pOLRead->hEvent, m_dwReadOLWaitTime); // 1 second time-out
	switch (dwResult) {
		case WAIT_OBJECT_0:
			if (!GetOverlappedResult(m_hCom, m_pOLRead, &nWaitRead, FALSE)) { //is opened with overlapped?
				nRet = COMM_ERROR_GETOVERLAPPED;
				bRes = FALSE; // error in communication, report error
			} else { /* if */
				bRes = TRUE;
				if (nRead < nWaitRead) nRead = nWaitRead;//? 
			}
			//Reset flag so that another operation can be issued
			m_bIsReading = false;// bWaitingOnRead = FALSE;
			break;

		case WAIT_TIMEOUT:
			nRet = COMM_ERROR_WAITTIMEOUT;
			break; // operation is not completed yet

		default:
			nRet = COMM_ERROR_WAIT;
			bRes = FALSE; // error in the waitForSingleObject, abort.
			break;
	} /* switch */

	if (!ResetEvent(m_pOLRead->hEvent)) {
		getLastErrorAsString(true);
		closeReadOlpEventHandle();
	}


	m_bIsReading = false;

	if (bRes == TRUE)
		return true;
	else
		return nRet;
}


CStringA CMegSerialPort06ReadOL::readOlpWaitAll2StrA(DWORD nTotalTime)
{
	CStringA st;


	if (!this->isOpenOlp()) {
		::AfxMessageBox(_T("Please open port as overlapped (asynchronize) IO!"));
		return st;
	}

	//check condition;
	if (this->m_bIsReading) {
		::AfxMessageBox(_T("The port is reading, please stop first!"));
		return st;
	}
	// Issue read operation.
	if (!checkInitReadOlpEventHandle()) {
		return st;
	}
 
	m_dwReadSizeCurnt = 0;
	m_dwReadSizeTotal = sizeof(m_chReadBuffer);
	memset(m_chReadBuffer, 0, m_dwReadSizeTotal);
	int r = true;
	if (!::ReadFile(m_hCom, m_chReadBuffer, m_dwReadSizeTotal, &m_dwReadSizeCurnt, m_pOLRead)) {
		if (ERROR_IO_PENDING == GetLastError() ) {
			this->m_bIsReading = true;
			if (0 == waitReadOLTimedR(nTotalTime, m_dwReadSizeCurnt)) {
				r = false;
 			}
 		} else {
			r = false;
		}
	}

	if (r) {
		st = CStringA(m_chReadBuffer);
	}
 
	if (!::SetEvent(m_pOLRead->hEvent)) {
		this->closeReadOlpEventHandle();
	};

	//TRACE(_T("%s \n"), st);
	return st;
 
}

DWORD CMegSerialPort06ReadOL::readOlpEeg(unsigned char* pBuf, unsigned int &nPos, unsigned int nMax)
{

	if (!this->isOpenOlp()) {
		::AfxMessageBox(_T("Please open port as overlapped (asynchronize) IO!"));
		return 0;
	}
	//check condition;
	if (this->m_bIsReading) {
		::AfxMessageBox(_T("The port is reading, please stop first!"));
		return 0;
	}

	// Issue read operation.
	if (!checkInitReadOlpEventHandle()) {
		return 0;
	}
 
	m_bIsReading = true;
	m_dwReadSizeCurnt = 0;
	m_dwReadSizeTotal = sizeof(m_chReadBuffer);
	memset(m_chReadBuffer, 0, m_dwReadSizeTotal);
	int r = true;
	if (!::ReadFile(m_hCom, pBuf + nPos,  nMax, &m_dwReadSizeCurnt, m_pOLRead)) {
		if (ERROR_IO_PENDING == GetLastError() ) {
 			if (0 == waitReadOLTimedR(m_dwReadOLWaitTime, m_dwReadSizeCurnt)) {
				r = false;
 			}
 		} else {
			r = false;
		}
	}
 	if (!::SetEvent(m_pOLRead->hEvent)) {
		this->closeReadOlpEventHandle();
	};
	
	if (!r) m_dwReadSizeCurnt = 0;

	//TRACE(_T("%s \n"), st);
	return m_dwReadSizeCurnt;
 
}

DWORD CMegSerialPort06ReadOL::readOlpEegWait(unsigned char* pBuf, DWORD &nPos, DWORD nMax, DWORD nTotalTime)
{
 	if (!this->isOpenOlp()) {
		::AfxMessageBox(_T("Please open port as overlapped (asynchronize) IO!"));
		return 0;
	}
	//check condition;
	if (this->m_bIsReading) {
		::AfxMessageBox(_T("The port is reading, please stop first!"));
		return 0;
	}

	// Issue read operation.
	if (!checkInitReadOlpEventHandle()) {
		return 0;
	}
 
	m_bIsReading = true;

	if (nPos >= (nMax - 1)) {//here is the end!!!!
		nPos = 0;
		return 0;
	}
	DWORD nToRead = nMax - nPos;
	ASSERT(nToRead >= 1);
	 
	m_dwReadSizeCurnt = 0;
	m_dwReadOLWaitTime = nTotalTime;
	int r = true;
	if (::ReadFile(m_hCom, pBuf + nPos, nToRead, &m_dwReadSizeCurnt, m_pOLRead)) {
		nPos += m_dwReadSizeCurnt;
		//TRACE("Read:%d \n", m_dwReadSizeCurnt);
	} else {
		if (ERROR_IO_PENDING == GetLastError()) {
			if (1 == waitReadOLTimedR(nTotalTime, m_dwReadSizeCurnt)) {	 //sucessful!
				nPos += m_dwReadSizeCurnt;
				//TRACE("Wait Read:%d \n", m_dwReadSizeCurnt);
			} else {
				r = false;
			}
			//TRACE("ReadOL IO Pending \n");
		} else {
			getLastErrorAsString(true);
			r = false;
		}
	}


 	if (!::ResetEvent(m_pOLRead->hEvent)) {
		getLastErrorAsString(true);
		this->closeReadOlpEventHandle();
	};

	if (!r) m_dwReadSizeCurnt = 0;

	m_bIsReading = false;

	return m_dwReadSizeCurnt;

	//if (0 == waitReadOLTimedR(nTotalTime, m_dwReadSizeCurnt)) {
	//	r = false;
	//}

}

CString CMegSerialPort06ReadOL::readOL2string()
{
	CString st;
	if (!this->isOpenSyn()) {
		::AfxMessageBox(_T("Please open port as overlapped (asynchronize) IO!"));
		return st;
	}
	//check condition;
	if (this->m_bIsReading) {
		::AfxMessageBox(_T("The port is reading, please stop first!"));
		return st;
	}


	// Issue read operation.
	if (!checkInitReadOlpEventHandle()) {
		return st;
	}

	//check how many bytes in the input buffer;
	BOOL r = true;
	if (this->getComStat()) {
		this->m_dwReadSizeTotal = this->m_comStat.cbInQue;
		if (this->m_dwReadSizeTotal <= 0) {
			return st; //no data;
		}
	} else {
		return st;
	}

	this->m_dwReadSizeCurnt = 0;
	char* buff = (char*)malloc(m_dwReadSizeTotal + 1);
	ASSERT(buff != NULL);
	buff[m_dwReadSizeTotal] = 0;
	if (!::ReadFile(this->m_hCom, buff, m_dwReadSizeTotal, &m_dwReadSizeCurnt, m_pOLRead)) {
		if (GetLastError() != ERROR_IO_PENDING) {
			r = false;
		} else {
			this->m_bIsReading = true;
			r = this->waitReadOlpCheck2StopError(m_dwReadOLWaitTime);
		}
	}

	if (r) {
		st.Format(_T("%s"), buff);// += s;
		this->m_sReadData += st;
	}
	free(buff);

	if (!::SetEvent(m_pOLRead->hEvent)) {
		this->closeReadOlpEventHandle();
	};

	//TRACE(_T("%s \n"), this->m_sReadData);
	return st;

	//this->m_sReadData.Format(_T("%s"),buff);// += s;

	//	TRACE(this->m_sReadData);
	//if (!m_pOLRead->hEvent) {

	//} else {
	//	if (!::ResetEvent(m_pOLRead->hEvent)) {
	//		;//nonsignaled state = false;
	//		this->m_sErrorLast.Format(_T("Reset read event err:%d \n"), ::GetLastError());
	//		::AfxMessageBox(m_sErrorLast);
	//		return false;
	//	}
	//}
}

int CMegSerialPort06ReadOL::readOL2File()
{
	//check condition;
	if (!this->readOL2string()) {
		::AfxMessageBox(_T("Read port error!"));
		return false;
	}
	const int nLength = this->m_sReadData.GetLength();
	if (nLength <= 0) {
		::AfxMessageBox(_T("No port data!"));
		return false;
	}

	//open file;
	static TCHAR szFilter[] = _T("Text Files(*.txt)|*.txt|All Files(*.*)|*.*||");

	CFileDialog FileDlg(FALSE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter);

	if (FileDlg.DoModal() != IDOK) return false;

	CString path = FileDlg.GetFileName();

	//check file end;
	int ipl = path.GetLength();
	if (path.Find(_T(".txt"), ipl - 4) == -1) {
		path += ".txt";
	}

	CString strName = FileDlg.GetFileName();

	CFile file;
	CString s;
	try {
		if (!file.Open(path, CFile::modeReadWrite | CFile::modeCreate)) {
			s.Format(_T("Open file:%s error"), strName);
			AfxMessageBox(s);
			return false;
		}
		LPVOID p = m_sReadData.GetBuffer(nLength);//(dwLength+1);
		file.Write(p, (UINT)nLength);
		file.Flush();
		file.Close();

		m_sReadData.ReleaseBuffer();

		//	b = writeString2Port();//
	} catch (...) {
		file.Close();
		s.Format(_T("Read file:%s error"), strName);
		::AfxMessageBox(s);
		return false;
	}


	return true;

}


int CMegSerialPort06ReadOL::closeDeleteReadOlp()
{
	if (!m_pOLEvt) return false;

	if (m_pOLRead->hEvent) {
		::WaitForSingleObject(m_pOLRead->hEvent, m_dwReadOLWaitTime * 10);
 
		if (!::CloseHandle(m_pOLRead->hEvent)) {
			getLastErrorAsString(true);
 			m_pOLRead->hEvent = NULL;
			return false;
		} else {
			m_pOLRead->hEvent = NULL;
		}
	}

	delete m_pOLRead;
	m_pOLRead = NULL;

	return true;
}



DWORD CMegSerialPort06ReadOL::testReadEndOlp()
{
	if (!isOpen()) return 0;
	HANDLE hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
 	if (hEvent == NULL) {
		getLastErrorAsString(true);
		return 0;
	}


#define BUF_SIZE  61 



	char inBuffer[BUF_SIZE];
	DWORD nBytesToRead = BUF_SIZE;
	DWORD dwBytesRead = 0;
	DWORD dwFileSize = GetFileSize(m_hCom, NULL);

	DWORD dwError = 0;
	LPCTSTR errMsg = NULL;

	BOOL bResult = FALSE;
	BOOL bContinue = TRUE;

	// Set up overlapped structure event. Other members are already 
	// initialized to zero.
	OVERLAPPED stOverlapped = { 0 };
	stOverlapped.hEvent = hEvent;

	// This is an intentionally brute-force loop to force the EOF trigger.
	// A properly designed loop for this simple file read would use the
	// GetFileSize API to regulate execution. However, the purpose here
	// is to demonstrate how to trigger the EOF error and handle it.

	while (bContinue) {
		// Default to ending the loop.
		bContinue = FALSE;

		// Attempt an asynchronous read operation.
		bResult = ReadFile(m_hCom,
						   inBuffer,
						   nBytesToRead,
						   &dwBytesRead,
						   &stOverlapped);

		dwError = GetLastError();

		// Check for a problem or pending operation. 
		if (!bResult) {
			switch (dwError) {

				case ERROR_HANDLE_EOF:
					{
						TRACE("\nReadFile returned FALSE and EOF condition, async EOF not triggered.\n");
						break;
					}
				case ERROR_IO_PENDING:
					{
						BOOL bPending = TRUE;

						// Loop until the I/O is complete, that is: the overlapped 
						// event is signaled.

						while (bPending) {
							bPending = FALSE;

							// Pending asynchronous I/O, do something else
							// and re-check overlapped structure.
							printf("\nReadFile operation is pending\n");

							// Do something else then come back to check. 
							//GoDoSomethingElse();
							Sleep(500);

							// Check the result of the asynchronous read
							// without waiting (forth parameter FALSE). 
							bResult = GetOverlappedResult(m_hCom,
														  &stOverlapped,
														  &dwBytesRead,
														  FALSE);

							if (!bResult) {
								switch (dwError = GetLastError()) {
									case ERROR_HANDLE_EOF:
										{
											// Handle an end of file
											TRACE("GetOverlappedResult found EOF\n");
											break;
										}

									case ERROR_IO_INCOMPLETE:
										{
											// Operation is still pending, allow while loop
											// to loop again after printing a little progress.
											TRACE("GetOverlappedResult I/O Incomplete\n");
											bPending = TRUE;
											bContinue = TRUE;
											break;
										}

									default:
										{
											// Decode any other errors codes.
											errMsg = GetErrorMessage(dwError);
											_tprintf(TEXT("GetOverlappedResult failed (%d): %s\n"),
													 dwError, errMsg);
											LocalFree((LPVOID)errMsg);
										}
								}
							} else {
								printf("ReadFile operation completed\n");

								// Manual-reset event should be reset since it is now signaled.
								ResetEvent(stOverlapped.hEvent);
							}
						}
						break;
					}

				default:
					{
						// Decode any other errors codes.
						errMsg = GetErrorMessage(dwError);
						TRACE("ReadFile GLE unhandled (%d): %s\n", dwError, errMsg);
						LocalFree((LPVOID)errMsg);
						break;
					}
			}
		} else {
			// EOF demo did not trigger for the given file.
			// Note that system caching may cause this condition on most files
			// after the first read. CreateFile can be called using the
			// FILE_FLAG_NOBUFFERING parameter but it would require reads are
			// always aligned to the volume's sector boundary. This is beyond
			// the scope of this example. See comments in the main() function.

			TRACE("ReadFile completed synchronously\n");
		}

		// The following operation assumes the file is not extremely large, otherwise 
		// logic would need to be included to adequately account for very large
		// files and manipulate the OffsetHigh member of the OVERLAPPED structure.

		stOverlapped.Offset += dwBytesRead;
		if (stOverlapped.Offset < dwFileSize)
			bContinue = TRUE;
	}

	return stOverlapped.Offset;
}
