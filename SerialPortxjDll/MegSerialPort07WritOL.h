#pragma once
#include "MegSerialPort06ReadOL.h"
class   AFX_EXT_CLASS CMegSerialPort07WritOL : public CMegSerialPort06ReadOL {
public:
	CMegSerialPort07WritOL();
	~CMegSerialPort07WritOL();
protected:
	int checkInitWriteOlpEventHandle();
	int closeDeleteWriteOlp(void);
	int closeWriteOlpEventHandle(void);

	int waitWriteOL2time(DWORD dwWaitT, DWORD &dwWrite);
	int waitWriteOL2EndStop(DWORD dwTime);
	int waitWriteOL2End();

//public:
	int writeOlpCmdC(const char* pData, DWORD dwSz, DWORD nWait); //INFINITE = wait forever;
	int writeOlpCmdUc1(const unsigned char uCmd, DWORD nWait); //INFINITE = wait forever;
	int writeOlpCmdUca(unsigned char* pData, unsigned int nLen, DWORD nWait); //INFINITE = wait forever;
	
	int writeOlpTchs(TCHAR* pszString, unsigned long ulLen);
	int writeOlpTch(TCHAR uch);

	int writeOLString2Port();
	int writeOLFile();


};

