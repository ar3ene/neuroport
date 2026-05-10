// SerialPortxj4Default.h: interface for the CSerialPortxj4Write class.
//1.init serial port parameters in class construct;
//2.make three for each parameter, one string array (for initialization),
//  one value array (string or DWORD), one for current value which as the data memeber
//  in m_dcb or other;
//  the string array is corresponde to value array;
//3. set current value compare the string and then decide the value;
//4. default value for default connect;
//5. m_dcb should be protected;
//6. the setting dialog should show the current open serial port 
//   information;
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ4DEFAULT_H__13B797E4_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ4DEFAULT_H__13B797E4_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj3Comstate.h"


class  AFX_EXT_CLASS CSerialPortxj4Write : public CSerialPortxj3Read  
{
public:
	CSerialPortxj4Write();
	virtual ~CSerialPortxj4Write();
protected:
	int writeWait2end(DWORD dwTime = INFINITE);
	int writeEventHandleOpen();
	int writeEventHandleClose(void);

public:
	int writeString2Port();
	int writeFile();


public:
	int putChars(TCHAR* pszString, unsigned long ulLen);
	int putChar(TCHAR uch);
};

#endif // !defined(AFX_SERIALPORTXJ4DEFAULT_H__13B797E4_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
