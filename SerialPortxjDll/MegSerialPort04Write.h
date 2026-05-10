#pragma once
#include "MegSerialPort03Read.h"

class  AFX_EXT_CLASS  CMegSerialPort04WritSync : public CMegSerialPort03ReadSync {
public:
	CMegSerialPort04WritSync();
	~CMegSerialPort04WritSync();
protected:

//public:
	int writeSynCmdC(const char* pData, DWORD dwSz);
	int writeSynCmdUc1(const unsigned char uCmd);
	int writeSynCmdUca(unsigned char* pData, unsigned int nLen);

	int writeSynWaitCmdC(const char* pData, DWORD dwSz, DWORD nWait);
	int writeSynWaitCmdUc1(const unsigned char uCmd, DWORD nWait);
	int writeSynWaitCmdUca(unsigned char* pData, unsigned int nLen, DWORD nWait);

	int writeSynData(char* pData, DWORD dwSz, DWORD nEachSend);
	int writeSynStd(LPVOID pBuf, DWORD dwToWrite, DWORD& dwWritten, int bSilent);
	int writeSynPro(LPVOID* pBuf, DWORD dwToWrite, DWORD nEachWrite, DWORD& nTotalWritten, int bSilent);
	int canceldWriteSyn();
};

