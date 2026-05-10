// SerialPortWritexj1OL.cpp: implementation of the CSerialPortWritexj1OL class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortWritexj1OL.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortWritexj1OL::CSerialPortWritexj1OL()
{

}

CSerialPortWritexj1OL::~CSerialPortWritexj1OL()
{

}
int CSerialPortWritexj1OL::initOWriteEvt()
{
	//init OLWrite;
	if(this->m_olWrite.hEvent != NULL){
		::CloseHandle(m_olWrite.hEvent);
		m_olWrite.hEvent = NULL;
	}
	this->m_olWrite.hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
	if(m_olWrite.hEvent == NULL){
		CString temp;
		temp.Format(_T("Create write ol evt err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}
	return true;

}

UINT waitOWriteEvtFun(LPVOID pSPwritexjOL){

	CSerialPortWritexj1OL *pWO = (CSerialPortWritexj1OL *)pSPwritexjOL;

	if(pWO == NULL) return false;

//	if(!pWO->IsKindOf(RUNTIME_CLASS(CSerialPortWritexj1OL))) return false;

	pWO->waitOWriteEvt();

	return true;
}


int CSerialPortWritexj1OL::waitOWriteEvt()
{
	//wait sync does not return until one of the specified events or an error occurs. 
	if(!this->initOWriteEvt()) return false;

    while(m_pSPdefault->isSerialPortOpening()){
		BOOL we = ::WaitCommEvent(m_pSPdefault->m_hCom, &m_pSPdefault->m_dwEvtWait,&m_olWrite);
		if(!we){
			DWORD wce = ::GetLastError();
			if(ERROR_IO_PENDING != wce){
				CString temp;
				temp.Format(_T("Wait com evt err:%d \n"),wce);
				::AfxMessageBox(temp);
				m_pSPdefault->traceComEvtWait();
				::CloseHandle(m_olWrite.hEvent);
				return false;
			//	break;
			}else{
				//TRACE(_T("Waiting  for the event...\n"));
		    	continue;
			}
		}else{
			break; //serial port event occured and and end wait;
		}
	}
	m_pSPdefault->traceComEvtWait();
	::CloseHandle(m_olWrite.hEvent);

	//TRACE(_T("end: checkWriteComEvt\n"));
	return true;
}

int CSerialPortWritexj1OL::startWaitOWriteEvt()
{
	this->m_pSPdefault->setSPEvtMask();
	CWinThread *pWT = ::AfxBeginThread(waitOWriteEvtFun, this);

	return true;
}

int CSerialPortWritexj1OL::waitWriteR2End()
{
	//else write is pending
	DWORD dwWFSO = ::WaitForSingleObject(m_olWrite.hEvent, INFINITE);
	switch(dwWFSO){
	case WAIT_OBJECT_0:
		if(!::GetOverlappedResult(m_pSPdefault->m_hCom, &m_olWrite, &m_dwWritten, FALSE)){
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

int CSerialPortWritexj1OL::write2serialPort(CString data)
{
	if(!this->initOWriteEvt()) return false;
	
	LPTSTR pCommand =  data.GetBuffer();
	DWORD dwToWrite = data.GetLength();
	//issue write;
	if(!WriteFile(m_pSPdefault->m_hCom, pCommand, dwToWrite, &m_dwWritten, &m_olWrite)){
		//TRACE(_T("write bits:%f\n"), m_dwWritten);

		DWORD dwWriteErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwWriteErr){
			CString temp;
			temp.Format(_T("Serial port write file err:%d\n"), dwWriteErr);
			::AfxMessageBox(temp);
			this->m_bWriteRst = false;
		}
		else 
			this->waitWriteR2End();
	}
	else
		this->m_bWriteRst = true;

	::CloseHandle(m_olWrite.hEvent);
//	TRACE(_T("end:writeCommand \n"));
	return m_bWriteRst;

}

int CSerialPortWritexj1OL::sendCommand2SP(CString command)
{
	int commandL = command.GetLength();
	for(int i=0; i<commandL; i++){
		if(!this->initOWriteEvt()) return false;
		char pCmd = command.GetAt(i);
		//issue write;
		if(!WriteFile(m_pSPdefault->m_hCom, &pCmd, 1, &m_dwWritten, &m_olWrite)){
			DWORD dwWriteErr = ::GetLastError();
			if(ERROR_IO_PENDING != dwWriteErr){
				CString temp;
				temp.Format(_T("Serial port write file err:%d\n"), dwWriteErr);
				::AfxMessageBox(temp);
				this->m_bWriteRst = false;
				break;
			}else {
				if(!waitWriteR2End()) break;
			}
		}else{
			this->m_bWriteRst = true;
		}
	}
	return m_bWriteRst;

}

int CSerialPortWritexj1OL::flushSPbuff()
{
	if(!this->m_pSPdefault){
		return false;
	}
	if(!::FlushFileBuffers(m_pSPdefault->m_hCom)){
		::AfxMessageBox(_T("Flush serial port buffer error"));
		return false;
	}
	return  true;
}
