#pragma once
#include "MegSerialPort08Eeg.h"
class   AFX_EXT_CLASS CMegSerialPort09Meg : public CMegSerialPort08Eeg {
public:
	CMegSerialPort09Meg();
	~CMegSerialPort09Meg();
public:
	//assuming synchronize/asynchronize are the same;
	int unGetChar(char cha);
	int wait4Read(DWORD mSec);
	int wait4Write(DWORD mSec);

public:
	int writeString2Port();
	int writeFile();


	int getNumBytes4read();
	int getNumBytes4readWait(DWORD nCheckTime, DWORD nTotalTime);

	CStringA readWaitAll2StrA(DWORD nCkTime, DWORD nTotalTime);
	DWORD readEegWait(unsigned char* pBuf, DWORD &nPos, DWORD nMax, DWORD nCkTime, DWORD nTotalTime);
	
	int writeCmdC(const char* pData, DWORD dwSz, DWORD nWait);
	int writeCmdUc1(const unsigned char uCmd, DWORD nWait);
	int writeCmdUca(unsigned char* pData, unsigned int nLen, DWORD nWait);


};

