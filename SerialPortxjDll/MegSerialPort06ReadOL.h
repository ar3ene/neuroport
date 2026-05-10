#pragma once
#include "MegSerialPort04Write.h"

class   AFX_EXT_CLASS CMegSerialPort06ReadOL : public CMegSerialPort04WritSync {
public:
	CMegSerialPort06ReadOL();
	~CMegSerialPort06ReadOL();
private:
	DWORD testReadEndOlp();

protected:
	int waitReadOLTimedR(DWORD dwWaitT, DWORD &dwReaded);
	int waitReadOL2EndR(DWORD &nRead);
	int waitReadOlp2Stop(DWORD dwWaitT, DWORD &dwReaded);
	DWORD waitReadOlpCheck2StopError(DWORD dwTime);
	int waitEvtCharReadOlp();

	int waitReadOLTime();
	int waitReadGetResultOL2End();
	int getReadOLInfo2End(DWORD &nRead);
	int getReadOLInfo(DWORD &nRead);
	int checkReadOLLoop();

//public:
	int checkInitReadOlpEventHandle();
	int closeDeleteReadOlp();
	int closeReadOlpEventHandle(void);
	int stopOLReading();


	int readPurgeCleanOlp();
	int readPurgeOlp();
	int readOL2File();

	int getCharsOL(TCHAR* pszString, DWORD ulMaxLen, DWORD& nRead);
	CString readOL2string();
	CStringA readOlpWaitAll2StrA(DWORD nTotalTime);
	DWORD readOlpEeg(unsigned char* pBuf, unsigned int &nPos, unsigned int nMax);
	DWORD readOlpEegWait(unsigned char* pBuf, DWORD& nPos, DWORD nMax, DWORD nTotalTime);
};

/*
//	int charsAvailableOL(void);
//
//	int CMegSerialPort06ReadOL::charsAvailableOL(void)
//	{
//	/*
//	* to get the number of avalable chararacters .
//	*/
//if (!m_nNumBytes) {
//	m_nNumBytes = this->getCharsOL(m_ucReadBuffer, COM_READ_BUF_SZ, );
//	m_nIndexBuffer = 0;
//}
//return m_nNumBytes;
//}
//
//
//
//int getCharOL(void);

//
//int CMegSerialPort06ReadOL::getCharOL(void)
//{
//	int nRetChar = COMM_NO_DATA;
//
//	if (!m_nNumBytes) {
//		m_nNumBytes = this->getCharsOL(m_ucReadBuffer, COM_READ_BUF_SZ);
//		m_nIndexBuffer = 0;
//	} /* if */
//
//	if (m_nNumBytes > 0) {
//		nRetChar = m_ucReadBuffer[m_nIndexBuffer];
//		m_nIndexBuffer++;
//		m_nNumBytes--;
//	} /* if */
//
//	return nRetChar;
//}


/* 

HANDLE CMegSerialPort06ReadOL::initReadOLEvt(bool bNew)
{
if(bNew){
this->_b02CloseReadHandle();
}
if(!this->m_OLRead.hEvent){
this->m_OLRead.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
if (m_OLRead.hEvent == NULL){
TRACE(_T("CreateEvent(Reader Event) err: %d"), ::GetLastError());
return this->m_OLRead.hEvent;
}
}else{
::ResetEvent(this->m_OLRead.hEvent);
}
return this->m_OLRead.hEvent;
}
*/