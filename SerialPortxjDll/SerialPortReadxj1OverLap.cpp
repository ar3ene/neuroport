// SerialPortReadxj1OverLap.cpp: implementation of the CSerialPortReadxj1OverLap class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortReadxj1OverLap.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortReadxj1OverLap::CSerialPortReadxj1OverLap()
{
	m_OLRead.hEvent = NULL;
	m_OLRead.Internal = 0;
	m_OLRead.InternalHigh = 0;
	m_OLRead.Offset = 0;
	m_OLRead.OffsetHigh = 0;

}

CSerialPortReadxj1OverLap::~CSerialPortReadxj1OverLap()
{

}

int CSerialPortReadxj1OverLap::initReadOLevt()
{
	if(this->m_OLRead.hEvent != NULL){
		::CloseHandle(m_OLRead.hEvent);
		this->m_OLRead.hEvent = NULL;
	}

    this->m_OLRead.hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
    if (m_OLRead.hEvent == NULL){
        TRACE(_T("CreateEvent(Reader Event) err: %d"), ::GetLastError());
		return false;
	}

	return true;
}

int CSerialPortReadxj1OverLap::readSerialPortOL(CString &strDataSet, DWORD &dwReaded, DWORD toRead, DWORD dwRTime)
{
	if((this->m_bIsReading) || (!m_pSPdefault->isSerialPortOpening())) return false; 
	//now is reading, do not make new, or serial port has closed, return;

	if(!this->initReadOLevt()) return false; //move to wait event;


	char *pDataSet = (char *)strDataSet.GetBuffer(toRead);

	this->m_bIsReading = true; //make sure now it is not reading;
	BOOL bRS = ::ReadFile(m_pSPdefault->m_hCom, pDataSet,toRead, &dwReaded, &this->m_OLRead);//

	if(!bRS){
		DWORD dwErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwErr){
			TRACE(_T("readSerialPortOL err:%d\n"), ::GetLastError());
			dwReaded = 0;
			m_pSPdefault->closeComDefORW();
		}else{
			if(!this->waitReadOLTimedR(dwRTime,dwReaded)) return false;
		}
	 }
	
	this->m_bIsReading = false;
	return true;

}

int CSerialPortReadxj1OverLap::waitReadOLTimedR(DWORD dwWaitT, DWORD &dwReaded)
{
	//get the final result;
	DWORD dwWFSO;

	while((m_bIsReading) && (m_pSPdefault->isSerialPortOpening())){

	dwWFSO = ::WaitForSingleObject(m_OLRead.hEvent, dwWaitT);

	switch(dwWFSO){
	case WAIT_OBJECT_0:
		//Read time out, check the results;
		//FALSE indicate it is  return before operation end;
		if(::GetOverlappedResult(m_pSPdefault->m_hCom,&m_OLRead, &dwReaded,FALSE)){
			TRACE(_T("Read completed successfully\n"));
			this->m_bIsReading = false;
			return true;
		}
		else break;
	case WAIT_TIMEOUT:
		TRACE(_T("wait time out\n"));
		this->m_bIsReading = true;
		continue;
	default:
		TRACE(_T("waiting read-event OL err:%d \n"), ::GetLastError());
		break;
	}
	}

	this->m_bIsReading = false;
	this->m_pSPdefault->closeComDefORW();
	dwReaded = 0;

   return false;
}

int CSerialPortReadxj1OverLap::readSerialPortOLall(CString &strDataSet, DWORD &dwReaded)
{
	if((this->m_bIsReading) || (!m_pSPdefault->isSerialPortOpening())) return false; 
	//now is reading, do not make new, or serial port has closed, return;
	this->getReadInQueSize();
	if(this->m_dwReadSizeTotal == 0) return false;
	if(!this->initReadOLevt()) return false; //move to wait event;


	char *pDataSet = (char *)strDataSet.GetBuffer(m_dwReadSizeTotal*2);

	this->m_bIsReading = true; //make sure now it is not reading;
	BOOL bRS = ::ReadFile(m_pSPdefault->m_hCom, pDataSet,m_dwReadSizeTotal, &dwReaded, &this->m_OLRead);//

	if(!bRS){
		DWORD dwErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwErr){
			TRACE(_T("readSerialPortOLall err:%d\n"), ::GetLastError());
			dwReaded = 0;
			m_pSPdefault->closeComDefORW();
		}else{
			if(!this->waitReadOLTimedR(9600,dwReaded)) return false;
		}
	 }
	
	this->m_bIsReading = false;
	return true;
}
