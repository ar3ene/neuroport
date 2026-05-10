#pragma once
#include "MeSocketServer.h"

class  AFX_EXT_CLASS CMeSocketServerTcp2 :  public CMeSocketServer
{
public:
	CMeSocketServerTcp2();
	~CMeSocketServerTcp2();
public:
	int acq1BindListenAccept(int nProtocol);
	int acq2Recv(char* pData, int nSz);// , BOOL bReadAll);
	int acq3Send(char* pData, int nSz);
	int acq6closeClean();
	//int acq4ShutdownSend();
	//int acq5ShutdownRecv();

};

