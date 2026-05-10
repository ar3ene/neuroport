#pragma once
#include "WifiUtility03AdaptorNetwork.h"
class  AFX_EXT_CLASS  CWifiUtility06WinSock : public CWifiUtility03AdaptorNetwork {
public:
	CWifiUtility06WinSock();
	~CWifiUtility06WinSock();
public:
	int testWinsock(CStringA sNodeName, CStringA sServiceName);
	int winsock2();
	int sock3(CStringA sNodeName, CStringA sServiceName);
	int socktest4();
	int sock5(CStringA sNodeName);
	int connect2wifi(CStringA sNodeName);
	int sockTcpIpClient(CStringA sServerName);
	int sockTcpIpServer();
	int tcpEchoServer();
	int serverMultiHandles();

	HRESULT sendMulticast(WCHAR * wszAddress);
};

