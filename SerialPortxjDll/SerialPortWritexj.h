// SerialPortWritexj.h: interface for the CSerialPortWritexj class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTWRITEXJ_H__13B797F7_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTWRITEXJ_H__13B797F7_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj4Default.h" //by jing

class  AFX_EXT_CLASS CSerialPortWritexj : public CObject  
{
public:
	CSerialPortWritexj();
	virtual ~CSerialPortWritexj();

public:
	CSerialPortxj4Write *m_pSPdefault;

protected:
	OVERLAPPED m_olWrite;
	BOOL   m_bIsWriting;
	DWORD  m_dwWritten;
	DWORD  m_dwToWrite;
	BOOL   m_bWriteRst;

};

#endif // !defined(AFX_SERIALPORTWRITEXJ_H__13B797F7_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
