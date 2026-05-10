#include "stdafx.h"
#include "MegSerialPort03Read.h"


CMegSerialPort03ReadSync::CMegSerialPort03ReadSync()
{
	this->m_bWaitCommEvt = false;
	this->m_sEvtW = "";

	//for receiving;
	this->m_bIsReading = false;
	this->m_sReadData = "";
	this->m_dwReadSizeCurnt = 0;
	this->m_dwReadSizeTotal = 0;
}


CMegSerialPort03ReadSync::~CMegSerialPort03ReadSync()
{
}

int CMegSerialPort03ReadSync::readMaskEvtSyn(char* pBuf, DWORD nBufSz, DWORD nEachRead)
{
	ASSERT(pBuf);
	ASSERT((nBufSz >= 1) && (nEachRead >= 1) && (nEachRead <= nBufSz));

	if (!isOpen()) return false;

	if (!SetCommMask(m_hCom, EV_RXCHAR)) {
		//Handle Error Condition
		m_sErrorLast += "SetcommMask EV_RXCHAR failed \n";
		return false;
	}

	DWORD dwReadSize = 0;
	DWORD nTotalRead = 0;
	char* pReadBuf = pBuf;
	DWORD dwEventMask = 0;

	if (WaitCommEvent(m_hCom, &dwEventMask, NULL)) { //block thread?
			do {
				if (ReadFile(m_hCom, &pReadBuf, nEachRead, &dwReadSize, NULL) != 0) {
					if (dwReadSize > 0) {
						nTotalRead += dwReadSize;
						pReadBuf += dwReadSize;// &pBuf[dwReadSize];
 					}
				} else {
					//Handle Error Condition
					m_sErrorLast += "Read error! \n";
					return nTotalRead;
 				}
			} while (dwReadSize > 0);
	} else {
		m_sErrorLast += "WaitCommEvent error! \n";
		return false;
 	}
			//Handle Error Condition
	return nTotalRead;
}

int CMegSerialPort03ReadSync::readSynEvRxc(char* pBuf, DWORD nBufSz, DWORD nEachRead)
{
	ASSERT(pBuf);
	ASSERT((nBufSz >= 1) && (nEachRead >= 1) && (nEachRead <= nBufSz));

	if (!isOpen()) return false;

	if (FALSE == SetCommMask(m_hCom, EV_RXCHAR)) {
 		m_sErrorLast += "SetcommMask EV_RXCHAR failed \n";
		return false;
	}

	DWORD dwReadSize = 0;
	DWORD nTotalRead = 0;
	char* pReadBuf = pBuf;
	DWORD dwEventMask = 0;

	if (FALSE == WaitCommEvent(m_hCom, &dwEventMask, NULL)) {
		m_sErrorLast += "WaitCommEvent error! \n";
		return false;
	}


	do {
		if (ReadFile(m_hCom, &pReadBuf, nEachRead, &dwReadSize, NULL) != 0) {
			if (dwReadSize > 0) {
				nTotalRead += dwReadSize;
				pReadBuf += dwReadSize;// &pBuf[dwReadSize];
			}
		} else {
			//Handle Error Condition
			m_sErrorLast += "Read error! \n";
			return nTotalRead;
		}
	} while (dwReadSize > 0);

	//Handle Error Condition
	return nTotalRead;
}


int CMegSerialPort03ReadSync::readSyn(LPVOID pBuf, DWORD dwToRead, DWORD& dwRead, int bSilent)
{
	ASSERT(pBuf);

	if (!isOpen()) return false;
	if (!isOpenSyn()) return false;
	if (dwToRead <= 0) return false;

	//avoid block;
	struct _COMSTAT status;
	unsigned long   etat = 0;
	status.cbInQue = 0;
	if (!ClearCommError(m_hCom, &etat, &status)) return false;
	if (status.cbInQue <= 0) return false;

	//read data;
	dwRead = 0;
	BOOL bReadStat = ReadFile(m_hCom, pBuf, dwToRead, &dwRead, NULL);//synchronized, no OVERLAPPED STRUCTURE

	if (!bReadStat) {
		if (bSilent) {
			TRACE("Read serial port failed! \n");
		} else {
			AfxMessageBox(_T("Read serial port failed!"));
		}
		return FALSE;
	}
	
	return TRUE; //Sync write serial
}

int CMegSerialPort03ReadSync::readSynChar(char*  pBuf, DWORD dwToRead, DWORD& dwRead, int bSilent)
{
	ASSERT(pBuf);

	if (!isOpen()) return false;
	if (!isOpenSyn()) return false;
	if (dwToRead <= 0) return false;

	//avoid block;
	struct _COMSTAT status;
	unsigned long   etat = 0;
	status.cbInQue = 0;
	if (!ClearCommError(m_hCom, &etat, &status)) return false;
	if (status.cbInQue <= 0) return false;

	//read the data;
	BOOL bReadStat = ReadFile(m_hCom, pBuf, dwToRead, &dwRead, NULL);//synchronized, no OVERLAPPED STRUCTURE

	if (!bReadStat) {
		if (bSilent) {
			TRACE("Read serial port failed! \n");
		} else {
			AfxMessageBox(_T("Read serial port failed!"));
		}
		return FALSE;
	}
	
	return TRUE; //Sync write serial
}

int CMegSerialPort03ReadSync::readSyn1Char(char &Achar, int bSilent)
{
 	if (!isOpen()) return false;
	if (!isOpenSyn()) return false;

	//avoid block;
	struct _COMSTAT status;
	unsigned long   etat = 0;
	status.cbInQue = 0;
	if (!ClearCommError(m_hCom, &etat, &status)) return false;
	if (status.cbInQue <= 0) return false;


	//read data;
	DWORD dwRead = 0;
	BOOL bReadStat = ReadFile(m_hCom, &Achar, 1, &dwRead, NULL);//synchronized, no OVERLAPPED STRUCTURE

	if (!bReadStat) {
		if (bSilent) {
			TRACE("Read serial port failed! \n");
		} else {
			AfxMessageBox(_T("Read serial port failed!"));
		}
		return FALSE;
	}
	
	return TRUE; //Sync write serial
}


CString CMegSerialPort03ReadSync::readSynAll2StrW()
{

	if (!isOpen()) return CString();

	struct _COMSTAT status;
	unsigned long   etat=0;
	DWORD dwReadSize = 0;
	DWORD nTotalRead = 0;
	CString sAllData;
	do {
		status.cbInQue = 0;
 		if (ClearCommError(m_hCom, &etat, &status)) {
			if (status.cbInQue > 0) {
				memset(m_chReadBuffer, 0, sizeof(m_chReadBuffer));
				if (ReadFile(m_hCom, &m_ucReadBuffer, COM_READ_BUF_SZ, &dwReadSize, NULL) != 0) {
					if (dwReadSize > 0) {
						nTotalRead += dwReadSize;
						sAllData += CString(m_chReadBuffer);
					}
				} else {
					//Handle Error Condition
					m_sErrorLast += "Read error! \n";
					return sAllData;
				}
			}
		} else {
			status.cbInQue = 0;
		}

	} while ((dwReadSize > 0) && (status.cbInQue > 0));

	return sAllData;

	/*
	//this code will block the thread!!!

	if (FALSE == SetCommMask(m_hCom, EV_RXCHAR)) {
		m_sErrorLast += "SetcommMask EV_RXCHAR failed \n";
		return s;
	}


 	DWORD dwEventMask = 0;

	if (FALSE == WaitCommEvent(m_hCom, &dwEventMask, NULL)) {
		m_sErrorLast += "WaitCommEvent error! \n";
		return s;
	}
 	*/
}

CStringA CMegSerialPort03ReadSync::readSynAll2StrA()
{

	if (!isOpen()) return CStringA();

	struct _COMSTAT status;
	unsigned long   etat;
	DWORD nToRead = 0;
	DWORD dwReadSize = 0;
	DWORD nTotalRead = 0;
	CStringA sAllData;
	memset(m_chReadBuffer, 0, COM_READ_BUF_SZ);
	do {

		if (ClearCommError(m_hCom, &etat, &status)) {
			if (status.cbInQue > 0) {
				nToRead = status.cbInQue;
				if (nToRead > COM_READ_BUF_SZ) nToRead = COM_READ_BUF_SZ;
				if (ReadFile(m_hCom, &m_chReadBuffer, nToRead, &dwReadSize, NULL) != 0) {
					if (dwReadSize > 0) {
						nTotalRead += dwReadSize;
						sAllData += CStringA(m_chReadBuffer);
						memset(m_chReadBuffer, 0, COM_READ_BUF_SZ);
						//TRACE(CStringA(m_chReadBuffer) + "\n");
					}
				} else {
					//Handle Error Condition
					m_sErrorLast += "Read error! \n";
					return sAllData;
				}
			}
		} else {
			status.cbInQue = 0;
		}

	} while ((dwReadSize > 0) && (status.cbInQue > 0));

	return sAllData;


	//CStringA s;

	//if (!isOpen()) return s;

	//if (FALSE == SetCommMask(m_hCom, EV_RXCHAR)) {
	//	m_sErrorLast += "SetcommMask EV_RXCHAR failed \n";
	//	return s;
	//}


 //	DWORD dwEventMask = 0;

	//if (FALSE == WaitCommEvent(m_hCom, &dwEventMask, NULL)) {
	//	m_sErrorLast += "WaitCommEvent error! \n";
	//	return s;
	//}


	//DWORD dwReadSize = 0;
	//DWORD nTotalRead = 0;
	//memset(m_chReadBuffer, 0, sizeof(m_chReadBuffer));
	//char* pReadBuf = m_chReadBuffer;
	//do {
	//	if (ReadFile(m_hCom, &m_ucReadBuffer, COM_READ_BUF_SZ, &dwReadSize, NULL) != 0) {
	//		if (dwReadSize > 0) {
	//			nTotalRead += dwReadSize;
	//			pReadBuf += dwReadSize;// &pBuf[dwReadSize];
	//			if (nTotalRead >= COM_READ_BUF_SZ) {
	//				s += CStringA(m_chReadBuffer);
	//				memset(m_chReadBuffer, 0, sizeof(m_chReadBuffer));
	//				pReadBuf = m_chReadBuffer;
	//			}
	//		}
	//	} else {
	//		//Handle Error Condition
	//		m_sErrorLast += "Read error! \n";
	//		s += CStringA(m_chReadBuffer);
	//		return s;
	//	}
	//} while (dwReadSize > 0);

	//s += CStringA(m_chReadBuffer);
	//return s;
}

CStringA CMegSerialPort03ReadSync::readSynWaitAll2StrA(DWORD nCkTime, DWORD nTotalTime)
{
	CStringA sAll;
	if (!isOpenSyn()) return sAll;

	if (nCkTime < 1) nCkTime = 1;

	DWORD nPad = nTotalTime%nCkTime;
	sAll = readSynAll2StrA();
	if (!sAll.IsEmpty()) return sAll;

	//no data, need to wait and read;
	DWORD nWaitTime = 0;
	if (nPad > 0) {
		Sleep(nPad); nWaitTime += nPad;
		sAll = readSynAll2StrA();
		if (!sAll.IsEmpty()) return sAll;
	}
	do {
		Sleep(nCkTime); nWaitTime += nCkTime;
		sAll = readSynAll2StrA();
		if (!sAll.IsEmpty()) return sAll;
	} while (nWaitTime < nTotalTime);

	//waiting too long, still no data?
 	return sAll;
}

DWORD CMegSerialPort03ReadSync::readSynEeg(unsigned char* pBuf, DWORD &nPos, unsigned int nMax)
{
	ASSERT(pBuf);
	if (!isOpenSyn()) return 0;
	//if (m_hCom == INVALID_HANDLE_VALUE) return(FALSE);

	DWORD dwBytesTransferred = 0;
	struct _COMSTAT status;
	unsigned long   etat;

	if (ClearCommError(m_hCom, &etat, &status)) {
		dwBytesTransferred = status.cbInQue;
	}

	if (dwBytesTransferred > 0) {
		DWORD dwRead = 0;
		if (dwBytesTransferred + nPos >= nMax) {
			dwBytesTransferred = nMax - nPos;
		}
		if (ReadFile(m_hCom, pBuf + nPos, dwBytesTransferred, &dwRead, 0)) {
			nPos += dwRead;
			return dwRead;
		} else {
			getLastErrorAsString(true);
			return 0;
		}
 	}

	return 0;// ((int)dwBytesTransferred);
}

DWORD CMegSerialPort03ReadSync::readSynEegWait(unsigned char* pBuf, DWORD& nPos, DWORD nMax, DWORD nCkTime, DWORD nTotalTime)
{
	if (nCkTime < 1) nCkTime = 1;

	DWORD nPad = nTotalTime%nCkTime;
	DWORD nR = readSynEeg(pBuf, nPos, nMax);
	if (nR > 0) return nR;

	//no data, need to wait and read;
	DWORD nWaitTime = 0;
	if (nPad > 0) {
		Sleep(nPad); nWaitTime += nPad;
		nR = readSynEeg(pBuf, nPos, nMax);
		if (nR > 0) return nR;
	}
	do{ 
		Sleep(nCkTime); nWaitTime += nCkTime;
		nR = readSynEeg(pBuf, nPos, nMax);
		if (nR > 0) return nR;
	} while (nWaitTime < nTotalTime);
	 
	//waiting too long, still no data?
	return 0;

	//for (DWORD t = nPad; t <= nTotalTime; t += nWaitTime) {
}

int CMegSerialPort03ReadSync::readSynEeg1Char(unsigned char& aChar, int bSilent)
{
 
	if (!isOpen())return false;
	if (m_hCom == INVALID_HANDLE_VALUE) return(FALSE);

	DWORD dwBytesTransferred = 0;
	struct _COMSTAT status;
	unsigned long   etat;

	if (ClearCommError(m_hCom, &etat, &status)) {
		dwBytesTransferred = status.cbInQue;
	}

	DWORD dwRead = 0;
	if (dwBytesTransferred > 0) {
		BOOL bReadStat = ReadFile(m_hCom, &aChar, 1, &dwRead, NULL);//synchronized, no OVERLAPPED STRUCTURE
		if (!bReadStat) {
			if (bSilent) {
 				TRACE("Read port 1 char  failed! \n");
			} else {
				AfxMessageBox(_T("Read serial port 1 char failed!"));
			}
			return FALSE;
		}
	}

	return dwRead;
}

int CMegSerialPort03ReadSync::testSynReadEnd()
{
	if (!isOpen()) return false;

	// Attempt a synchronous read operation.
	DWORD nBytesToRead = 1024, nBytesRead = 0;
	char   inBuffer[1024];
	BOOL bResult = ReadFile(m_hCom, inBuffer, nBytesToRead, &nBytesRead, NULL);

	// Check for eof.
	if (bResult &&  nBytesRead == 0) {// at the end of the file
		return true;
	}

	return true;
}


int CMegSerialPort03ReadSync::cancelReadSyn()
{
	if (!isOpenSyn()) return false;

	BOOL nR = CancelSynchronousIo(m_hCom);

	if (!nR) {
		getLastErrorAsString(true);
	}

	return nR;
}
