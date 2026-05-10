// SerialPortReadxj.h: interface for the CSerialPortReadxj class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTREADXJ_H__13B797E5_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTREADXJ_H__13B797E5_EE80_11D3_9702_C79E030D6C08__INCLUDED_



#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj4Default.h" //by jing

class  AFX_EXT_CLASS CSerialPortReadxj : public CObject  
{
public:
	CSerialPortReadxj();
	virtual ~CSerialPortReadxj();

public:
	int getReadInQueSize();
	CSerialPortxj4Write *m_pSPdefault;
	DWORD	   m_dwReadSizeTotal;
	DWORD	   m_dwReadSizeCurnt;
	BOOL       m_bIsReading;

};

#endif // !defined(AFX_SERIALPORTREADXJ_H__13B797E5_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
