// SerialPortxj6trigx.cpp: implementation of the CSerialPortxj6trigx class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj6trigx.h"
#include "DlgSpTrigDiagnosis.h" //by jing

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#include "DlgSPset.h" //by jing

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxj6trigx::CSerialPortxj6trigx()
{
	this->m_uTrigWay = TRIG_SP_DATA;
	this->m_bWaitSendTrigNumber = false;
}

CSerialPortxj6trigx::~CSerialPortxj6trigx()
{

}

int CSerialPortxj6trigx::openTrigSerialPortPro()
{
	CDlgSerialPortSetup dlgSPSet;
	dlgSPSet.m_pSerialPortxj4Default = this;
	if(dlgSPSet.DoModal() == IDOK){
		return true;
	}
	return false;
}




int CSerialPortxj6trigx::showSpTrigDiag()
{
	
	CDlgSpTrigDiagnosis td;
	td.m_pSerialPortxj5trigger = this;
	td.m_wSPortAddress = this->m_wSPortAddress;
	td.m_uTrigger = this->m_uTrigger;
	td.m_uTrigWay = this->m_uTrigWay;
	//td.m_sPortNameCrnt = this->m_stCurrentPortName;
	

	if(IDOK == td.DoModal()){
		this->m_wSPortAddress = (WORD)td.m_wSPortAddress;
		this->m_uTrigger = td.m_uTrigger;
		//this->m_stCurrentPortName = td.m_sPortNameCrnt;
		this->m_uTrigWay = td.m_uTrigWay;
		return true;
	}
	return false;
}



int CSerialPortxj6trigx::testTrig2Pin()
{
	BOOL r = true;

	int i=0;
	for(i =0; i < 100; i++){
		if(!this->sendTrig2SPP(i)){
			::AfxMessageBox(_T("Errors in triggering!, Please check serial port connection!!"));
			r = false;
			break;
		}
		while(this->m_OLWrite.hEvent);
	}

	if(r){
		this->m_sErrorLast.Format(_T("Port:%s test %d /100 trigger ok \n"),this->m_stCurrentPortName,100-i);
	}else{
		this->m_sErrorLast.Format(_T("Port:%s test %d /100 trigger error \n"),this->m_stCurrentPortName,100-i);
	}

	::AfxMessageBox(this->m_sErrorLast);

	return r;
}


int CSerialPortxj6trigx::sendTrig2SPP(int i)
{
	BOOL r = false;
	CString s;
	switch(this->m_uTrigWay){
	case TRIG_SP_DATA:
		s.Format(_T("%d"),i);
		r = this->sendString2SP(s);
		break;
	case TRIG_SP_PULSE:
		r = this->sendPulse2SP(i);
		break;
	//case TRIG_SP_PIN:
	//	r = this->sendByte2SPPin(i);
	case TRIG_SP_NUMB:
		r = this->writeTriggerNumber(i);
		break;
	default:
		r = this->writeTriggerNumber(i);
	}

	return r;
}

int CSerialPortxj6trigx::readTriggerNumber(const int nWait)
{
	try{
		//TRACE(_T("into read trigger \n"));
		//check condition;
		if(this->m_hCom == INVALID_HANDLE_VALUE){
			TRACE(_T("m_hCom == INVALID_HANDLE_VALUE \n"));
			ASSERT(m_hCom);
			return -1;
		}
		if(this->m_bIsReading){
			//TRACE(_T("Wait reading trigger number!"));
			//TRACE(m_sErrorLast);
			return 0; //already in reading, do not do another;
		}
		
		this->m_OLWrite.hEvent = NULL;
		this->m_OLWrite.Internal = 0;
		this->m_OLWrite.InternalHigh = 0;
		this->m_OLWrite.Offset = 0;
		this->m_OLWrite.OffsetHigh = 0;
		
		this->m_OLWrite.hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
		if(this->m_OLWrite.hEvent == NULL){
			TRACE(_T("Create write ol evt err:%d \n"), ::GetLastError());
			return -1;
		}
		
		int nTrig = 0;
		BOOL r = true;
		this->m_dwReadSizeCurnt = 0;
		//CString trig;
		//LPTSTR p= trig.GetBuffer(m_dwReadSizeTotal);
		//	char trig[4]={0,0,0,0};
		if (!::ReadFile(m_hCom, &nTrig,sizeof(nTrig), &m_dwReadSizeCurnt, &this->m_OLRead)) {
			if(GetLastError() != ERROR_IO_PENDING){
				TRACE(_T("read error:%d \n"), ::GetLastError());
				r = false;
			}else{
				this->m_bIsReading = true;
			//	r = this->readWait2end(10);
				r = this->readWait2end(INFINITE);
				TRACE(_T("Wait reading data...\n"));
			}
		}
		
		if(!r){
			if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
				TRACE(_T("ClearCommError err:%d\n"), ::GetLastError());
			}
			if(!::PurgeComm(m_hCom, PURGE_RXABORT |PURGE_RXCLEAR)){
				TRACE(_T("Purge serial port read err:%d \n"), ::GetLastError());
			}
		}
		TRACE(_T("Read trig num:%d \n"), nTrig);
		return nTrig;
	}catch(...){
		TRACE(_T("Read trigger number error \n"));
	}
	
	//TRACE(this->m_sReadData);
	
	return -1;
}

int CSerialPortxj6trigx::getTriggerNumber(const int nWait)
{
	//check condition;
	if(!this->isSerialPortOpening()){
		ASSERT(false);
		return 0;
	}
	if(this->m_bIsReading){
		TRACE(m_sErrorLast);
		return 0; //already in reading, do not do another;
	}
	
	BOOL r = true;
	int nTrig = 0;
	CString sTig;
	//check how many bytes in the input buffer;
	do{
		if(!this->getComStat()){
			return nTrig;
		}else{
			this->m_dwReadSizeTotal = this->m_comStat.cbInQue;
			if(this->m_dwReadSizeTotal <= 0){
				//	TRACE(_T("Get Trigger number: No trigger in buffer \n"));
				return nTrig; //no data;
			}
		}
		
		// Issue read operation.
		if(!readEventHandleOpen()){
			return nTrig;
		}
		this->m_dwReadSizeCurnt = 0;
		CString s;//
		LPTSTR p= s.GetBuffer(m_dwReadSizeTotal);//this->m_sReadData.GetBuffer(
		//void *p = ::malloc(m_dwReadSizeTotal);//new char[m_dwReadSizeTotal];
		if (!::ReadFile(this->m_hCom, p,m_dwReadSizeTotal, &m_dwReadSizeCurnt, &this->m_OLRead)) {
			if(GetLastError() != ERROR_IO_PENDING){
				TRACE(_T("read error:%d \n"), ::GetLastError());
				r = false;
			}else{
				this->m_bIsReading = true;
				r = this->readWait2end(TRIG_TIME*2);
			}
		}
		s.ReleaseBuffer();
		TRACE(_T("Read trigger size:%s %d %d \n"),s, m_dwReadSizeTotal,m_dwReadSizeCurnt); 
		//keep the file and clean it;m_dwReadSizeCurnt
		//	this->m_sReadData += s;
		//s.ReleaseBuffer();
		sTig += s;
		
		//int nTrig = 0;
		//unsigned short a;//short 
		if(r){
			if(1 != ::swscanf(sTig,_T("%d"),&nTrig)){
				//	if(1 != ::swscanf((const wchar_t *)p,_T("%f"),&a)){
				TRACE(_T("scanTrig:%s %d \n"), s, nTrig);
				if(m_dwReadSizeCurnt > 0){
					nTrig = m_dwReadSizeCurnt*10;
				}
				//}
				//nTrig =  11;
			}
		}
		/*else{
			if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
				TRACE("closeComDefORW err:%d\n"), ::GetLastError());
			}
			if(!::PurgeComm(m_hCom, PURGE_RXABORT |PURGE_RXCLEAR)){
				TRACE(_T("Purge serial port read err:%d \n"), ::GetLastError());
			}
		}*/
		::CloseHandle(this->m_OLRead.hEvent);
		////TRACE(_T("read inf:%s->%d \n"),s,nTrig);
		TRACE(_T("return trig:%d \n"),nTrig);
	}while(r);
	this->m_bIsReading = false;

//	TRACE(this->m_sReadData);
	/*
	if(m_dwReadSizeCurnt > 0){
		nTrig = m_dwReadSizeCurnt*10;
	}
	*/
	return nTrig;
}


int CSerialPortxj6trigx::getTriggerNumberX(const int nWait)
{
//	//check condition;
//	if(!this->isSerialPortOpening()){
//		ASSERT(false);
//		return 0;
//	}
//	if(this->m_bIsReading){
//		TRACE(_T("Receiving...\n"));
//		return 0; //already in reading, do not do another;
//	}
//	
//	BOOL r = true;
//	::memset(&this->m_OLRead,0,sizeof(this->m_OLRead));
//	this->m_OLRead.hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
//	if(this->m_OLRead.hEvent == NULL){
//		this->m_sErrorLast.Format(_T("Create read port OL event err:%d \n"), ::GetLastError());
//		//::AfxMessageBox(m_sErrorLast);
//		return 0;
//	}
//
//
//
//	//this->m_dwReadSizeCurnt = 0;
//	//void *p = ::malloc(m_dwReadSizeTotal);//new char[m_dwReadSizeTotal];
//	DWORD read = 0;
//	DWORD rt =0;
//	char trig[8] = {0,0,0,0,0,0,0,0};
//	do{
//		if (!::ReadFile(this->m_hCom, trig+rt,1, &read, &this->m_OLRead)) {
//			if(GetLastError() != ERROR_IO_PENDING){
//				TRACE(_T("read error:%d \n"), ::GetLastError());
//				r = false;
//			}else{
//				this->m_bIsReading = true;
//				r = this->readWait2end(20);
//			}
//		}else{
//			rt += read;
//
//			TRACE(_T("i:%d\n"), trig);
//			TRACE(_T("s:%s\n"), trig);
//			TRACE(_T("c:%c\n"), trig+rt);
//			TRACE(_T("f:%f\n"), trig);
//		}
//	}while((read > 0) && (rt < 8));
////	TRACE("Read trigger size:%d %s \n"), read,trig); 
//	//keep the file and clean it;m_dwReadSizeCurnt
////	this->m_sReadData += s;
//	//s.ReleaseBuffer();
//
//	
//	int nTrig = 0;
////	unsigned short a;//short 
//	/*
//	CString tm;
//	for(int i=0; i 
//	tm.Format(_T("%s"), trig);
//	*/
//	if(r){
//		if(1 != ::swscanf(trig,_T("%d"),&nTrig)){
//		//	if(1 != ::swscanf((const wchar_t *)p,_T("%f"),&a)){
//				if(m_dwReadSizeCurnt > 0){
//					nTrig = rt*10;
//				}
//				TRACE(_T("scanTrig:%s %d \n"), trig, nTrig);
//			//}
//			//nTrig =  11;
//		}
//	}else{
//		
//		if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
//			TRACE(_T("closeComDefORW err:%d\n"), ::GetLastError());
//		}
//		if(!::PurgeComm(m_hCom, PURGE_RXABORT |PURGE_RXCLEAR)){
//			TRACE(_T("Purge serial port read err:%d \n"), ::GetLastError());
//		}
//		/**/
//	}
//	::CloseHandle(this->m_OLRead.hEvent);
//	////TRACE(_T("read inf:%s->%d \n"),s,nTrig);
//	//TRACE(_T("read trigX:%d \n"),nTrig);
//	this->m_bIsReading = false;
//
////	TRACE(this->m_sReadData);
//	/*
//	if(m_dwReadSizeCurnt > 0){
//		nTrig = m_dwReadSizeCurnt*10;
//	}
//	*/
	return false;// nTrig;
}
