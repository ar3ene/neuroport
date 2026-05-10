// SerialPortxj5Write.h: interface for the CSerialPortxj5Write class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ5WRITE_H__13B797F1_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ5WRITE_H__13B797F1_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj4Default.h"
#include "SPWriteDataSet.h" //by jing

class CSerialPortxj5Write : public CSerialPortxj4Write  
{
public:
	CSerialPortxj5Write();
	virtual ~CSerialPortxj5Write();

public:
	HANDLE getWriteSPhandle() const;
	int closeComWrite();
	int isWriting();

	//data
protected:
	int purgeComWrite();
	CSPWriteDataSet m_writeDataSets;
	BOOL m_bIsWriting;
	OVERLAPPED m_olWrite;
	DWORD  m_dwWritten;
	DWORD  m_dwToWrite;

	BOOL  m_bWriteRst;

};

#endif // !defined(AFX_SERIALPORTXJ5WRITE_H__13B797F1_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
