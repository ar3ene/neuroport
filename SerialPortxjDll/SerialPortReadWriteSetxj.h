// SerialPortReadWriteSetxj.h: interface for the CSerialPortReadWriteSetxj class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTREADWRITESETXJ_H__13B797F9_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTREADWRITESETXJ_H__13B797F9_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#include "SerialPortxj5Read.h"	// Added by ClassView
#include "SerialPortReadxj1OverLap.h"	// Added by ClassView
#include "SerialPortWritexj1OL.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class AFX_EXT_CLASS CSerialPortReadWriteSetxj : public CObject  
{
public:
	CSerialPortReadWriteSetxj();
	virtual ~CSerialPortReadWriteSetxj();

public:
	int showSPtimeSetDlg();
	int showSPevtwaitDlg();
	int showSPevtmaskDlg();
	int showSPdcbSetDlg();
	int showSPcomstatInfoDlg();
	int flushSPbuff();
	int openCom();

protected:
	CSerialPortWritexj1OL m_serialPortWritexj1OL;
	CSerialPortReadxj1OverLap m_serialPortReadxj1Overlap;
	CSerialPortxj5PortEvents m_serialPortxj4Default;
};

#endif // !defined(AFX_SERIALPORTREADWRITESETXJ_H__13B797F9_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
