// SerialPortReadxj1OverLap.h: interface for the CSerialPortReadxj1OverLap class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTREADXJ1OVERLAP_H__13B797E6_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTREADXJ1OVERLAP_H__13B797E6_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortReadxj.h"

class  AFX_EXT_CLASS CSerialPortReadxj1OverLap : public CSerialPortReadxj  
{
public:
	CSerialPortReadxj1OverLap();
	virtual ~CSerialPortReadxj1OverLap();

public:
	int readSerialPortOLall(CString &strDataSet, DWORD &dwReaded);
	int waitReadOLTimedR(DWORD dwWaitT, DWORD &dwReaded);
	int readSerialPortOL(CString &strDataSet, DWORD &dwReaded, DWORD toRead = 1, DWORD dwRTime = 16);
	int initReadOLevt();
protected:
	OVERLAPPED m_OLRead;
	DWORD      m_dwReadWaitOLTime;

};

#endif // !defined(AFX_SERIALPORTREADXJ1OVERLAP_H__13B797E6_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
