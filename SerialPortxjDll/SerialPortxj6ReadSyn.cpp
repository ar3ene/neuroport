// SerialPortxj6ReadSyn.cpp: implementation of the CSerialPortxj6ReadSyn class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj6ReadSyn.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxj6ReadSyn::CSerialPortxj6ReadSyn()
{

}

CSerialPortxj6ReadSyn::~CSerialPortxj6ReadSyn()
{

}

int CSerialPortxj6ReadSyn::readSPsyn()
{
	//check condition;
	if(INVALID_HANDLE_VALUE == m_hCom) return false;

	if(this->m_bIsReading) return true;//previous read operation still on;

	this->getReadInQueSize();
	if(this->m_dwReadSizeTotal <= 0) return true; //no data in queue, not err;

	if(!this->m_RDS.bookBuff(m_dwReadSizeTotal)){
		this->closeComRead();
		return false;
	}


	this->m_bIsReading = true; //set to true,indicate will read;
	BOOL bRS = ::ReadFile(m_hCom,  this->m_RDS.getDataPt(),
						  m_dwReadSizeTotal, &m_dwReadSizeCurnt, NULL);//

	if(!bRS){
		TRACE(_T("readSPsyn err:%d\n"), ::GetLastError());
		this->m_dwReadSizeCurnt = 0;
		if(!this->clearReadErr()) return false;
      }
	
	this->m_RDS.m_dwDataSize += m_dwReadSizeCurnt;
	this->m_dwReadSizeCurnt = 0;
	this->m_bIsReading = false;
	return true;

}

int CSerialPortxj6ReadSyn::openComSyn(CString p_comName)
{
		//check condition;
	if(INVALID_HANDLE_VALUE != m_hCom){
		::CloseHandle(m_hCom);
	}

	 m_hCom = CreateFile(p_comName,
				  GENERIC_READ | GENERIC_WRITE,
                  0,                    // exclusive access
                  NULL,                 // no security attrs
                  OPEN_EXISTING,        //must exist for com;
                  FILE_ATTRIBUTE_NORMAL, // non-overlapped I/O or synchronized I/O;
                  NULL);

	if(INVALID_HANDLE_VALUE == m_hCom){
		  TRACE(_T("Open %s err: code:%d \n"), p_comName, ::GetLastError());
		  return false;
	}
	TRACE(_T("Open com ok\n"));

	return true;
}

int CSerialPortxj6ReadSyn::waitComCharSyn()
{

	if(!this->getEvtMask()) return false;
	
	if((m_dwEvtMask & EV_RXCHAR) != EV_RXCHAR){
		CString tem;
		tem.Format(_T("EV_RXCHAR has not been set \n"));
		::AfxMessageBox(tem);
		return false;
	}

	//wait sync does not return until one of the specified events or an error occurs. 
	BOOL we = ::WaitCommEvent(m_hCom, &m_dwEvtWait,NULL);
	if(!we){
		CString temp;
		temp.Format(_T("Wait com evt err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}
	
	if((m_dwEvtWait & EV_RXCHAR)== EV_RXCHAR){
		TRACE(_T("new data into queue\n"));
		return true;
	}
	this->traceComEvtWait();//(m_dwEvtWait);

	return false;
}

int CSerialPortxj6ReadSyn::catchSPDataLoopSyn()
{
	TRACE(_T("in:catchSPDataLoopSyn \n"));

	while(INVALID_HANDLE_VALUE != m_hCom){
		if(this->waitComCharSyn()){//it can block forever;
			if(!this->readSPsyn()) break;
		}
		//TRACE(_T("readed data:%s\n"), this->m_RDS.m_pDataBuff);
	}
	TRACE(_T("readed data:%s\n"), this->m_RDS.m_pDataBuff);

	TRACE(_T("end: catchSPDataLoopSyn \n"));
		return true;

}


UINT readStoreSPdataSyn(LPVOID pSPRS){
	CSerialPortxj6ReadSyn *pSPReadSyn = (CSerialPortxj6ReadSyn *)pSPRS;
	if(pSPReadSyn == NULL){
		AfxMessageBox(_T("pSPReadSyn == NULL \n"));
		return false;
	}
/*	if(!pSPReadSyn->IsKindOf(RUNTIME_CLASS(CSerialPortxj6ReadSyn))){
		AfxMessageBox(_T("RUNTIME_CLASS(CSerialPortxj6ReadSyn) err \n"));
		return false;
	}*/
	pSPReadSyn->catchSPDataLoopSyn();
	TRACE(_T("end:readStoreSPdataSyn \n"));
	return true;
}

int CSerialPortxj6ReadSyn::startSP()
{
	this->openComSyn();
	this->setDCB();
	this->setSPBuff();
	this->setSPEvtMask();
//	this->setTimeOuts2ReceivedChars();
	this->purgeComRead();

	this->m_pSPReadT = ::AfxBeginThread(readStoreSPdataSyn, this, THREAD_PRIORITY_ABOVE_NORMAL);
	

		return true;

}

int CSerialPortxj6ReadSyn::readSPsynA(char *pReadBuff, DWORD &dwReaded)
{
	dwReaded = 0; //set 0 indicate begin;
	//check condition;
	if(INVALID_HANDLE_VALUE == m_hCom) return false;

	if(this->m_bIsReading) return true;//previous read operation still on;
	this->getReadInQueSize();
	if(this->m_dwReadSizeTotal <= 0) return true; //if have data, then read it;

	this->m_bIsReading = true; //set to true,indicate will read;

	BOOL bRS = ::ReadFile(m_hCom, pReadBuff,m_dwReadSizeTotal, &dwReaded, NULL);//

	if(!bRS){
		TRACE(_T("readSPsynA err:%d\n"), ::GetLastError());
		dwReaded = 0;
		if(!this->clearReadErr()) return false;
      }

	this->m_bIsReading = false;

	return true;
}

