#include "stdafx.h"
#include "MegSerialPort09Meg.h"


CMegSerialPort09Meg::CMegSerialPort09Meg()
{
}


CMegSerialPort09Meg::~CMegSerialPort09Meg()
{
}


int CMegSerialPort09Meg::unGetChar(char cha)
{
	//currently no implementation;

	return true;
}

int CMegSerialPort09Meg::wait4Read(DWORD mSec)
{
	//currently, no use or implementation;
	if (!isOpen()) return false;

	Sleep(mSec);

	return true;
}



int CMegSerialPort09Meg::wait4Write(DWORD mSec)
{
	//currently do nothing;
	if (!isOpen()) return 0;

	Sleep(mSec);

	return mSec;
}

int CMegSerialPort09Meg::getNumBytes4read()
{
	//currently, no use;
	if (!isOpen()) return 0;
 
	if (m_hCom == INVALID_HANDLE_VALUE) return(FALSE);

	struct _COMSTAT status;
	unsigned long   etat = 0;

	if (ClearCommError(m_hCom, &etat, &status)) {
		return status.cbInQue;
	}

	return 0;

}
 
int CMegSerialPort09Meg::getNumBytes4readWait(DWORD nCheckTime, DWORD nTotalTime)
{
 	if (nCheckTime < 1) nCheckTime = 1;//to avoid bug;
	DWORD nPad = nTotalTime%nCheckTime;
	int nR = getNumBytes4read();
	if (nR > 0) return nR;

	//no data? wait.
	DWORD nWaitTime = 0;
	if (nPad > 0) {
		Sleep(nPad); nWaitTime += nPad;
		nR = getNumBytes4read();
		if (nR > 0) return nR;
	}

	do {
		Sleep(nCheckTime); nWaitTime += nCheckTime;
		nR = getNumBytes4read();
		if (nR > 0) return nR;
	} while (nWaitTime < nTotalTime);
 
	return 0;

}

int CMegSerialPort09Meg::writeString2Port()
{

	if (m_bOpenSyn) {
		ASSERT(false);
		return false;// readSynWaitAll2StrA(nCkTime, nTotalTime);
	} else {
		return writeOLString2Port();
	}

}

int CMegSerialPort09Meg::writeFile()
{

	if (m_bOpenSyn) {
		ASSERT(false);
		return false;// readSynWaitAll2StrA(nCkTime, nTotalTime);
	} else {
		return writeOLFile();
	}

}

CStringA CMegSerialPort09Meg::readWaitAll2StrA(DWORD nCkTime, DWORD nTotalTime)
{

	if (m_bOpenSyn) {
		return readSynWaitAll2StrA(nCkTime, nTotalTime);
	} else {
		return readOlpWaitAll2StrA(nTotalTime);
	}
 
}

DWORD CMegSerialPort09Meg::readEegWait(unsigned char* pBuf, DWORD&nPos, DWORD nMax, DWORD nCkTime, DWORD nTotalTime)
{

	if (m_bOpenSyn) {
		return readSynEegWait(pBuf, nPos, nMax, nCkTime,nTotalTime);
	} else {
		return readOlpEegWait(pBuf, nPos, nMax, nTotalTime);
	}
 
}

int CMegSerialPort09Meg::writeCmdC(const char* pData, DWORD dwSz, DWORD nWait)
{
	if (m_bOpenSyn) {
		return writeSynWaitCmdC(pData, dwSz, nWait);
	} else {
		return writeOlpCmdC(pData, dwSz, nWait);
	}

}

int CMegSerialPort09Meg::writeCmdUc1(const unsigned char uCmd, DWORD nWait)
{
	if (m_bOpenSyn) {
		return writeSynWaitCmdUc1(uCmd, nWait);
	} else {
		return writeOlpCmdUc1(uCmd, nWait);
	}

}

int CMegSerialPort09Meg::writeCmdUca(unsigned char* pData, unsigned int nLen, DWORD nWait)
{
	if (m_bOpenSyn) {
		return writeSynWaitCmdUca(pData,nLen, nWait);
	} else {
		return writeOlpCmdUca(pData, nLen, nWait);
	}
}