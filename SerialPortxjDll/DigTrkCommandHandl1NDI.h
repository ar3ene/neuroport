#pragma once
#include "ommandhandl.h"

class   AFX_EXT_CLASS CDigTrkCommandHandl1NDI :
	public CDigTrkCommandHandl
{
public:
	CDigTrkCommandHandl1NDI(void);
	~CDigTrkCommandHandl1NDI(void);

public:
	int closeComPorts(void);
	int openComPort(int nPort);
	int hardWareReset(void);
	int setSystemComParms(int nBaudRate, int nDataBits, int nParity, int nStopBits, int nHardware);
	int setCompCommParms(int nBaud, int nDataBits, int nParity, int nStop, int nFlowControl);
	int beepSystem(int nBeeps);
	int initializeSystem(void);
	int setFiringRate(void);
	int getSystemInfo(void);
	int initializeAllPorts(void);
	int initializeHandle( int nHandle );
	int enableAllPorts(void);
	int nEnableOnePorts(int nPortHandle);
	int disablePort(int nPortHandle);
	int activateAllPorts(void);
	int loadVirtualSROM(char* pszFileName, char* pszPhysicalPortID, bool bPassive);
	int loadTTCFG(char* pszPortID);
	int getHandleForPort(char* pszPortID);
	int freePortHandles(void);
	int getPortInformation(int nPortHandle);
	int startTracking(void);
	int getTXTransforms(bool bReturnOOV);
	int getBXTransforms(bool bReturnOOV);
	int stopTracking(void);
	int sendMessage(char* m_szCommand, bool bAddCRC);
	int getResponse(void);
	int getBinaryResponse(void);
	int checkResponse(int nReturnedValue);
	int verifyResponse(char* pszReply, bool bCheckCRC);
	int errorMessage(void);
	int logToFile(int nDirection, char* psz);
	int systemCheckCRC(char* psz);
	unsigned int systemGetCRC(char* psz, int nLength);
	int buildCommand(char* pszCommandString, bool bAddCRC);
	int addCRCToCommand(char* pszCommandString);
	int addCRToCommand(char* pszCommandString);
	int calcCrc16(unsigned int crc, int data);
	int initCrcTable(void);
	int calcCRCByLen(char* pszString, int nLen);

};
