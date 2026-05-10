// SerialPortxj5Write1Syn.cpp: implementation of the CSerialPortxj5Write1Syn class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj5Write1Syn.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxj5Write1Syn::CSerialPortxj5Write1Syn()
{

}

CSerialPortxj5Write1Syn::~CSerialPortxj5Write1Syn()
{

}
int CSerialPortxj5Write1Syn::openComWriteSyn(CString p_comName)
{
		//check condition;
	if(INVALID_HANDLE_VALUE != m_hCom){
		::CloseHandle(m_hCom);
	}

	m_hCom = CreateFile(p_comName,
				  GENERIC_WRITE|GENERIC_READ,
                  0,                    // exclusive access
                  NULL,                 // no security attrs
                  OPEN_EXISTING,        //must exist for com;
                  FILE_ATTRIBUTE_NORMAL, // non-overlapped I/O or synchronized I/O;
                  NULL);

	if(INVALID_HANDLE_VALUE == m_hCom){
		CString temp;
		temp.Format(_T("Open %s err: code:%d \n"), p_comName, ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}


	return true;

}

int CSerialPortxj5Write1Syn::writeBuffNSyn()
{
	this->m_bWriteRst = false;
	//check condition;
	if(INVALID_HANDLE_VALUE == m_hCom){
		this->openComWriteSyn();
	}
	if(INVALID_HANDLE_VALUE == m_hCom) return false;

	//issue write;
	if(!WriteFile(m_hCom, m_writeDataSets.m_pWriteBuff, m_dwToWrite, &m_dwWritten, NULL)){
		CString temp;
		temp.Format(_T("Serial port write file err:%d\n"), ::GetLastError());
		::AfxMessageBox(temp);
		this->m_bWriteRst = false;
	}
	else
		this->m_bWriteRst = true;

	return m_bWriteRst;
}

int CSerialPortxj5Write1Syn::writeBuffNSynA(char *pBuff, DWORD dwToWrite, DWORD &dwWritten)
{
	//check condition;
	if(INVALID_HANDLE_VALUE == m_hCom){
		this->openComWriteSyn();
	}
	if(INVALID_HANDLE_VALUE == m_hCom) return false;

	//issue write;
	if(!WriteFile(m_hCom, m_writeDataSets.m_pWriteBuff, m_dwToWrite, &m_dwWritten, NULL)){
		CString temp;
		temp.Format(_T("Serial port write file err:%d\n"), ::GetLastError());
		::AfxMessageBox(temp);
		this->m_bWriteRst = false;
	}
	else
		this->m_bWriteRst = true;

	return m_bWriteRst;
}
