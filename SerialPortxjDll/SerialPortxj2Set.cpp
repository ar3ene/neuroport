// SerialPortxj2Set.cpp: implementation of the CSerialPortxj2Set class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj2Set.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxj2Set::CSerialPortxj2Set()
{

}

CSerialPortxj2Set::~CSerialPortxj2Set()
{

}

int CSerialPortxj2Set::setComParmDefault()
{
	//set up the serial port according to current default set;
	if(!this->isSerialPortOpening()){
		return false;
	}

	//
	if(!this->setSPBuff()){
		return false;
	}
	//
	if(!this->setSPComTimeOuts()){
		return false;
	}
	//
	if(!this->setSPEvtMask()){
		return false;
	}
	
	if(!this->setDCB(&this->m_dcb)){
		return false;
	}

	return true;

}

int CSerialPortxj2Set::setDCB(DCB *pDcb)
{
	if(!this->isSerialPortOpening()){
		return false;
	}
	
	if(pDcb){
		if(!::SetCommState(m_hCom, pDcb)){//else, passed DBC is used;
			this->m_sErrorLast.Format(_T("set comm state passed DCB err:%d \n"), ::GetLastError());
			TRACE(this->m_sErrorLast);
			return false;
		}
		this->m_dcb = *pDcb;//update;
	}else{//no passed DBC, then set the default vale;
		if(!::SetCommState(m_hCom, &m_dcb )){
			this->m_sErrorLast.Format(_T("set com state default err:%d \n"), ::GetLastError());
			TRACE(this->m_sErrorLast);
			return false;
		}
	}
	//TRACE(_T("set com state default ok \n"));
   return true;

}

int CSerialPortxj2Set::setSPBuff(DWORD dwInQueue, DWORD dwOutQueue)
{
	if(m_hCom == INVALID_HANDLE_VALUE){
		return false;
	}

	//update default if not pass a value or small then 0;
	if(dwInQueue <= 0){
		dwInQueue = this->m_dwReadBuff;
	}
	if(dwOutQueue <= 0){
		dwOutQueue = this->m_dwWriteBuff;
	}

	if(!::SetupComm(m_hCom, dwInQueue, dwOutQueue)){
		this->m_sErrorLast.Format(_T("Setup serial port buffer err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	//TRACE(_T("Setup serial port buffer ok\n"));

	//update the com in and out buffer size;
	this->m_dwReadBuff = dwInQueue;
	this->m_dwWriteBuff = dwOutQueue;

	return true;

}

int CSerialPortxj2Set::setSPComTimeOuts(COMMTIMEOUTS *pTimeOut)
{
	if(!this->isSerialPortOpening()){
		return false;
	}

	//this is default implemetation currently setting;
	if(pTimeOut){
		//user set time outs with the passed value;
		if(!SetCommTimeouts(m_hCom, pTimeOut)){
			this->m_sErrorLast.Format(_T("set com time out err:%d \n"), ::GetLastError());
			TRACE(this->m_sErrorLast);
			return false;
		}
		//TRACE(_T("set com time out ok \n"));
		this->m_comTimeOuts  = *pTimeOut;
	}else{
		if(!SetCommTimeouts(this->m_hCom, &m_comTimeOuts)){
			this->m_sErrorLast.Format(_T("set com time out err:%d \n"), ::GetLastError());
			TRACE(this->m_sErrorLast);
			return false;
		}
	}

	//TRACE(_T("set com time out default ok\n"));
	return true;

}

int CSerialPortxj2Set::setSPEvtMask(DWORD dwEvt)
{
	if(!this->isSerialPortOpening()){
		return false;
	}

	//no pass then use the default;

	if(!::SetCommMask(m_hCom, dwEvt)){
		this->m_sErrorLast.Format(_T("set serial port communication event mask err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	//
	this->m_dwEvtMask = dwEvt; //update the default value;
	//TRACE(_T("set serial port communication event mask ok \n"));

	return true;

}

int CSerialPortxj2Set::setHardwareHandshaking(bool bRtsCts)
{

	if( bRtsCts ){
		this->m_dcb.fOutxCtsFlow = 1;
		this->m_dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
	}else{
		this->m_dcb.fOutxCtsFlow = 0;
		this->m_dcb.fRtsControl = RTS_CONTROL_DISABLE;
	} 
	this->m_bRtsCts = bRtsCts;
	return true;
}

int CSerialPortxj2Set::setEvtMaskDefault(void)
{
	return this->setSPEvtMask(this->m_dwEvtMask);

	//return 0;
}
