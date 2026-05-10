#pragma once
#include "MegSerialPort02Set.h"
class   AFX_EXT_CLASS CMegSerialPort03ReadSync : public CMegSerialPort02Set {
public:
	CMegSerialPort03ReadSync();
	~CMegSerialPort03ReadSync();
private:
	int readMaskEvtSyn(char* pBuf, DWORD nBufSz, DWORD nEachRead);
	int readSynEvRxc(char* pBuf, DWORD nBufSz, DWORD nEachRead);
	int testSynReadEnd();

protected:
	int readSynChar(char* pBuf, DWORD dwToRead, DWORD& dwRead, int bSilent);
	int readSyn1Char(char &Achar, int bSilent);
	int readSyn(LPVOID pBuf, DWORD dwToRead, DWORD& dwRead, int bSilent);
	CString readSynAll2StrW();
	CStringA readSynAll2StrA();
	CStringA readSynWaitAll2StrA(DWORD nCkTime, DWORD nTotalTime);
	DWORD readSynEeg(unsigned char* pBuf,DWORD &nPos, unsigned int nMax);
	DWORD readSynEegWait(unsigned char* pBuf, DWORD& nPos, DWORD nMax, DWORD nCkTime, DWORD nTotalTime);
	int readSynEeg1Char(unsigned char& aChar, int bSilent);
	int cancelReadSyn();

};

