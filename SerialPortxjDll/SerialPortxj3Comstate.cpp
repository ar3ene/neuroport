// SerialPortxj3Comstate.cpp: implementation of the CSerialPortxj3Read class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj3Comstate.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxj3Read::CSerialPortxj3Read()
{
	this->m_bWaitCommEvt = false;
	this->m_sEvtW = "";

	//for receiving;
	this->m_bIsReading = false;
	this->m_sReadData ="";
	this->m_dwReadSizeCurnt = 0;
	this->m_dwReadSizeTotal = 0;
	this->m_dwReadWaitOLTime = 100;
	::memset(&this->m_OLRead,0,sizeof(this->m_OLRead));


}

CSerialPortxj3Read::~CSerialPortxj3Read()
{
}

int CSerialPortxj3Read::readWait2end(DWORD dwTime)
{
	this->m_bStopReading = false;
	this->m_bIsReading = true;
	BOOL bError = false;
	do{
		DWORD dwWFSO = ::WaitForSingleObject(this->m_OLRead.hEvent,dwTime);//at least 10 ms for write;
		switch(dwWFSO){
		case WAIT_OBJECT_0://handle signaled;
			if(!::GetOverlappedResult(this->m_hCom, &m_OLRead, &this->m_dwReadSizeCurnt, FALSE)){
				this->m_sErrorLast.Format(_T("waitWriteResult2End results error:%d\n"), ::GetLastError());
				bError = true;
			}else{
				this->m_sErrorLast = "waitTrig2SendEnd ok \n";
				this->m_bStopReading = true;
			}
			break;
		case WAIT_TIMEOUT: //wait time out;
			TRACE(_T("Read total: %d  read current:%d \n"), this->m_dwReadSizeTotal,this->m_dwReadSizeCurnt);
			break;
		default:
			this->m_sErrorLast.Format(_T("readWait2end failed: error:%d \n"),::GetLastError());
			bError = true;
		}

	}while((!this->m_bStopReading) && (!bError)); 
	this->m_bIsReading = false;
	//TRACE(this->m_sErrorLast);
	return bError;;
}


int CSerialPortxj3Read::readEventHandleOpen()
{
	//check condition;
	if(!this->isSerialPortOpening()){
		return false;
	}
	
	if(this->m_OLRead.hEvent == NULL){
		//init m_OLReading;
		::memset(&this->m_OLRead,0,sizeof(this->m_OLRead));

		this->m_OLRead.hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
		if(this->m_OLRead.hEvent == NULL){
			this->m_sErrorLast.Format(_T("Create read port OL event err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	}else{
		if(!::ResetEvent(this->m_OLRead.hEvent)){;//nonsignaled state = false;
			this->m_sErrorLast.Format(_T("Reset read event err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	}
	return true;

}
int CSerialPortxj3Read::readEventHandleClose(void)
{
	if(!this->m_OLRead.hEvent) return true;

	if(!::CloseHandle(this->m_OLRead.hEvent)){
		this->m_sErrorLast = "Close send string handle error \n";
		TRACE(this->m_sErrorLast);
		this->m_OLRead.hEvent = NULL;
		return false;
	}else{
		this->m_OLRead.hEvent = NULL;
	}

	return true;
}


int CSerialPortxj3Read::readPort2string()
{
	//check condition;
	if(this->m_bIsReading){
		::AfxMessageBox(_T("The port is reading, please stop first!"));
		return false;
	}
	if(!this->isSerialPortOpening()){
		::AfxMessageBox(_T("Please open port first"));
		return false;
	}
	// Issue read operation.
	if(!this->m_OLRead.hEvent){
		if(!readEventHandleOpen()){
			return false;
		}
	}else{
		if(!::ResetEvent(this->m_OLRead.hEvent)){;//nonsignaled state = false;
			this->m_sErrorLast.Format(_T("Reset read event err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
	}

	BOOL r = true;
	//check how many bytes in the input buffer;
	if(this->getComStat()){
		this->m_dwReadSizeTotal = this->m_comStat.cbInQue;
		if(this->m_dwReadSizeTotal <= 0){
			return false; //no data;
		}
	}else{
		return false;
	}

	this->m_dwReadSizeCurnt = 0;
	char* buff = (char*) malloc(m_dwReadSizeTotal+1);
	ASSERT(buff != NULL);
	buff[m_dwReadSizeTotal] = 0;
	if (!::ReadFile(this->m_hCom, buff,m_dwReadSizeTotal, &m_dwReadSizeCurnt, &this->m_OLRead)) {
		if(GetLastError() != ERROR_IO_PENDING){
			r = false;
		}else{
			this->m_bIsReading = true;
			r = this->readWait2end(m_dwReadWaitOLTime);
		}
	}

	CString st;
	//this->m_sReadData.Format(_T("%s"),buff);// += s;
	st.Format(_T("%s"),buff);// += s;
	this->m_sReadData += st;
	//TRACE(_T("%s \n"), this->m_sReadData);
	free(buff);
	
	if(!::SetEvent(this->m_OLRead.hEvent)){
		this->readEventHandleClose();
	};
//	TRACE(this->m_sReadData);

	return r;
}

int CSerialPortxj3Read::readPort2File()
{
	//check condition;
	if(!this->readPort2string()){
		::AfxMessageBox(_T("Read port error!"));
		return false;
	}
	const int nLength = this->m_sReadData.GetLength();
	if(nLength <= 0){
		::AfxMessageBox(_T("No port data!"));
		return false;
	}
 
	//open file;
	static TCHAR szFilter[] = _T("Text Files(*.txt)|*.txt|All Files(*.*)|*.*||");

	CFileDialog FileDlg( FALSE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter );

	if( FileDlg.DoModal() != IDOK ) return false;

	CString path = FileDlg.GetFileName();

	//check file end;
	int ipl = path.GetLength();
	if(path.Find(_T(".txt"),ipl-4) == -1){
		path += ".txt";
	}

	CString strName = FileDlg.GetFileName();
	
	CFile file;
	CString s;
	try{
		if(!file.Open(path,CFile::modeReadWrite|CFile::modeCreate)){
			s.Format(_T("Open file:%s error"), strName);
			AfxMessageBox(s);
			return false;
		}
		LPVOID p = m_sReadData.GetBuffer(nLength);//(dwLength+1);
		file.Write(p,(UINT)nLength);
		file.Flush();
		file.Close();

		m_sReadData.ReleaseBuffer();

	//	b = writeString2Port();//
	}catch(...){
		file.Close();
		s.Format(_T("Read file:%s error"),strName);
		::AfxMessageBox(s);
		return false;
	}


	return true;

}

int CSerialPortxj3Read::getChars(TCHAR* pszString, unsigned long ulMaxLen)
{
	OVERLAPPED		osRead = {0};
			

	DWORD		dwResult = 0,
				dwRead   = 0,
				dwErrors = 0;  
	
	unsigned long ulBytesRead   = 0,
				ulBytesToRead = 0;

	COMSTAT		comStat = {0};

	BOOL		bWaitingOnRead = FALSE,
				bRes = FALSE;
	int	  nRet = 0;

	if( m_hCom == INVALID_HANDLE_VALUE )
		return COMM_NOT_INITIALIZED;

	if( !ClearCommError( m_hCom, &dwErrors, &comStat ))
		return COMM_NOT_PRESENT;

	if( comStat.cbInQue < ulMaxLen)
		ulBytesToRead = comStat.cbInQue;
	else
		ulBytesToRead = ulMaxLen;

	/* Create the overlapped event. Must be closed before exiting */
	/* to avoid a handle leak. */
	osRead.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if( osRead.hEvent == NULL )
	   	return COMM_ERROR_CREATEEVENT;

	/* issue read operation */
	if (!bWaitingOnRead){
		/* Issue read operation */
		if( !ReadFile(m_hCom, pszString, ulBytesToRead, &ulBytesRead, &osRead) ){
			if( GetLastError() != ERROR_IO_PENDING ){
				nRet = COMM_ERROR_READ;
				bRes = FALSE; /* read failed, report error */
			}else{ /* if */
				bWaitingOnRead = TRUE;
			}
		}else{ /* if */
			/* read completed immediately */
			bRes = TRUE;
		} /* else */
	} /* if */

	//detection of completion
	if (bWaitingOnRead){
		dwResult = WaitForSingleObject(osRead.hEvent, 1000); // 1 second time-out
		switch(dwResult){
		case WAIT_OBJECT_0:
			if( !GetOverlappedResult(m_hCom, &osRead, &dwRead, FALSE)){
				nRet = COMM_ERROR_GETOVERLAPPED;
				bRes = FALSE; // error in communication, report error
			}else{ /* if */
				bRes = TRUE;
			}
			//Reset flag so that another operation can be issued
			bWaitingOnRead = FALSE;
			break;

		case WAIT_TIMEOUT:
			nRet = COMM_ERROR_WAITTIMEOUT;
			break; // operation is not completed yet

		default:
			nRet = COMM_ERROR_WAIT;
			bRes = FALSE; // error in the waitForSingleObject, abort.
			break;
		} /* switch */
	} /* if */

	CloseHandle(osRead.hEvent);

	if (bRes == TRUE)
		return ulBytesRead;
	else
		return nRet;
}

int CSerialPortxj3Read::getChar(void)
{
	int nRetChar = COMM_NO_DATA;

	if( !m_nNumBytes ){
		m_nNumBytes = this->getChars( m_gruchInputBuffer, NDI_READ_BUFFER_SIZE );
		m_nIndexBuffer = 0;
	} /* if */

	if( m_nNumBytes > 0 ){
		nRetChar = m_gruchInputBuffer[m_nIndexBuffer];
		m_nIndexBuffer++;
		m_nNumBytes--;
	} /* if */

	return nRetChar;
}

int CSerialPortxj3Read::charsAvailable(void)
{
	/* 
	 * to get the number of avalable chararacters .
	*/
	if( !m_nNumBytes ){
		m_nNumBytes = this->getChars( m_gruchInputBuffer, NDI_READ_BUFFER_SIZE );
		m_nIndexBuffer = 0;
	}
	return m_nNumBytes;
}
