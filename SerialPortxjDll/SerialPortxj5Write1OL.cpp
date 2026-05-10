// SerialPortxj5Write1OL.cpp: implementation of the CSerialPortxj5Write1OL class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj5Write1OL.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CSerialPortxj5Write1OL::CSerialPortxj5Write1OL()
{

}

CSerialPortxj5Write1OL::~CSerialPortxj5Write1OL()
{

}

int CSerialPortxj5Write1OL::writeBufferN()
{
	if(!this->initWritEvt()) return false;

	//issue write;
	if(!WriteFile(m_hCom,m_writeDataSets.m_pWriteBuff, m_dwToWrite, &m_dwWritten, &m_olWrite)){
		DWORD dwWriteErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwWriteErr){
			CString temp;
			temp.Format(_T("Serial port write file err:%d\n"), dwWriteErr);
			::AfxMessageBox(temp);
			this->m_bWriteRst = false;
		}
		else 
		this->getWriteResult2End();
	}
	else
		this->m_bWriteRst = true;

	::CloseHandle(m_olWrite.hEvent);

	return m_bWriteRst;
}

int CSerialPortxj5Write1OL::waitWriteResult2End()
{
	//else write is pending
	DWORD dwWFSO = ::WaitForSingleObject(m_olWrite.hEvent, INFINITE);
	switch(dwWFSO){
	case WAIT_OBJECT_0:
		if(!::GetOverlappedResult(m_hCom, &m_olWrite, &m_dwWritten, FALSE)){
			DWORD dwE = ::GetLastError();
			if(dwE == ERROR_IO_INCOMPLETE){
				::AfxMessageBox(_T("Writing is still pending\n"));
			    m_bWriteRst = false;
				break;
			}
			else{
				CString temp;
				temp.Format(_T("waitWriteResult2End results error:%d\n"), dwE);
				::AfxMessageBox(temp);
				m_bWriteRst = false;
				break;
			}
		}//need else;

		m_bWriteRst = true;
		break;
	default:
		m_bWriteRst = false;
		break;
	}
	TRACE(_T("out: waitWriteResult2End, write data size:%d \n"), m_dwWritten);
	return m_bWriteRst;
}

int CSerialPortxj5Write1OL::initWritEvt()
{
	//init OLWrite;
	m_olWrite.hEvent = NULL;
	m_olWrite.Internal = 0;
	m_olWrite.InternalHigh = 0;
	m_olWrite.Offset = 0;
	m_olWrite.OffsetHigh = 0;

	this->m_olWrite.hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
	if(m_olWrite.hEvent == NULL){
		CString temp;
		temp.Format(_T("Create write ol evt err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}
	return true;
}

int CSerialPortxj5Write1OL::getWriteResult2End()
{

//this is samilar to waitWriteResult;
	if(!GetOverlappedResult(m_hCom, &m_olWrite,&m_dwWritten, TRUE))
		this->m_bWriteRst = false;
	else
		this->m_bWriteRst = true;

	return m_bWriteRst;
}

int CSerialPortxj5Write1OL::writeBuffNWaitEnd()
{
	if(!this->initWritEvt()) return false;

	//issue write;
	if(!WriteFile(m_hCom, m_writeDataSets.m_pWriteBuff, m_dwToWrite, &m_dwWritten, &m_olWrite)){
		DWORD dwWriteErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwWriteErr){
			CString temp;
			temp.Format(_T("Serial port write file err:%d\n"), dwWriteErr);
			::AfxMessageBox(temp);
			this->m_bWriteRst = false;
		}
		else 
		this->waitWriteResult2End();
	}
	else
		this->m_bWriteRst = true;

	::CloseHandle(m_olWrite.hEvent);
	return m_bWriteRst;
}

int CSerialPortxj5Write1OL::writeCommand(CString commander)
{
	if(!this->initWritEvt()) return false;
//	
//	TCHAR *pCommand =  commander;
//	DWORD dwToWrite = commander.GetLength();
//	//issue write;
//	if(!WriteFile(m_hCom, pCommand, dwToWrite, &m_dwWritten, &m_olWrite)){
//		//TRACE(_T("write bits:%f\n"), m_dwWritten);
//
//		DWORD dwWriteErr = ::GetLastError();
//		if(ERROR_IO_PENDING != dwWriteErr){
//			CString temp;
//			temp.Format(_T("Serial port write file err:%d\n"), dwWriteErr);
//			::AfxMessageBox(temp);
//			this->m_bWriteRst = false;
//		}
//		else 
//		this->waitWriteResult2End();
//	}
//	else
//		this->m_bWriteRst = true;
//
//	::CloseHandle(m_olWrite.hEvent);
////	TRACE(_T("end:writeCommand \n"));
	return m_bWriteRst;

}

int CSerialPortxj5Write1OL::openComWriteOL(CString p_comName)
{
	//check condition;
	if(INVALID_HANDLE_VALUE != m_hCom){
		::CloseHandle(m_hCom);
	}

	m_hCom = CreateFile(p_comName,
				  GENERIC_WRITE|GENERIC_READ,
                  0,                    // exclusive access
                  0,//NULL,                 // no security attrs
                  OPEN_EXISTING,        // must exist for com;
                  FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OVERLAPPED, // non-overlapped I/O or synchronized I/O;
                  NULL);

	if(INVALID_HANDLE_VALUE == m_hCom){
		CString temp;
		temp.Format(_T("Open %s err: code:%d \n"), p_comName, ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	  }

	TRACE(_T("openComWriteOL ok\n"));
	return true;

}

int CSerialPortxj5Write1OL::initWrite()
{
	this->openComWriteOL(_T("COM2"));
		return true;

}

UINT waitWriteEvtFun(LPVOID pSPWO){

	CSerialPortxj5Write1OL* pSPW = (CSerialPortxj5Write1OL* )pSPWO;

	if(pSPW == NULL)
		return false;

	/*
	if(!pSPW->IsKindOf(RUNTIME_CLASS(CSerialPortxj5Write1OL))){
		return false;
	}
	*/
    pSPW->checkWriteComEvt();

	return true;
}

int CSerialPortxj5Write1OL::waitWriteEvtMask()
{
	this->setSPEvtMask();
	this->initWritEvt();

	static CWinThread *pwwe = ::AfxBeginThread(waitWriteEvtFun, this);
	

	return true;
}

int CSerialPortxj5Write1OL::checkWriteComEvt()
{
	//wait sync does not return until one of the specified events or an error occurs. 
    while(m_hCom != INVALID_HANDLE_VALUE){
		BOOL we = ::WaitCommEvent(m_hCom, &m_dwEvtWait,&this->m_olWrite);
		if(!we){
			DWORD wce = ::GetLastError();
			if(ERROR_IO_PENDING != wce){
				CString temp;
				temp.Format(_T("Wait com evt err:%d \n"),wce);
				::AfxMessageBox(temp);
				return false;
			}else{
				//TRACE(_T("Waiting  for the event...\n"));
		    	continue;
			}
		}else{
		this->traceComEvtWait();
		}
	}
	TRACE(_T("end: checkWriteComEvt\n"));
	return true;
}
