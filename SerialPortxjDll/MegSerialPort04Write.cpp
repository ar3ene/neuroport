#include "stdafx.h"
#include "MegSerialPort04Write.h"


CMegSerialPort04WritSync::CMegSerialPort04WritSync()
{
	//for sending;
	this->m_bIsWriting = false;
	this->m_bStopWriting = false;
	this->m_sWriteData = "";
	this->m_dwWriteSizeCurnt = 0;
	this->m_dwWriteSizeTotal = 0;
	this->m_dwWriteOLWaitTime = 100;
	//::memset(&this->m_OLWrite, 0, sizeof(this->m_OLWrite));
}


CMegSerialPort04WritSync::~CMegSerialPort04WritSync()
{
	//this->writeEventHandleClose();

}

int CMegSerialPort04WritSync::writeSynCmdC(const char* pData, DWORD dwSz)
{
	if (!isOpenSyn()) return false;

	DWORD dwNumberOfBytesWritten = 0;

	if (WriteFile(m_hCom, pData, dwSz, &dwNumberOfBytesWritten, NULL) != 0) {
		if (dwNumberOfBytesWritten == dwSz) return dwNumberOfBytesWritten;

	} else {
		getLastErrorAsString(true);//	TRACE("write char command error \n");
		return 0;
	}
	return 0;
}

int CMegSerialPort04WritSync::writeSynWaitCmdC(const char* pData, DWORD dwSz, DWORD nWait)
{
	int nR = writeSynCmdC(pData, dwSz);
	if ((nR <= 0) && (nWait > 0)) {
		Sleep(nWait);
		nR = writeSynCmdC(pData, dwSz);
	}
	 
	return nR;
}

int CMegSerialPort04WritSync::writeSynCmdUc1(const unsigned char uCmd)
{
	if (!isOpenSyn()) return false;

	DWORD dwWritten;
	int nR = WriteFile(m_hCom, &uCmd, 1, &dwWritten, 0);
	if (0 != nR) {
		if ((int)dwWritten == 1) {
			return true;
		}
	}

	return FALSE;

}

int CMegSerialPort04WritSync::writeSynWaitCmdUc1(const unsigned char uCmd, DWORD nWait)
{
	int nR = writeSynCmdUc1(uCmd);
	if( (nR <= 0) && (nWait > 0)){
		Sleep(nWait);
		nR = writeSynCmdUc1(uCmd);
	}

	return nR;

}

int CMegSerialPort04WritSync::writeSynCmdUca(unsigned char* pData, unsigned int nLen)
{
	if (!isOpenSyn()) return false;
	DWORD dwWritten;
	int nR = WriteFile(m_hCom, pData, nLen, &dwWritten, 0);
	if (0 != nR) {
		if ((int)dwWritten == nLen) {
			return true;
		}
	}

	return FALSE;

	//DWORD dwWritten;
	//if (!WriteFile(m_hCom, pData, nLen, &dwWritten, 0)
	//	|| ((int)dwWritten != nLen)) {
	//	return(FALSE);
	//}

	//return(TRUE);

}

int CMegSerialPort04WritSync::writeSynWaitCmdUca(unsigned char* pData, unsigned int nLen, DWORD nWait)
{
	int nR = writeSynCmdUca(pData, nLen);

	if ((nR <= 0) && (nWait > 0)) {
		Sleep(nWait);
		nR = writeSynCmdUca(pData, nLen);
	}

	return nR;

}


int CMegSerialPort04WritSync::writeSynData(char* pData, DWORD dwSz, DWORD nEachSend)
{
	if (!isOpenSyn()) return false;

	unsigned long dwNumberOfBytesSent = 0;

	while (dwNumberOfBytesSent < dwSz /*size of the buffer pszBuf*/) {
		unsigned long dwNumberOfBytesWritten=0;

		if (WriteFile(m_hCom, &pData[dwNumberOfBytesSent], nEachSend, &dwNumberOfBytesWritten, NULL) != 0) {
			if (dwNumberOfBytesWritten > 0) {
				dwNumberOfBytesSent += dwNumberOfBytesWritten;
			} else {
 				//Handle Error Condition
				m_sErrorLast += "send 0 char \n";
			}
		} else {
 			//Handle Error Condition
			m_sErrorLast += "Write file error  \n";
			return dwNumberOfBytesSent;
		}
	}

	return dwNumberOfBytesSent;
}


int CMegSerialPort04WritSync::writeSynStd(LPVOID pBuf, DWORD dwToWrite, DWORD& dwWritten, int bSilent)
{
	ASSERT(pBuf);

 	if (!isOpenSyn()) return false;
	if (dwToWrite <= 0) return false;

	BOOL bWriteStat = WriteFile(m_hCom, pBuf, dwToWrite, &dwWritten, NULL); //no overlapped;

	if(!bWriteStat) { 
		if (bSilent) {
			getLastErrorAsString(true);
			TRACE("Write serial port failed! \n");
		} else {
			AfxMessageBox(_T("Write serial port failed!"));
		}
		return FALSE;
	}

	return true;
}


int CMegSerialPort04WritSync::writeSynPro(LPVOID* pBuf, DWORD dwToWrite, DWORD nEachWrite, DWORD& nTotalWritten, int bSilent)
{
	if (!isOpenSyn()) return false;

	nTotalWritten = 0;
	unsigned char* pcBuf = (unsigned char*)pBuf;

	unsigned long dwNumberOfBytesSent = 0;
	while (dwNumberOfBytesSent < dwToWrite ) {/*size of the buffer pszBuf*/
		unsigned long dwNumberOfBytesWritten;

		if (WriteFile(m_hCom, &pcBuf[dwNumberOfBytesSent], nEachWrite, &dwNumberOfBytesWritten, NULL) != 0) {
			if (dwNumberOfBytesWritten > 0) {
				dwNumberOfBytesSent += dwNumberOfBytesWritten;

			} else {
				//Handle Error Condition
				if (bSilent) {
					TRACE("Write 0 byte?! \n");
				} else {
					AfxMessageBox(_T("Write 0 byte?!"));
				}
			}
		} else {
			if (bSilent) {
				TRACE("Write error \n");
			} else {
				AfxMessageBox(_T("Write error!"));
			}
		}
	}

	return true;
}


int CMegSerialPort04WritSync::canceldWriteSyn()
{
	if (!isOpenSyn()) return false;

	BOOL nR = CancelSynchronousIo(m_hCom);

	if (!nR) {
		 getLastErrorAsString(true);
 	}

	return nR;
}
