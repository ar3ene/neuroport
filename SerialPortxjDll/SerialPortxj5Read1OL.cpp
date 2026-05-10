// SerialPortxj5Read1OL.cpp: implementation of the CSerialPortxj6ReadOL class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj5Read1OL.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxj6ReadOL::CSerialPortxj6ReadOL()
{
	this->m_dwReadWaitOLTime = 160;//10 times the polhemus rates;
	this->m_OLRead.hEvent = NULL;
	this->m_OLRead.Offset = 0;
	this->m_OLRead.OffsetHigh = 0;
	this->m_bStopReading = false;
}

CSerialPortxj6ReadOL::~CSerialPortxj6ReadOL()
{
	this->m_bStopReading = false;
	if(this->m_OLRead.hEvent){
		::WaitForSingleObject(this->m_OLRead.hEvent,m_dwReadWaitOLTime*10);
		//this->_b02CloseReadHandle();
		this->readEventHandleClose();
	}
}


int CSerialPortxj6ReadOL::checkReadLoop()
{
	while((INVALID_HANDLE_VALUE != m_hCom) && (m_bIsReading)){
		int wr = this->waitReadOL2EndR();
		switch(wr){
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

int CSerialPortxj6ReadOL::getReadOLInfo()
{
	if(!this->m_bIsReading) return false;

	BOOL olr =::GetOverlappedResult(m_hCom,&m_OLRead, &m_dwReadSizeCurnt,FALSE); 
	if(olr){
    	TRACE(_T("Read completed successfully\n"));
		this->m_bIsReading = false;
		return 1;
	}
	else{
		DWORD olr = ::GetLastError();
		if(ERROR_IO_INCOMPLETE == olr){
			TRACE(_T("Read is still pending\n"));
			this->m_bIsReading = true;
			return 2;
		}
		this->clearReadErr();
		this->m_bIsReading = false;
		return 0;
	}
	return false;
}
int CSerialPortxj6ReadOL::getReadOLInfo2End()
{
	if(!this->m_bIsReading) return false;

	BOOL olr =::GetOverlappedResult(m_hCom,&m_OLRead, &m_dwReadSizeCurnt,true); 
	if(olr){
    	TRACE(_T("Read completed successfully\n"));
		this->m_bIsReading = false;
		return 1;
	}
	else{
		this->clearReadErr();
		this->m_bIsReading = false;
		return 0;
	}
	return false;

}
/*
HANDLE CSerialPortxj6ReadOL::initReadOLEvt(bool bNew)
{
	if(bNew){
		this->_b02CloseReadHandle();
	}
	if(!this->m_OLRead.hEvent){
		this->m_OLRead.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
		if (m_OLRead.hEvent == NULL){
			TRACE(_T("CreateEvent(Reader Event) err: %d"), ::GetLastError());
			return this->m_OLRead.hEvent;
		}
	}else{
		::ResetEvent(this->m_OLRead.hEvent);
	}
	return this->m_OLRead.hEvent;
}
*/
int CSerialPortxj6ReadOL::getReadOL2EndR()
{
	if(!m_bIsReading) return false;
	//get the final result;
	DWORD dwWFSO = ::WaitForSingleObject(this->m_OLRead.hEvent, m_dwReadWaitOLTime);

	switch(dwWFSO){
		//Read completed
	case WAIT_OBJECT_0:
		//Read operation finished, check the results;
		//TRUE indicate it is not return untill getOverlappedResult end;
		if(::GetOverlappedResult(m_hCom,&m_OLRead, &m_dwReadSizeCurnt,TRUE)){
			TRACE(_T("Read completed successfully\n"));
			this->m_bIsReading = false;
			return true;
		}
		else{
			if(this->clearReadErr()){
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

int CSerialPortxj6ReadOL::getReadOLTimedR()
{
	if(!m_bIsReading) return false;
	//get the final result;
	DWORD dwWFSO = ::WaitForSingleObject(m_OLRead.hEvent, m_dwReadWaitOLTime);

	switch(dwWFSO){
		//Read completed
	case WAIT_OBJECT_0:
		//Read time out, check the results;
		//FALSE indicate it is  return before operation end;
		if(::GetOverlappedResult(m_hCom,&m_OLRead, &m_dwReadSizeCurnt,FALSE)){
			TRACE(_T("Read completed successfully\n"));
			this->m_bIsReading = false;
			return 1;
		}
		else{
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

int CSerialPortxj6ReadOL::waitReadOL2EndR()
{
	if(!m_bIsReading) return false;
	//get the final result;
	DWORD dwWFSO = ::WaitForSingleObject(this->m_OLRead.hEvent, INFINITE);

	switch(dwWFSO){
		//Read completed
	case WAIT_OBJECT_0:
		//Read operation finished, check the results;
		//TRUE indicate it is not return untill getOverlappedResult end;
		if(::GetOverlappedResult(m_hCom,&m_OLRead, &m_dwReadSizeCurnt,FALSE)){
			TRACE(_T("Read completed successfully\n"));
			this->m_bIsReading = false;
			return true;
		}
		else{
			if(this->clearReadErr()){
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

int CSerialPortxj6ReadOL::waitReadOLTimedR()
{
	if(!m_bIsReading) return false;
	//get the final result;
	DWORD dwWFSO = ::WaitForSingleObject(m_OLRead.hEvent, m_dwReadWaitOLTime);

	switch(dwWFSO){
		//Read completed
	case WAIT_OBJECT_0:
		//Read time out, check the results;
		//FALSE indicate it is  return before operation end;
		if(::GetOverlappedResult(m_hCom,&m_OLRead, &m_dwReadSizeCurnt,FALSE)){
			TRACE(_T("Read completed successfully\n"));
			this->m_bIsReading = false;
			return 1;
		}
		else{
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

int CSerialPortxj6ReadOL::waitReadOLTimedR(DWORD dwWaitT, DWORD &dwReaded)
{
	//get the final result;
	this->m_bStopReading = false;//mark this as false to read, if any one change it, then stop waiting;

	DWORD dwWFSO;
	
	while((!this->m_bStopReading) && (this->m_hCom) && (m_OLRead.hEvent)){
		
		dwWFSO = ::WaitForSingleObject(m_OLRead.hEvent, dwWaitT);
		
		switch(dwWFSO){
		case WAIT_OBJECT_0:
			//Read time out, check the results;
			//FALSE indicate it is  return before operation end;
			if(::GetOverlappedResult(m_hCom,&m_OLRead, &dwReaded,FALSE)){
				//TRACE(_T("Read completed successfully\n"));
				//this->m_bIsReading = false;
				return true;
			}
			else break;
		case WAIT_TIMEOUT:
			//TRACE(_T("wait time out\n"));
			//this->m_bIsReading = true;
			continue;
		default:
			TRACE(_T("waiting read-event OL err:%d \n"), ::GetLastError());
			break;
		}
	}
	
	this->clearReadErr();
	this->purgeComRead();
	//this->m_bIsReading = false;
	dwReaded = 0;
	
	return false;
}

int CSerialPortxj6ReadOL::waitComCharOL()
{
	if(!this->getEvtMask()) return false;
	
	if((m_dwEvtMask & EV_RXCHAR) != EV_RXCHAR){
		CString tem;
		tem.Format(_T("EV_RXCHAR has not been set \n"));
		::AfxMessageBox(tem);
		return false;
	}
	//if(!this->initReadOLEvt(true)) return false;
	if(!this->readEventHandleOpen()) return false;
	//wait sync does not return until one of the specified events or an error occurs. 
	while(m_hCom != INVALID_HANDLE_VALUE ){
		BOOL we = ::WaitCommEvent(m_hCom, &m_dwEvtWait,&m_OLRead);
		if(!we){
			if(ERROR_IO_PENDING != we){
				CString temp;
				temp.Format(_T("Wait com evt err:%d \n"), ::GetLastError());
				::AfxMessageBox(temp);
				return false;
			}else{
				//TRACE(_T("Waiting  for the event...\n"));
				continue;
			}
		}
	
		if((m_dwEvtWait & EV_RXCHAR)== EV_RXCHAR){
			return true;
		}
		TRACE(_T("no new  data into queue\n"));
		this->traceComEvtWait();
	}

	return false;
}

int CSerialPortxj6ReadOL::readSerialPortDefault()
{
	if((this->m_bIsReading) || (this->m_hCom == INVALID_HANDLE_VALUE)) return false; 
	//now is reading, do not make new, or serial port has closed, return;
	
	this->m_bIsReading = true; //make sure now it is not reading;
	BOOL bRS = ::ReadFile(m_hCom,m_RDS.getDataPt(),m_dwReadSizeTotal, &m_dwReadSizeCurnt, &m_OLRead);//

	if(!bRS){
		DWORD dwErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwErr){
			TRACE(_T("readSerialPortDefault err:%d\n"), ::GetLastError());
			this->m_dwReadSizeCurnt = 0;
			this->m_bIsReading = false;
			if(!this->clearReadErr()) return false;
 			this->purgeComRead();
		}else{
			if(!this->waitReadOLTimedR(16,m_dwReadSizeCurnt)) return false;
		}
	 }
	
	//move the initReadOL to waitChar function;
	//here will close the event handle;
	if(!::CloseHandle(this->m_OLRead.hEvent)){
		//TRACE(_T("Close OverLapped reading event handle err:%d \n"), ::GetLastError());
		return false;
	}

	return true;
}

int CSerialPortxj6ReadOL::stopCurrentReading()
{
	this->m_bStopReading = true;
	return true;
}
/*
int CSerialPortxj6ReadOL::_b02CloseReadHandle(void)
{
	if(this->m_OLRead.hEvent){
		::SetEvent(this->m_OLRead.hEvent);//release resouces;
		::CloseHandle(this->m_OLRead.hEvent);
	}
	return 0;
}
*/
