// SerialPortxj6ReadSyn.h: interface for the CSerialPortxj6ReadSyn class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ6READSYN_H__13B797ED_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ6READSYN_H__13B797ED_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj5Read.h"

class  AFX_EXT_CLASS CSerialPortxj6ReadSyn : public CSerialPortxj5PortEvents  
{
public:
	CSerialPortxj6ReadSyn();
	virtual ~CSerialPortxj6ReadSyn();

public:
	int catchSPDataLoopSyn();
protected:
	int waitComCharSyn();
	int readSPsynA(char *pReadBuff, DWORD &dwReaded);
	int startSP();
	int openComSyn(CString p_comName = "COM2");
	int readSPsyn();

};

#endif // !defined(AFX_SERIALPORTXJ6READSYN_H__13B797ED_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
