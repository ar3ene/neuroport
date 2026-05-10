// SerialPortxj6ReadSyn1Ph.cpp: implementation of the CSerialPortxj6ReadSyn1Ph class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj6ReadSyn1Ph.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSerialPortxj6ReadSyn1Ph::CSerialPortxj6ReadSyn1Ph()
{

}

CSerialPortxj6ReadSyn1Ph::~CSerialPortxj6ReadSyn1Ph()
{

}

int CSerialPortxj6ReadSyn1Ph::readSPsynRhR1(CString &strDataSet, DWORD &dwReaded)
{
	//check condition;
	if(INVALID_HANDLE_VALUE == m_hCom) return false;

	if(this->m_bIsReading) return true;//previous read operation still on;
	this->getReadInQueSize();
	if(this->m_dwReadSizeTotal < 47) return true; //one receive set data 48;
	
	TCHAR *pDataSet = (TCHAR *)strDataSet.GetBuffer(48);
	m_dwReadSizeTotal = 48; 
	dwReaded = 0; //set 0 indicate begin;

	this->m_bIsReading = true; //set to true,indicate will read;
	BOOL bRS = ::ReadFile(m_hCom, pDataSet,m_dwReadSizeTotal, &dwReaded, NULL);//

	if(!bRS){
		TRACE(_T("readSPsynRhR1 err:%d\n"), ::GetLastError());
		dwReaded = 0;
		this->purgeComRead();
	    this->m_bIsReading = false;
		if(!this->clearReadErr()) return false;
      }
	
	this->m_bIsReading = false;
	return true;

}

int CSerialPortxj6ReadSyn1Ph::readSPsynRhR2(CString &strDataSet, DWORD &dwReaded)
{
	//check condition;
	if(INVALID_HANDLE_VALUE == m_hCom) return false;

	if(this->m_bIsReading) return true;//previous read operation still on;
	this->getReadInQueSize();
	if(this->m_dwReadSizeTotal < 96) return true; //two receivers data 96;
	
	TCHAR *pDataSet = (TCHAR *)strDataSet.GetBuffer(96);
	this->m_dwReadSizeTotal = 96;//work?
	dwReaded = 0; //set 0 indicate begin;

	this->m_bIsReading = true; //set to true,indicate will read;
	BOOL bRS = ::ReadFile(m_hCom, pDataSet,m_dwReadSizeTotal, &dwReaded, NULL);//

	if(!bRS){
		TRACE(_T("readSPsynRhR2 err:%d\n"), ::GetLastError());
		dwReaded = 0;
		this->purgeComRead();
		if(!this->clearReadErr()) return false;
      }
	
	this->m_bIsReading = false;
	return true;
}

int CSerialPortxj6ReadSyn1Ph::setTimeOutForPHs()
{
	if(!getComTimeOut()) return false;
	//Pohemus mechanic period: 2 receiver: 60 Hz;
	this->m_comTimeOuts.ReadIntervalTimeout = 0;//100;
	this->m_comTimeOuts.ReadTotalTimeoutConstant = 1000/60/2;//read data time;;
	this->m_comTimeOuts.ReadTotalTimeoutMultiplier = 0;

	return true;

}

int CSerialPortxj6ReadSyn1Ph::setTimeOuts2ReceivedChars()
{
	if(!getComTimeOut()) return false;

	this->m_comTimeOuts.ReadIntervalTimeout = MAXDWORD;
	this->m_comTimeOuts.ReadTotalTimeoutConstant = 0;
	this->m_comTimeOuts.ReadTotalTimeoutMultiplier = 0;

	return true;

}

int CSerialPortxj6ReadSyn1Ph::initReadSP()
{
	this->openComSyn();
	this->setDCB();
	this->setSPBuff();
	this->setSPEvtMask();
	this->setTimeOuts2ReceivedChars();
	this->purgeComRead();

		return true;

}
