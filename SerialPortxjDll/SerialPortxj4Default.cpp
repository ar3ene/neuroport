// SerialPortxj4Default.cpp: implementation of the CSerialPortxj4Write class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj4Default.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CSerialPortxj4Write::CSerialPortxj4Write()
{
	//for sending;
	this->m_bIsWriting = false;
	this->m_bStopWriting = false;
	this->m_sWriteData="";
	this->m_dwWriteSizeCurnt = 0;
	this->m_dwWriteSizeTotal = 0;
	this->m_dwWriteWaitOLTime = 100;
	::memset(&this->m_OLWrite,0,sizeof(this->m_OLWrite));


}

CSerialPortxj4Write::~CSerialPortxj4Write()
{
	this->writeEventHandleClose();
}

int CSerialPortxj4Write::writeFile()
{

	//check condition;
	if(this->m_bIsWriting){
		::AfxMessageBox(_T("The port is writing, please stop first!"));
		return false;
	}
	if(!this->isSerialPortOpening()){
		::AfxMessageBox(_T("Please open port first"));
		return false;
	}
	this->m_sWriteData.Empty();

	//open file;
	static TCHAR szFilter[] = _T("Text Files(*.txt)|*.txt|All Files(*.*)|*.*||");

	CFileDialog FileDlg( TRUE, NULL, NULL, OFN_FILEMUSTEXIST, szFilter );

	if( FileDlg.DoModal() != IDOK ) return false;

	CString path = FileDlg.GetFileName();
	CString strName = FileDlg.GetFileName();
	
	CFile file;
	CString s;
	try{
		if(!file.Open(path,CFile::modeRead | CFile::shareDenyNone)){
			s.Format(_T("Open file:%s error"), strName);
			AfxMessageBox(s);
			return false;
		}

		DWORD dwLength = file.GetLength();
		LPVOID p = m_sWriteData.GetBuffer(dwLength+1);
		DWORD dwRead = file.Read(p,dwLength);
		this->m_sWriteData.GetBufferSetLength(dwRead+1); 
		m_sWriteData.ReleaseBuffer();
		file.Close();//close file;

		writeString2Port();////
		/*
		DWORD dwLength = 1024;// file.GetLength();
		DWORD dwRead = 0;
		do{
		}while(dwRead==dwLength);
		*/

	}catch(...){
		file.Close();
		s.Format(_T("Read file:%s error"),strName);
		::AfxMessageBox(s);
		return false;
	}


	return true;

}

int CSerialPortxj4Write::writeEventHandleOpen()
{
	if(!this->isSerialPortOpening()){
		return false;
	}
	if(this->m_OLWrite.hEvent == NULL){
		//init m_OLWrite;
		::memset(&this->m_OLWrite,0,sizeof(this->m_OLWrite));

		this->m_OLWrite.hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);//false is nonsignal state;
		if(this->m_OLWrite.hEvent == NULL){
			this->m_sErrorLast.Format(_T("Create write ol evt err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	}else{
		if(!::ResetEvent(this->m_OLWrite.hEvent)){;//nonsignaled state = false;
			this->m_sErrorLast.Format(_T("Reset write event err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	}
	return true;

}

int CSerialPortxj4Write::writeEventHandleClose(void)
{
	if(!this->m_OLWrite.hEvent) return true;

	if(!::CloseHandle(this->m_OLWrite.hEvent)){
		this->m_sErrorLast = "Close send string handle error \n";
		TRACE(this->m_sErrorLast);
		this->m_OLWrite.hEvent = NULL;
		return false;
	}else{
		this->m_OLWrite.hEvent = NULL;
	}

	return true;
}


int CSerialPortxj4Write::writeString2Port()
{
	//check condition;
	if(this->m_bIsWriting){
		::AfxMessageBox(_T("The port is writing, please stop first!"));
		return false;
	}
	if(!this->isSerialPortOpening()){
		::AfxMessageBox(_T("Please open port first"));
		return false;
	}
	//issue write;
	this->m_dwWriteSizeTotal = (DWORD)this->m_sWriteData.GetLength(); 
	if(this->m_dwWriteSizeTotal <= 0){
		::AfxMessageBox(_T("No data for writing"));
		return false;
	}
	this->m_dwWriteSizeCurnt = 0;
	if(!this->m_OLWrite.hEvent){
		if(!this->writeEventHandleOpen()){	//prepare for writing data to port;
			return false;
		}
	}else{
		if(!::ResetEvent(this->m_OLWrite.hEvent)){;//nonsignaled state = false;
			this->m_sErrorLast.Format(_T("Reset read event err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	}
	BOOL r=true;
	if(!WriteFile(this->m_hCom,m_sWriteData,m_dwWriteSizeTotal, &m_dwWriteSizeCurnt, &this->m_OLWrite)){
		DWORD dwWriteErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwWriteErr){
			this->m_sErrorLast.Format(_T("Send string to serial port failed without wait: %d \n"),dwWriteErr);
			TRACE(this->m_sErrorLast);
			r = false;
		}else {
			r = this->writeWait2end(this->m_dwWriteWaitOLTime);
		}
	}
	if(!::SetEvent(this->m_OLWrite.hEvent)){
		this->writeEventHandleClose();//close handle;
	}
	//TRACE(_T("end:write string:%d  %d \n"), m_dwWriteSizeTotal, m_dwWriteSizeCurnt);
	return r;
}

int CSerialPortxj4Write::writeWait2end(DWORD dwTime)
{
	this->m_bStopWriting = false;
	this->m_bIsWriting = true;
	BOOL bError = false;
	do{
		DWORD dwWFSO = ::WaitForSingleObject(this->m_OLWrite.hEvent,dwTime);//at least 10 ms for write;
		switch(dwWFSO){
			case WAIT_OBJECT_0://handle signaled;
				if(!::GetOverlappedResult(this->m_hCom, &m_OLWrite, &this->m_dwWriteSizeCurnt, FALSE)){
					this->m_sErrorLast.Format(_T("waitWriteResult2End results error:%d\n"), ::GetLastError());
					bError = true;
				}else{
					this->m_sErrorLast = "waitTrig2SendEnd ok \n";
					this->m_bStopWriting = true;
				}
				break;
			case WAIT_TIMEOUT: //wait time out;
				TRACE(_T("send total: %d  send current:%d \n"), this->m_dwWriteSizeTotal,this->m_dwWriteSizeCurnt);
				break;
			default:
				this->m_sErrorLast.Format(_T("writeWait2end failed: written size:%d error:%d \n"),m_dwWriteSizeCurnt, ::GetLastError());
				bError = true;
				break;
		}

	}while((!this->m_bStopWriting) && (!bError));

	this->m_bIsWriting = false;
	return bError;;
}

int CSerialPortxj4Write::putChars(TCHAR* pszString, unsigned long ulLen)
{
	OVERLAPPED	osWrite = {0};
	DWORD	dwResult  = 0;
	unsigned long ulBytesWritten = 0;
	BOOL bRes = FALSE;
	int nRet = 0;
	if(this->m_hCom == INVALID_HANDLE_VALUE ) return false;
	
	/* Create the overlapped event. Must be closed before exiting */
	/* to avoid a handle leak. */
	osWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if( osWrite.hEvent == NULL ){
	   	return COMM_ERROR_CREATEEVENT;
	}
	
	/* Issue write operation */
 	if( !WriteFile(m_hCom, pszString, ulLen, &ulBytesWritten, &osWrite) ){
		if( GetLastError() != ERROR_IO_PENDING ){
			nRet = COMM_ERROR_WRITE; 
			bRes = FALSE; /* write failed, report error */
		} else{
			/* Write is pending */
			dwResult = WaitForSingleObject(osWrite.hEvent, INFINITE); 
			switch(dwResult){
			case WAIT_OBJECT_0:
				if( !GetOverlappedResult(m_hCom, &osWrite, &ulBytesWritten, FALSE)){
					nRet = COMM_ERROR_GETOVERLAPPED;
					bRes = FALSE;
				}else{
					if (ulBytesWritten == ulLen){
						bRes = TRUE;
					}else{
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
    }else{
		/* WriteFile completed immediately */
		if (ulBytesWritten == ulLen){
			bRes = TRUE;
		}else{
			nRet = COMM_ERROR_WRITETIMEOUT;
			bRes = FALSE;//write operation timed out, abort.
		} /* else */
	} /* else */

	CloseHandle(osWrite.hEvent);

	if (bRes == TRUE){
		return ulBytesWritten;
	}else{
		return nRet; 
	}
}

int CSerialPortxj4Write::putChar(TCHAR uch)
{
	int nRes = 0;
	TCHAR szString[1];
	szString[0] = uch;
	nRes = this->putChars(szString, 1);
	if (nRes < 0)
		return nRes;
	else
		return COMM_OK;
}
