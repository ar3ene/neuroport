// SerialPortxj6ReadSyn1Ph.h: interface for the CSerialPortxj6ReadSyn1Ph class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ6READSYN1PH_H__13B797EE_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ6READSYN1PH_H__13B797EE_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj6ReadSyn.h"

class  AFX_EXT_CLASS CSerialPortxj6ReadSyn1Ph : public CSerialPortxj6ReadSyn  
{
public:
	CSerialPortxj6ReadSyn1Ph();
	virtual ~CSerialPortxj6ReadSyn1Ph();

public:
	int initReadSP();
	int setTimeOuts2ReceivedChars();
	int setTimeOutForPHs();
	int readSPsynRhR1(CString &strDataSet, DWORD &dwReaded);

private:
	int readSPsynRhR2(CString &strDataSet, DWORD &dwReaded);

};

#endif // !defined(AFX_SERIALPORTXJ6READSYN1PH_H__13B797EE_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
