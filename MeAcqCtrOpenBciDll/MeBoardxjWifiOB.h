#pragma once
//#include <thread>
//#include <regex>
//#include <sstream>
//#include <string.h>
//#include <string>

#include "BoardController.h"
#include "MeSocketClientTcp.h"
#include "MeSocketClientUdp.h"
#include "MeSocketServerTcp.h"
#include "MeSocketServerTcp2.h"
#include "MeSocketServerUdp.h"
#include "MeBoardxj.h"

#define CYTON_DATAPKG_SIZE 33  //33
#define TRANSACTION_SIZE 198  //=6 * 33
#define READBUFSZ_WIFISHIELD  330000 //=33*10000 big enough for better performance?


#define OBPKG_START_BYTE 0xA0
#define OBPKG_END_BYTE_STANDARD 0xC0
#define OBPKG_END_BYTE_ANALOG 0xC1
#define OBPKG_END_BYTE_MAX 0xC6

#define FIND_WIFISHIELDTYPE_STD 0
#define FIND_WIFISHIELDTYPE_PRO 1
#define FIND_WIFISHIELDTYPE_TCP 2
#define FIND_WIFISHIELDTYPE_UDP 3

#define ACQ_STREAMSOCK_TYPE_STD 0
#define ACQ_STREAMSOCK_TYPE_PRO 1
#define ACQ_STREAMSOCK_TYPE_TCPC 2
#define ACQ_STREAMSOCK_TYPE_TCPS 3
#define ACQ_STREAMSOCK_TYPE_UDTC 4
#define ACQ_STREAMSOCK_TYPE_UDTS 5

class   AFX_EXT_CLASS CMeBoardxjWifiOB : public CMeBoardxj	//OB == OpenBci
{
public:
	CMeBoardxjWifiOB();
	CMeBoardxjWifiOB(int num_channels, struct BrainFlowInputParams params, int board_id);
	~CMeBoardxjWifiOB();
protected:
 	CMeSocketServerTcp *m_pSocketServerTcp2Wifi;// server_socket to connect to Wifi shield for receiving data;
	CMeSocketServerTcp2 *m_pSocketServerTcp2Wifi2;// server_socket to connect to Wifi shield for receiving data;
 	CMeSocketServerUdp* m_pSocketServerUdp2Wifi;
	CMeSocketClientTcp* m_pSocketClientTcp2Wifi;
	CMeSocketClientUdp* m_pSocketClientUdp2Wifi;

public:
	bool m_bFindWifiShield;
	bool m_bInitialized;   //prepare sesion will initialize it
	bool m_bKeepAlive;     //== m_bStreaming;
	int m_nHttpTimeOut;    // http_timeout;

	std::string m_sIpAdrs;	  //WifiShield server ip == "192.168.4.1"	
	int m_nPort;			  //WifiShield server port == 1900

	std::thread m_threadStreaming;

	int m_bUseStaticIP;
	CString m_sEegDataReading;
	CString* m_psDataReading;

	DWORD m_nSockTimeOut;
public:
	static int m_nFindWifiShieldType;
	static int m_nStreamAcqType;

private:
 	std::string find_wifi_shield_STD();
	std::string find_wifi_shield_PRO();
	std::string find_wifi_shield_UDP();
	std::string find_wifi_shield_TCP();

	virtual int start_stream(int buffer_size, char *streamer_params);

public:
	std::string find_wifi_shield();

 	int wait_for_http_resp(void *request);
	int  link_wifi_shield(const char *ip_addr, int nPort);

protected:
	 int prepare_session_STD();
	 int prepare_session_PRO();
	 int prepare_session_TCPc();
	 int prepare_session_TCPs();
	 int prepare_session_UDPc();
	 int prepare_session_UDPs();

public:
	virtual int prepare_session();
	virtual int start_streamAcq(); //we do not need stream?
	virtual int stop_stream();
	virtual int stop_streamAcq();
	virtual int release_session();
	virtual int send_config(char *config);
	virtual int config_board(char *config);

public:
	virtual void read_thread() = 0;
	int cleanSocket2Wifi();
};

