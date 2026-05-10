// SerialPortxj3Comstate.h: interface for the CSerialPortxj3Read class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ3COMSTATE_H__13B797E3_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ3COMSTATE_H__13B797E3_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj2Set.h"

class  AFX_EXT_CLASS CSerialPortxj3Read : public CSerialPortxj2Set  
{
public:
	CSerialPortxj3Read();
	virtual ~CSerialPortxj3Read();

public:
	int readPort2File();
	int readPort2string();
	int readEventHandleOpen();
	int readEventHandleClose(void);

protected:
	int readWait2end(DWORD dwTime);

private:


public:
	int getChars(TCHAR* pszString, unsigned long ulMaxLen);
	int getChar(void);
	int charsAvailable(void);
};

#endif // !defined(AFX_SERIALPORTXJ3COMSTATE_H__13B797E3_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
