// SerialPortxj5Write1Syn.h: interface for the CSerialPortxj5Write1Syn class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ5WRITE1SYN_H__13B797F4_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ5WRITE1SYN_H__13B797F4_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj5Write.h"

class CSerialPortxj5Write1Syn : public CSerialPortxj5Write  
{
public:
	CSerialPortxj5Write1Syn();
	virtual ~CSerialPortxj5Write1Syn();

public:
	int writeBuffNSynA(char *pBuff, DWORD dwToWrite, DWORD &dwWritten);
	int writeBuffNSyn();
	int openComWriteSyn(CString p_comName = "COM2");

};

#endif // !defined(AFX_SERIALPORTXJ5WRITE1SYN_H__13B797F4_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
