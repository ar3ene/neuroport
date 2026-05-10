// SerialPortxj5Write.cpp: implementation of the CSerialPortxj5Write class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj5Write.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxj5Write::CSerialPortxj5Write()
{

	this->m_bIsWriting = false;
	this->m_bWriteRst = false;
	this->m_dwToWrite = 0;
	this->m_dwWritten = 0;
}

CSerialPortxj5Write::~CSerialPortxj5Write()
{

}

int CSerialPortxj5Write::isWriting()
{
	if(this->m_hCom != INVALID_HANDLE_VALUE)
		return true;

	return false;
}

int CSerialPortxj5Write::closeComWrite()
{
	if(m_hCom != INVALID_HANDLE_VALUE){
		this->purgeComWrite();
		if(::CloseHandle(m_hCom)){
			m_hCom = INVALID_HANDLE_VALUE;
			TRACE(_T("closeComRead ok\n"));
			return true;
		}else{
			CString temp;
			temp.Format(_T("Close com err:%d\n"), ::GetLastError());
			::AfxMessageBox(temp);
			return false;
		}
	}
	return true;
}

int CSerialPortxj5Write::purgeComWrite()
{
	if(m_hCom == INVALID_HANDLE_VALUE) return false;
	
	BOOL pc = ::PurgeComm(m_hCom, PURGE_RXABORT |PURGE_RXCLEAR|PURGE_TXABORT|PURGE_TXCLEAR);

	if(!pc){
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}
	TRACE(_T("Purge serial port ok \n"));
	this->m_bIsWriting = false;

	return true;

}


HANDLE CSerialPortxj5Write::getWriteSPhandle() const
{
	return this->m_hCom;
}

