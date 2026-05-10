// SerialPortxj5Read1OL1Ph.h: interface for the CSerialPortxj7ReadOLPolhemus class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ5READ1OL1PH_H__13B797F6_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ5READ1OL1PH_H__13B797F6_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "../CommonDIDllxj/LxyzRxyz.h" //Added by jing
#include  "../CommonDIDllxj/PhRxxStrSet.h"
#include  "../CommonDIDllxj/PhRxxFloatSet.h"
#include "SerialPortxj7ReadNDI.h"

class  AFX_EXT_CLASS CSerialPortxj7ReadOLPolhemus : public CSerialPortxj7ReadNDI  
{
public:
	CSerialPortxj7ReadOLPolhemus();
	virtual ~CSerialPortxj7ReadOLPolhemus();
private:
	int readSerialPortA(TCHAR *pReadBuff, DWORD &dwReaded);
	int readSPolRx48(CString &strDataSet, DWORD &dwReaded);
	int _b01interpretPolhemusData(CString& strRX, CLxyzRxyz& fData, CPhRxxFloatSet& rxxFloatSet);

public:
	int readPolhemusData2Rx(CString &strDataSet, DWORD &dwReaded, DWORD dwToRead= 100);
	int readPohemusTrackerPosition(CLxyzRxyz& fData, CPhRxxFloatSet& rxxFloatSet);

	int initializePolhemus();
	int initReadOLB();
	int initReadOLPh();
	int setTimeOutForPHt(DWORD dwRIT);

protected:
	int readSP_PhLoop();

};

#endif // !defined(AFX_SERIALPORTXJ5READ1OL1PH_H__13B797F6_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
