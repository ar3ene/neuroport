#include "stdafx.h"
#include "MeBoardxjWifiOB.h"
#include <thread>
#include <regex>
#include <sstream>
#include <string.h>
#include <string>
//#include "openbci_helpers.h"
//#include "openbci_wifi_shield_board.h"
//
//#include "json.hpp"
//#include "json\json.hpp"
//#include "json\JsonBsc\qjson.h"
//#include "json\nlohmann\jsonvs2013.hpp"
//#include "json\tao\json.hpp"
#include "json\jsonCpp\json.h"

#define HTTP_IMPLEMENTATION
#include "http\http.h" //http.h"

//using json = nlohmann::json;
 //int CMeBoardxjWifiOB::transaction_size;
 //int CMeBoardxjWifiOB::nOpenBciPkg6Transact;
 //int CMeBoardxjWifiOB::nOpenBciPkgSz33;
//int  CMeBoardxjWifiOB::nOpenBciPkgSz33 = 33;//constexpr
//int CMeBoardxjWifiOB::nOpenBciPkg6Transact = 6; // should be even for correct parsing in daisy//constexpr
//int CMeBoardxjWifiOB::nOpenBciPTsz4Transact = nOpenBciPkgSz33 * nOpenBciPkg6Transact;

int CMeBoardxjWifiOB::m_nFindWifiShieldType = FIND_WIFISHIELDTYPE_UDP;// FIND_WIFISHIELDTYPE_PRO;
int CMeBoardxjWifiOB::m_nStreamAcqType = ACQ_STREAMSOCK_TYPE_STD;


CMeBoardxjWifiOB::CMeBoardxjWifiOB()
	: m_bUseStaticIP(true)
	, m_sEegDataReading(_T(""))
	, m_psDataReading(NULL)
	, m_nSockTimeOut(5000)
	, m_pSocketServerUdp2Wifi(NULL)
	, m_pSocketClientTcp2Wifi(NULL)
	, m_pSocketClientUdp2Wifi(NULL)
{
	m_dSamplingRate = WIFISHIELD_SAMPLRATE;
 	m_nChnl = 0;
	m_pSocketServerTcp2Wifi = NULL;
	m_bKeepAlive = false;
	m_bInitialized = false;
	m_nHttpTimeOut = 10;

}

CMeBoardxjWifiOB::CMeBoardxjWifiOB(int num_channels, struct BrainFlowInputParams params, int board_id)
	: CMeBoardxj(board_id, params)
	, m_bUseStaticIP(true)
	, m_sEegDataReading(_T(""))
	, m_psDataReading(NULL)
 	, m_nSockTimeOut(5000)
	, m_pSocketServerTcp2Wifi(NULL)
 	, m_pSocketServerTcp2Wifi2(NULL)
	, m_pSocketServerUdp2Wifi(NULL)
	, m_pSocketClientTcp2Wifi(NULL)
	, m_pSocketClientUdp2Wifi(NULL)
{
	m_dSamplingRate = WIFISHIELD_SAMPLRATE;
	m_nChnl = num_channels;

	m_bFindWifiShield = false;
	m_bInitialized = false;
	m_bKeepAlive = false;
	m_nHttpTimeOut = 10;

	//m_threadStreaming = NULL;
}

CMeBoardxjWifiOB::~CMeBoardxjWifiOB()
{
	//skip_logs = true;
	release_session();

	cleanSocket2Wifi();

}


int CMeBoardxjWifiOB::cleanSocket2Wifi()
{
	if (m_pSocketServerTcp2Wifi) {
		delete m_pSocketServerTcp2Wifi;	//	m_pSocketServerTcp2Wifi->closeListenClientSocks();
		m_pSocketServerTcp2Wifi = NULL;
	}
	if (m_pSocketServerTcp2Wifi2) {
		delete m_pSocketServerTcp2Wifi2;	//	m_pSocketServerTcp2Wifi->closeListenClientSocks();
		m_pSocketServerTcp2Wifi2 = NULL;
	}

	if (m_pSocketServerUdp2Wifi) {
		delete m_pSocketServerUdp2Wifi;
		m_pSocketServerUdp2Wifi = NULL;
	}
	if (m_pSocketClientTcp2Wifi) {
		delete m_pSocketClientTcp2Wifi;
		m_pSocketClientTcp2Wifi = NULL;
	}
	if (m_pSocketClientUdp2Wifi) {
		delete m_pSocketClientUdp2Wifi;
		m_pSocketClientUdp2Wifi = NULL;
	}

	return true;
}

int CMeBoardxjWifiOB::send_config(char *config)
{
	if (!m_bInitialized) {
		return (int)BrainFlowExitCodes::BOARD_NOT_READY_ERROR;
	}

	std::string url = "http://" + m_paramB.ip_address + "/command";
	Json::Value post_data;//json post_data;
	post_data["command"] = std::string(config);

	Json::StreamWriterBuilder builder;
	std::string post_str = Json::writeString(builder, post_data); // post_data.dump();
	//safe_logger(spdlog::level::info, "command string {}", post_str.c_str());
	///std::string post_str = "command:" + std::string(config);

	http_t *request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
	if (!request) {
		TRACE("error during request creation, to {}", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	int send_res = wait_for_http_resp(request);
	if (send_res != (int)BrainFlowExitCodes::STATUS_OK) {
		http_release(request);
		return send_res;
	}
	http_release(request);

	if (m_bKeepAlive) {
		//safe_logger(spdlog::level::warn,  "You are changing board m_paramB during streaming, it may lead to sync mismatch between data acquisition thread and device");
		TRACE("You are changing board m_paramB during streaming, it may lead to sync mismatch between data acquisition thread and device \n");
	}
	//safe_logger(spdlog::level::warn, "If you change gain you may need to rescale EXG data");

	return (int)BrainFlowExitCodes::STATUS_OK;
}

int CMeBoardxjWifiOB::config_board(char *config)
{
	return send_config(config);
	/*
	//if (!m_bInitialized) {
	//	return BOARD_NOT_READY_ERROR;
	//}
	//int res = validate_config(config);
	//if (res != STATUS_OK) {
	//	return res;
	//}

	//std::string url = "http://" + m_paramB.ip_address + "/command";
	////json post_data;
	////post_data["command"] = std::string(config);
	////std::string post_str = post_data.dump();
	////safe_logger(spdlog::level::info, "command string {}", post_str.c_str());
	//std::string post_str = "command:" + std::string(config);
	//http_t *request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
	//if (!request) {
	//	//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
	//	return GENERAL_ERROR;
	//}
	//int send_res = wait_for_http_resp(request);
	//if (send_res != STATUS_OK) {
	//	http_release(request);
	//	return send_res;
	//}
	//http_release(request);

	//return STATUS_OK;
	*/
}

int CMeBoardxjWifiOB::prepare_session()
{
	switch (m_nStreamAcqType ) {
		case ACQ_STREAMSOCK_TYPE_STD:
			return 	prepare_session_STD();
			break;
		case ACQ_STREAMSOCK_TYPE_PRO:
			return prepare_session_PRO();
			break;
		case ACQ_STREAMSOCK_TYPE_TCPC:
			return prepare_session_TCPc();
				break;
		case ACQ_STREAMSOCK_TYPE_TCPS:
			 return prepare_session_TCPs();
			break;
		case  ACQ_STREAMSOCK_TYPE_UDTC:
			return prepare_session_UDPc();
			break;
		case  ACQ_STREAMSOCK_TYPE_UDTS:
			return prepare_session_UDPs();
			break;
		default:
			ASSERT(false);
			break;
	} 
	
	return false;
}

int CMeBoardxjWifiOB::prepare_session_STD()
{
	if (m_bInitialized) {
		//safe_logger(spdlog::level::info, "Session already prepared");
		return (int)STATUS_OK;
	}
	if (m_paramB.ip_address.empty()) {
		m_paramB.ip_address = find_wifi_shield();
	}
	if ((m_paramB.timeout > 0) && (m_paramB.timeout < 600)) {
		m_nHttpTimeOut = m_paramB.timeout;
	}
	//safe_logger(spdlog::level::info, "use {} as http timeout", m_nHttpTimeOut);
	// user doent need to provide this param because we have only tcp impl,
	// but if its specified and its UDP return an error
	if (m_paramB.ip_protocol == (int)IpProtocolType::UDP) {
		TRACE( "ip protocol for datastream should be tcp \n");//safe_logger(spdlog::level::err, "ip protocol should be tcp");
		return (int)BrainFlowExitCodes::INVALID_ARGUMENTS_ERROR;
	}
	if (!m_paramB.ip_port) {
		TRACE("ip port is empty \n");//safe_logger(spdlog::level::err, "ip port is empty");
		return (int)BrainFlowExitCodes::INVALID_ARGUMENTS_ERROR;
	}

	char local_ip[LOCAL_IPADRES_SZ];
	int res = CMeSocketClientUdp::get_local_ip_addr( const_cast<char *> (m_paramB.ip_address.c_str()), 80, local_ip);
	if (res != 0) {
		TRACE("failed to get local ip addr:%d \n", res);//safe_logger(spdlog::level::err, "failed to get local ip addr: {}", res);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	} 
	TRACE("local ip addr is %s \n", local_ip);//safe_logger(spdlog::level::info, "local ip addr is {}", local_ip);

	m_pSocketServerTcp2Wifi = new CMeSocketServerTcp(local_ip, m_paramB.ip_port, true);
	res = m_pSocketServerTcp2Wifi->bindListen2Socket();
	if (res != (int)SocketServerTCPReturnCodes::STATUS_OK) {
		TRACE("failed to create server socket with addr %s and port %d \n", local_ip, m_paramB.ip_port);//safe_logger(spdlog::level::err, "failed to create server socket with addr {} and port {}",local_ip, m_paramB.ip_port);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	TRACE( "bind socket, port  is %d \n", m_paramB.ip_port);//safe_logger(spdlog::level::trace, "bind socket, port  is {}", m_paramB.ip_port);

	std::string url = "http://" + m_paramB.ip_address + "/board";
	http_t *request = http_get(url.c_str(), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s \n", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	res = wait_for_http_resp(request);
	if (res != (int)STATUS_OK) {
		http_release(request);
		return res;
	}
	http_release(request);

	res = m_pSocketServerTcp2Wifi->acceptClientThread();
	if (res != (int)SocketServerTCPReturnCodes::STATUS_OK) {
		TRACE("Error in accept \n");//safe_logger(spdlog::level::err, "error in accept");
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	url = "http://" + m_paramB.ip_address + "/tcp";
	 
	Json::Value  post_data;
	Json::StreamWriterBuilder builder; //Json::FastWriter writer;
	post_data["ip"] = std::string(local_ip);
	post_data["port"] = m_paramB.ip_port;
	post_data["output"] = std::string("raw");
	post_data["delimiter"] = true;
	post_data["latency"] = 10000;
	std::string post_str = Json::writeString(builder, post_data); // post_data.dump();
	TRACE("configuration string%s \n", post_str);
	//safe_logger(spdlog::level::info, " {}", post_str.c_str());
		//std::string post_str = ("ip:");
		//post_str += std::string(local_ip);
		//post_str += (("port:") + std::to_string(m_paramB.ip_port) + "output: raw"  + "delimiter: 1" + "latency:10000");

	request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	int send_res = wait_for_http_resp(request);
	if (send_res != (int)STATUS_OK) {
		http_release(request);
		return send_res;
	}
	http_release(request);

	// waiting for accept call
	int max_attempts = 10;
	for (int i = 0; i < max_attempts; i++) {
		TRACE("waiting for accept %d/%d", i, max_attempts);//safe_logger(spdlog::level::trace, "waiting for accept {}/{}", i, max_attempts);
		if (m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ){//client_connected) {
			TRACE("Connected \n");//safe_logger(spdlog::level::trace, "connected");
			break;
		} else {
			Sleep(300);
 		}
	}
	if (!m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ ) {// client_connected
		//safe_logger(spdlog::level::trace, "failed to establish connection");
		m_pSocketServerTcp2Wifi->closeListenClientSocks();
		delete m_pSocketServerTcp2Wifi;
		m_pSocketServerTcp2Wifi = NULL;
		return (int)BrainFlowExitCodes::BOARD_NOT_READY_ERROR;
	}

	// freeze sampling rate
	m_bInitialized = true;
	res = send_config(CYTON_WIFI_SR250); //res = config_board("~4"); // for cyton based boards - 1000 for ganglion - 1600
	if (res != (int)STATUS_OK) {
		m_bInitialized = false;
		return res;
	}

	return (int)STATUS_OK;


//	/* 
//	if (m_bInitialized) {
//		//safe_logger(spdlog::level::info, "Session already prepared");
//		return STATUS_OK;
//	}
//	if (m_paramB.ip_address.empty()) {
//		//safe_logger(spdlog::level::warn, "use default ip address 192.168.4.1");
//		m_paramB.ip_address = "192.168.4.1";
//	}
//	if ((m_paramB.timeout > 0) && (m_paramB.timeout < 600)) {
//		m_nHttpTimeOut = m_paramB.timeout;
//	}
//	//safe_logger(spdlog::level::info, "use {} as http timeout", m_nHttpTimeOut);
//	// user doent need to provide this param because we have only tcp impl,
//	// but if its specified and its UDP return an error
//	if (m_paramB.ip_protocol == (int)IpProtocolType::UDP) {
//		//safe_logger(spdlog::level::err, "ip protocol should be tcp");
//		return INVALID_ARGUMENTS_ERROR;
//	}
//	if (!m_paramB.ip_port) {
//		//safe_logger(spdlog::level::err, "ip port is empty");
//		return INVALID_ARGUMENTS_ERROR;
//	}
//	char local_ip[80];
//	int res = CMeSocketClientTcp::get_local_ip_addr(
//		const_cast<char *> (m_paramB.ip_address.c_str()), 80, local_ip);
//	if (res != 0) {
//		//safe_logger(spdlog::level::err, "failed to get local ip addr: {}", res);
//		return GENERAL_ERROR;
//	}
//	//safe_logger(spdlog::level::info, "local ip addr is {}", local_ip);
//
//	m_pSocketServerTcp2Wifi = new CMeSocketServerTcp(local_ip, m_paramB.ip_port);
//	res = m_pSocketServerTcp2Wifi->bind(
//		CMeBoardxjWifiOB::nOpenBciPTsz4Transact); // set min bytes returned by recv
//	if (res != 0) {
//		//safe_logger(spdlog::level::err, "failed to create server socket with addr {} and port {}",
//		//			local_ip, m_paramB.ip_port);
//		return GENERAL_ERROR;
//	}
//	//safe_logger(spdlog::level::trace, "bind socket, port  is {}", m_paramB.ip_port);
//
//	std::string url = "http://" + m_paramB.ip_address + "/board";
//	http_t *request = http_get(url.c_str(), NULL);
//	if (!request) {
//		//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
//		return GENERAL_ERROR;
//	}
//	res = wait_for_http_resp(request);
//	if (res != STATUS_OK) {
//		http_release(request);
//		return res;
//	}
//	http_release(request);
//
//	res = m_pSocketServerTcp2Wifi->accept();
//	if (res != 0) {
//		//safe_logger(spdlog::level::err, "error in accept");
//		return GENERAL_ERROR;
//	}
//	url = "http://" + m_paramB.ip_address + "/tcp";
//
//	//json post_data;
//	//post_data["ip"] = std::string(local_ip);
//	//post_data["port"] = m_paramB.ip_port;
//	//post_data["output"] = std::string("raw");
//	//post_data["delimiter"] = true;
//	//post_data["latency"] = 10000;
//	//std::string post_str = post_data.dump();
//	std::string post_str = ("ip:");
//	post_str += std::string(local_ip);
//	post_str += (("port:") + std::to_string(m_paramB.ip_port) + "output: raw"  + "delimiter: 1" + "latency:10000");
// 	//safe_logger(spdlog::level::info, "configuration string {}", post_str.c_str());
//	request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
//	if (!request) {
//		//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
//		return GENERAL_ERROR;
//	}
//	int send_res = wait_for_http_resp(request);
//	if (send_res != STATUS_OK) {
//		http_release(request);
//		return send_res;
//	}
//	http_release(request);
//
//	// waiting for accept call
//	int max_attempts = 10;
//	for (int i = 0; i < max_attempts; i++) {
//		//safe_logger(spdlog::level::trace, "waiting for accept {}/{}", i, max_attempts);
//		if (m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ) {
//			//safe_logger(spdlog::level::trace, "connected");
//			break;
//		} else {
//#ifdef _WIN32
//			Sleep(300);
//#else
//			usleep(300000);
//#endif
//		}
//	}
//	if (!m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ) {
//		//safe_logger(spdlog::level::trace, "failed to establish connection");
//		m_pSocketServerTcp2Wifi->close();
//		delete m_pSocketServerTcp2Wifi;
//		m_pSocketServerTcp2Wifi = NULL;
//		return BOARD_NOT_READY_ERROR;
//	}
//
//	// freeze sampling rate
//	m_bInitialized = true;
//	res = config_board("~4"); // for cyton based boards - 1000 for ganglion - 1600
//	if (res != STATUS_OK) {
//		m_bInitialized = false;
//		return res;
//	}
//
//	return STATUS_OK;
//	*/
}

int CMeBoardxjWifiOB::prepare_session_PRO()
{
	//1. check parameters;
	if (m_bInitialized) {
		TRACE("Session already prepared \n");
		return (int)STATUS_OK;
	}
	if (m_bUseStaticIP) {
		m_paramB.ip_address = OPENBCI_WIFI_IPADRES;//"0.0.0.0" ;
		m_paramB.ip_port = 80;// 1080;

	} else {
		if (m_paramB.ip_address.empty()) {
			m_paramB.ip_address = find_wifi_shield();
		}
	}

	if ((m_paramB.timeout > 0) && (m_paramB.timeout < 600)) {
		m_nHttpTimeOut = m_paramB.timeout;
	}
	TRACE("Wifi Shield http timeout:%d ", m_nHttpTimeOut);
	
	// user doent need to provide this param because we have only tcp impl, but if its specified and its UDP return an error
	if (m_paramB.ip_protocol == (int)IpProtocolType::UDP) {
		TRACE("ip protocol for datastream should be tcp \n");//safe_logger(spdlog::level::err, "ip protocol should be tcp");
		return (int)BrainFlowExitCodes::INVALID_ARGUMENTS_ERROR;
	}

	if (!m_paramB.ip_port) {
		TRACE("ip port is empty \n"); 
		m_paramB.ip_port = 80;
 	}

	char local_ip[LOCAL_IPADRES_SZ] = { 0 };
	//int res = CMeSocketClientUdp::get_local_ip_addr( const_cast<char *> (m_paramB.ip_address.c_str()), 80, local_ip);
	int res = CMeSocketClientUdp::get_local_ip_addr(const_cast<char *> (m_paramB.ip_address.c_str()), m_paramB.ip_port, local_ip);
	if (res != 0) {
		TRACE("failed to get local ip addr:%d \n", res);//safe_logger(spdlog::level::err, "failed to get local ip addr: {}", res);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	} 
	TRACE("local ip addr is %s \n", local_ip);//safe_logger(spdlog::level::info, "local ip addr is {}", local_ip);

	//prepare socket server with TCP
	cleanSocket2Wifi();
	m_pSocketServerTcp2Wifi = new CMeSocketServerTcp(local_ip, m_paramB.ip_port, true);
	res = m_pSocketServerTcp2Wifi->bindListen2Socket(); //use local IP to bind and listen to Wifi shield?
	if (res != (int)SocketServerTCPReturnCodes::STATUS_OK) {
		TRACE("failed to create server socket with addr %s and port %d \n", local_ip, m_paramB.ip_port);//safe_logger(spdlog::level::err, "failed to create server socket with addr {} and port {}",local_ip, m_paramB.ip_port);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	TRACE( "bind socket, port  is %d \n", m_paramB.ip_port);//safe_logger(spdlog::level::trace, "bind socket, port  is {}", m_paramB.ip_port);
	//accept connection?
	res = m_pSocketServerTcp2Wifi->acceptClientThread();
	if (res != (int)SocketServerTCPReturnCodes::STATUS_OK) {
		TRACE("Error in accept \n");//safe_logger(spdlog::level::err, "error in accept");
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}


	//get Board information 
	std::string url = "http://" + m_paramB.ip_address + "/board";
	http_t *request = http_get(url.c_str(), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s \n", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	res = wait_for_http_resp(request);
	if (res != (int)STATUS_OK) {
		http_release(request);
		return res;
	}
	http_release(request);

	url = "http://" + m_paramB.ip_address + "/tcp";
	 
	//configure board?
	Json::Value  post_data;
	Json::StreamWriterBuilder builder; //Json::FastWriter writer;
	post_data["ip"] = std::string(local_ip);
	post_data["port"] = m_paramB.ip_port;
	post_data["output"] = std::string("raw");
	post_data["delimiter"] = true;
	post_data["latency"] = 10000;
	std::string post_str = Json::writeString(builder, post_data); // post_data.dump();
	TRACE("configuration string%s \n", post_str);

	request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	int send_res = wait_for_http_resp(request);
	if (send_res != (int)STATUS_OK) {
		http_release(request);
		return send_res;
	}
	http_release(request);

	// waiting for accept call
	int max_attempts = 10;
	for (int i = 0; i < max_attempts; i++) {
		TRACE("waiting for accept %d/%d", i, max_attempts);//safe_logger(spdlog::level::trace, "waiting for accept {}/{}", i, max_attempts);
		if (m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ) {//client_connected) {
			TRACE("Connected \n");//safe_logger(spdlog::level::trace, "connected");
			break;
		} else {
			Sleep(300);
		}
	}
	if (!m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ) {// client_connected
		TRACE("failed to establish connection \n");
		m_pSocketServerTcp2Wifi->closeListenClientSocks();
		delete m_pSocketServerTcp2Wifi;
		m_pSocketServerTcp2Wifi = NULL;
		return (int)BrainFlowExitCodes::BOARD_NOT_READY_ERROR;
	}
	// freeze sampling rate
	m_bInitialized = true;
	res = send_config(CYTON_WIFI_SR250); // for cyton based boards - 250 for ganglion - 1600
	//res = config_board("~4"); // for cyton based boards - 1000 for ganglion - 1600
	if (res != (int)STATUS_OK) {
		m_bInitialized = false;
		return res;
	}

	return (int)STATUS_OK;


//	/* 
//	if (m_bInitialized) {
//		//safe_logger(spdlog::level::info, "Session already prepared");
//		return STATUS_OK;
//	}
//	if (m_paramB.ip_address.empty()) {
//		//safe_logger(spdlog::level::warn, "use default ip address 192.168.4.1");
//		m_paramB.ip_address = "192.168.4.1";
//	}
//	if ((m_paramB.timeout > 0) && (m_paramB.timeout < 600)) {
//		m_nHttpTimeOut = m_paramB.timeout;
//	}
//	//safe_logger(spdlog::level::info, "use {} as http timeout", m_nHttpTimeOut);
//	// user doent need to provide this param because we have only tcp impl,
//	// but if its specified and its UDP return an error
//	if (m_paramB.ip_protocol == (int)IpProtocolType::UDP) {
//		//safe_logger(spdlog::level::err, "ip protocol should be tcp");
//		return INVALID_ARGUMENTS_ERROR;
//	}
//	if (!m_paramB.ip_port) {
//		//safe_logger(spdlog::level::err, "ip port is empty");
//		return INVALID_ARGUMENTS_ERROR;
//	}
//	char local_ip[80];
//	int res = CMeSocketClientTcp::get_local_ip_addr(
//		const_cast<char *> (m_paramB.ip_address.c_str()), 80, local_ip);
//	if (res != 0) {
//		//safe_logger(spdlog::level::err, "failed to get local ip addr: {}", res);
//		return GENERAL_ERROR;
//	}
//	//safe_logger(spdlog::level::info, "local ip addr is {}", local_ip);
//
//	m_pSocketServerTcp2Wifi = new CMeSocketServerTcp(local_ip, m_paramB.ip_port);
//	res = m_pSocketServerTcp2Wifi->bind(
//		CMeBoardxjWifiOB::nOpenBciPTsz4Transact); // set min bytes returned by recv
//	if (res != 0) {
//		//safe_logger(spdlog::level::err, "failed to create server socket with addr {} and port {}",
//		//			local_ip, m_paramB.ip_port);
//		return GENERAL_ERROR;
//	}
//	//safe_logger(spdlog::level::trace, "bind socket, port  is {}", m_paramB.ip_port);
//
//	std::string url = "http://" + m_paramB.ip_address + "/board";
//	http_t *request = http_get(url.c_str(), NULL);
//	if (!request) {
//		//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
//		return GENERAL_ERROR;
//	}
//	res = wait_for_http_resp(request);
//	if (res != STATUS_OK) {
//		http_release(request);
//		return res;
//	}
//	http_release(request);
//
//	res = m_pSocketServerTcp2Wifi->accept();
//	if (res != 0) {
//		//safe_logger(spdlog::level::err, "error in accept");
//		return GENERAL_ERROR;
//	}
//	url = "http://" + m_paramB.ip_address + "/tcp";
//
//	//json post_data;
//	//post_data["ip"] = std::string(local_ip);
//	//post_data["port"] = m_paramB.ip_port;
//	//post_data["output"] = std::string("raw");
//	//post_data["delimiter"] = true;
//	//post_data["latency"] = 10000;
//	//std::string post_str = post_data.dump();
//	std::string post_str = ("ip:");
//	post_str += std::string(local_ip);
//	post_str += (("port:") + std::to_string(m_paramB.ip_port) + "output: raw"  + "delimiter: 1" + "latency:10000");
// 	//safe_logger(spdlog::level::info, "configuration string {}", post_str.c_str());
//	request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
//	if (!request) {
//		//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
//		return GENERAL_ERROR;
//	}
//	int send_res = wait_for_http_resp(request);
//	if (send_res != STATUS_OK) {
//		http_release(request);
//		return send_res;
//	}
//	http_release(request);
//
//	// waiting for accept call
//	int max_attempts = 10;
//	for (int i = 0; i < max_attempts; i++) {
//		//safe_logger(spdlog::level::trace, "waiting for accept {}/{}", i, max_attempts);
//		if (m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ) {
//			//safe_logger(spdlog::level::trace, "connected");
//			break;
//		} else {
//#ifdef _WIN32
//			Sleep(300);
//#else
//			usleep(300000);
//#endif
//		}
//	}
//	if (!m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ) {
//		//safe_logger(spdlog::level::trace, "failed to establish connection");
//		m_pSocketServerTcp2Wifi->close();
//		delete m_pSocketServerTcp2Wifi;
//		m_pSocketServerTcp2Wifi = NULL;
//		return BOARD_NOT_READY_ERROR;
//	}
//
//	// freeze sampling rate
//	m_bInitialized = true;
//	res = config_board("~4"); // for cyton based boards - 1000 for ganglion - 1600
//	if (res != STATUS_OK) {
//		m_bInitialized = false;
//		return res;
//	}
//
//	return STATUS_OK;
//	*/
}

int CMeBoardxjWifiOB::prepare_session_TCPc()
{
	//1. check parameters;
	if (m_bInitialized) {
		TRACE("Session already prepared \n");
		return (int)STATUS_OK;
	}
	if (m_bUseStaticIP) {
		m_paramB.ip_address = OPENBCI_WIFI_IPADRES;//"0.0.0.0" ;
		m_paramB.ip_port = 80;// 1080;
	} else {
		if (m_paramB.ip_address.empty()) {
			m_paramB.ip_address = find_wifi_shield();
 		}
	}
 	if (!m_paramB.ip_port) {
		TRACE("ip port is empty \n"); 
		m_paramB.ip_port = 80;
 	}

	if ((m_paramB.timeout > 0) && (m_paramB.timeout < 600)) {
		m_nHttpTimeOut = m_paramB.timeout;
	}
	TRACE("Wifi Shield http timeout:%d ", m_nHttpTimeOut);
	
	// user doent need to provide this param because we have only tcp impl, but if its specified and its UDP return an error
	m_paramB.ip_protocol == (int)IpProtocolType::TCP;
	char local_ip[LOCAL_IPADRES_SZ] = { 0 };
	int res = CMeSocketClient::get_local_ip_addr(const_cast<char *> (m_paramB.ip_address.c_str()), m_paramB.ip_port, local_ip);
	if (res != 0) {
		TRACE("failed to get local ip addr:%d \n", res);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	TRACE("local ip addr is %s \n", local_ip);


	//get Board information 
	std::string url = "http://" + m_paramB.ip_address + "/board";
	http_t *request = http_get(url.c_str(), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s \n", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	res = wait_for_http_resp(request);
	if (res != (int)STATUS_OK) {
		http_release(request);
		return res;
	}
	http_release(request);

	url = "http://" + m_paramB.ip_address + "/tcp";
	 
	//configure board?
	Json::Value  post_data;
	Json::StreamWriterBuilder builder; //Json::FastWriter writer;
	post_data["ip"] = std::string(local_ip);
	post_data["port"] = m_paramB.ip_port;
	post_data["output"] = std::string("raw");
	post_data["delimiter"] = true;
	post_data["latency"] = 10000;
	std::string post_str = Json::writeString(builder, post_data); // post_data.dump();
	TRACE("configuration string%s \n", post_str);

	request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	int send_res = wait_for_http_resp(request);
	if (send_res != (int)STATUS_OK) {
		//http_release(request);
		//return send_res;
	}
	http_release(request);

	// freeze sampling rate
	m_bInitialized = true;
	res = send_config(CYTON_WIFI_SR250);// "~4"); // for cyton based boards - 1000 for ganglion - 1600
	if (res != (int)STATUS_OK) {
		m_bInitialized = false;
		return res;
	}



	//prepare socket server with TCP
	cleanSocket2Wifi();
	m_pSocketClientTcp2Wifi = new CMeSocketClientTcp(OPENBCI_WIFI_IPADRES, m_paramB.ip_port); //local_ip
	res = m_pSocketClientTcp2Wifi->makeSocketConnect2Devc(); //nOpenBciPkgSz33use local IP to bind and listen to Wifi shield?
	if (res != (int)SocketClientTCPReturnCodes::STATUS_OK) {
		delete m_pSocketClientTcp2Wifi;
		m_pSocketClientTcp2Wifi = NULL;
		TRACE("Socket TCP client failed to  socket with addr %s and port %d \n", m_paramB.ip_address, m_paramB.ip_port);//safe_logger(spdlog::level::err, "failed to create server socket with addr {} and port {}",local_ip, m_paramB.ip_port);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	TRACE("bind socket, port  is %d \n", m_paramB.ip_port);//safe_logger(spdlog::level::trace, "bind socket, port  is {}", m_paramB.ip_port);

	return (int)STATUS_OK;

}

int CMeBoardxjWifiOB::prepare_session_TCPs()
{
	//1. check parameters;
	if (m_bInitialized) {
		TRACE("Session already prepared \n");
		return (int)STATUS_OK;
	}
	if (m_bUseStaticIP) {
		m_paramB.ip_address = OPENBCI_WIFI_IPADRES;//"0.0.0.0" ;
		m_paramB.ip_port = 80;// 1080;

	} else {
		if (m_paramB.ip_address.empty()) {
			m_paramB.ip_address = find_wifi_shield();
		}
	}

	if ((m_paramB.timeout > 0) && (m_paramB.timeout < 600)) {
		m_nHttpTimeOut = m_paramB.timeout;
	}
	TRACE("Wifi Shield http timeout:%d ", m_nHttpTimeOut);

	// user doent need to provide this param because we have only tcp impl, but if its specified and its UDP return an error
	if (m_paramB.ip_protocol == (int)IpProtocolType::UDP) {
		TRACE("ip protocol for datastream should be tcp \n");//safe_logger(spdlog::level::err, "ip protocol should be tcp");
		return (int)BrainFlowExitCodes::INVALID_ARGUMENTS_ERROR;
	}

	if (!m_paramB.ip_port) {
		TRACE("ip port is empty \n");
		m_paramB.ip_port = 80;
	}

	char local_ip[LOCAL_IPADRES_SZ] = { 0 };
	int res = CMeSocketClientUdp::get_local_ip_addr(const_cast<char *> (m_paramB.ip_address.c_str()), m_paramB.ip_port, local_ip);
	if (res != 0) {
		TRACE("failed to get local ip addr:%d \n", res);//safe_logger(spdlog::level::err, "failed to get local ip addr: {}", res);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	TRACE("local ip addr is %s \n", local_ip);//safe_logger(spdlog::level::info, "local ip addr is {}", local_ip);

	//prepare socket server with TCP
	cleanSocket2Wifi();
	m_pSocketServerTcp2Wifi2 = new CMeSocketServerTcp2();// local_ip, m_paramB.ip_port, true);
	res = m_pSocketServerTcp2Wifi2->acq1BindListenAccept(IPPROTO_TCP); //use local IP to bind and listen to Wifi shield?
	if (res != (int)SocketServerTCPReturnCodes::STATUS_OK) {
		TRACE("failed to create server socket with addr %s and port %d \n", local_ip, m_paramB.ip_port);//safe_logger(spdlog::level::err, "failed to create server socket with addr {} and port {}",local_ip, m_paramB.ip_port);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	TRACE("bind socket, port  is %d \n", m_paramB.ip_port);//safe_logger(spdlog::level::trace, "bind socket, port  is {}", m_paramB.ip_port);

	//get Board information 
	std::string url = "http://" + m_paramB.ip_address + "/board";
	http_t *request = http_get(url.c_str(), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s \n", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	res = wait_for_http_resp(request);
	if (res != (int)STATUS_OK) {
		http_release(request);
		return res;
	}
	http_release(request);

	url = "http://" + m_paramB.ip_address + "/tcp";

	//configure board?
	Json::Value  post_data;
	Json::StreamWriterBuilder builder; //Json::FastWriter writer;
	post_data["ip"] = std::string(local_ip);
	post_data["port"] = m_paramB.ip_port;
	post_data["output"] = std::string("raw");
	post_data["delimiter"] = true;
	post_data["latency"] = 10000;
	std::string post_str = Json::writeString(builder, post_data); // post_data.dump();
	TRACE("configuration string%s \n", post_str);

	request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	int send_res = wait_for_http_resp(request);
	if (send_res != (int)STATUS_OK) {
		http_release(request);
		return send_res;
	}
	http_release(request);

	// waiting for accept call
	int max_attempts = 10;
	for (int i = 0; i < max_attempts; i++) {
		TRACE("waiting for accept %d/%d", i, max_attempts);//safe_logger(spdlog::level::trace, "waiting for accept {}/{}", i, max_attempts);
		if (m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ) {//client_connected) {
			TRACE("Connected \n");//safe_logger(spdlog::level::trace, "connected");
			break;
		} else {
			Sleep(300);
		}
	}
	if (!m_pSocketServerTcp2Wifi->m_bDevcClient2HostServ) {// client_connected
		m_pSocketServerTcp2Wifi->closeListenClientSocks();
		delete m_pSocketServerTcp2Wifi;
		m_pSocketServerTcp2Wifi = NULL;
		TRACE("failed to establish connection \n");
		return (int)BrainFlowExitCodes::BOARD_NOT_READY_ERROR;
	}
	// freeze sampling rate
	m_bInitialized = true;
	res = send_config(CYTON_WIFI_SR250); // for cyton based boards - 250 for ganglion - 1600
	if (res != (int)STATUS_OK) {
		m_bInitialized = false;
		return res;
	}

	return (int)STATUS_OK;

}

int CMeBoardxjWifiOB::prepare_session_UDPc()
{
	//1. check parameters;
	if (m_bInitialized) {
		TRACE("Session already prepared \n");
		return (int)STATUS_OK;
	}
	if (m_bUseStaticIP) {
		m_paramB.ip_address = OPENBCI_WIFI_IPADRES;//"0.0.0.0" ;
		m_paramB.ip_port = 80;// 1080;
	} else {
		if (m_paramB.ip_address.empty()) {
			m_paramB.ip_address = find_wifi_shield();
 		}
	}
 	if (!m_paramB.ip_port) {
		TRACE("ip port is empty \n"); 
		m_paramB.ip_port = 80;
 	}

	if ((m_paramB.timeout > 0) && (m_paramB.timeout < 600)) {
		m_nHttpTimeOut = m_paramB.timeout;
	}
	TRACE("Wifi Shield http timeout:%d ", m_nHttpTimeOut);
	
	// user doent need to provide this param because we have only tcp impl, but if its specified and its UDP return an error
	m_paramB.ip_protocol == (int)IpProtocolType::TCP;

	char local_ip[LOCAL_IPADRES_SZ] = { 0 };
	int res = CMeSocketClient::get_local_ip_addr(const_cast<char *> (m_paramB.ip_address.c_str()), m_paramB.ip_port, local_ip);
	if (res != 0) {
		TRACE("failed to get local ip addr:%d \n", res);
 		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	} 
	TRACE("local ip addr is %s \n", local_ip); 

	//prepare socket server with TCP
	cleanSocket2Wifi();
	m_pSocketClientUdp2Wifi = new CMeSocketClientUdp(m_paramB.ip_address.c_str(), m_paramB.ip_port);
	res = m_pSocketClientUdp2Wifi->makeSocket(); //nOpenBciPkgSz33use local IP to bind and listen to Wifi shield?
	if (res != (int)SocketClientUDPReturnCodes::STATUS_OK) {
 		TRACE("failed to make socket with addr %s and port %d \n", local_ip, m_paramB.ip_port);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	if (0 != strcpy_s(m_pSocketClientUdp2Wifi->m_cIpHost32, _countof(m_pSocketClientUdp2Wifi->m_cIpHost32), local_ip)) {// _countof(m_cIpDevc32), ip_addr)) {
		TRACE("Copy ip address error \n");//strcpy(this->m_cIpDevc32, ip_addr);
	}
	m_pSocketClientUdp2Wifi->m_nPortHost = 12345;
	res = m_pSocketClientUdp2Wifi->bind2Host();
	if (res != (int)SocketClientUDPReturnCodes::STATUS_OK) {
 		TRACE("failed to bind socket with addr %s and port %d \n", local_ip, m_paramB.ip_port);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	TRACE( "bind socket, port  is %d \n", m_paramB.ip_port);//safe_logger(spdlog::level::trace, "bind socket, port  is {}", m_paramB.ip_port);

	//Get Board information 
	std::string url = "http://" + m_paramB.ip_address + "/board";
	http_t *request = http_get(url.c_str(), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s \n", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	res = wait_for_http_resp(request);
	if (res != (int)STATUS_OK) {
		http_release(request);
		return res;
	}
	http_release(request);

	url = "http://" + m_paramB.ip_address + "/tcp";
	 
	//configure board?
	Json::Value  post_data;
	Json::StreamWriterBuilder builder; //Json::FastWriter writer;
	post_data["ip"] = std::string(local_ip);
	post_data["port"] = m_paramB.ip_port;
	post_data["output"] = std::string("raw");
	post_data["delimiter"] = true;
	post_data["latency"] = 10000;
	std::string post_str = Json::writeString(builder, post_data); // post_data.dump();
	TRACE("configuration string%s \n", post_str);

	request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	int send_res = wait_for_http_resp(request);
	if (send_res != (int)STATUS_OK) {
		//http_release(request);
		//return send_res;
	}
	http_release(request);

	// freeze sampling rate
	m_bInitialized = true;
	res = send_config(CYTON_WIFI_SR250);// "~4"); // for cyton based boards - 1000 for ganglion - 1600
	if (res != (int)STATUS_OK) {
		m_bInitialized = false;
		return res;
	}

	return (int)STATUS_OK;
}

int CMeBoardxjWifiOB::prepare_session_UDPs()
{
	//1. check parameters;
	if (m_bInitialized) {
		TRACE("Session already prepared \n");
		return (int)STATUS_OK;
	}
	if (m_bUseStaticIP) {
		m_paramB.ip_address = OPENBCI_WIFI_IPADRES;//"0.0.0.0" ;
		m_paramB.ip_port = 80;// 1080;

	} else {
		if (m_paramB.ip_address.empty()) {
			m_paramB.ip_address = find_wifi_shield();
		}
	}

	if ((m_paramB.timeout > 0) && (m_paramB.timeout < 600)) {
		m_nHttpTimeOut = m_paramB.timeout;
	}
	TRACE("Wifi Shield http timeout:%d ", m_nHttpTimeOut);

	// user doent need to provide this param because we have only tcp impl, but if its specified and its UDP return an error
	if (m_paramB.ip_protocol == (int)IpProtocolType::UDP) {
		TRACE("ip protocol for datastream should be tcp \n");//safe_logger(spdlog::level::err, "ip protocol should be tcp");
		return (int)BrainFlowExitCodes::INVALID_ARGUMENTS_ERROR;
	}

	if (!m_paramB.ip_port) {
		TRACE("ip port is empty \n");
		m_paramB.ip_port = 80;
	}

	char local_ip[LOCAL_IPADRES_SZ] = { 0 };
	int res = CMeSocketClientUdp::get_local_ip_addr(const_cast<char *> (m_paramB.ip_address.c_str()), m_paramB.ip_port, local_ip);
	if (res != 0) {
		TRACE("failed to get local ip addr:%d \n", res);//safe_logger(spdlog::level::err, "failed to get local ip addr: {}", res);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	TRACE("local ip addr is %s \n", local_ip);//safe_logger(spdlog::level::info, "local ip addr is {}", local_ip);

	//prepare socket server with TCP
	cleanSocket2Wifi();
	m_pSocketServerUdp2Wifi = new CMeSocketServerUdp(m_paramB.ip_port);
	res = m_pSocketServerUdp2Wifi->makeSocketBind2Hostserv(); //use local IP to bind and listen to Wifi shield?
	if (res != (int)SocketServerTCPReturnCodes::STATUS_OK) {
		TRACE("failed to create server socket with addr %s and port %d \n", local_ip, m_paramB.ip_port);//safe_logger(spdlog::level::err, "failed to create server socket with addr {} and port {}",local_ip, m_paramB.ip_port);
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	TRACE("bind socket, port  is %d \n", m_paramB.ip_port);//safe_logger(spdlog::level::trace, "bind socket, port  is {}", m_paramB.ip_port);

	//get Board information 
	std::string url = "http://" + m_paramB.ip_address + "/board";
	http_t *request = http_get(url.c_str(), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s \n", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	res = wait_for_http_resp(request);
	if (res != (int)STATUS_OK) {
		http_release(request);
		return res;
	}
	http_release(request);

	url = "http://" + m_paramB.ip_address + "/tcp";

	//configure board?
	Json::Value  post_data;
	Json::StreamWriterBuilder builder; //Json::FastWriter writer;
	post_data["ip"] = std::string(local_ip);
	post_data["port"] = m_paramB.ip_port;
	post_data["output"] = std::string("raw");
	post_data["delimiter"] = true;
	post_data["latency"] = 10000;
	std::string post_str = Json::writeString(builder, post_data); // post_data.dump();
	TRACE("configuration string%s \n", post_str);

	request = http_post(url.c_str(), post_str.c_str(), strlen(post_str.c_str()), NULL);
	if (!request) {
		TRACE("Error during request creation, to %s", url.c_str());//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return (int)BrainFlowExitCodes::GENERAL_ERROR;
	}
	int send_res = wait_for_http_resp(request);
	if (send_res != (int)STATUS_OK) {
		//http_release(request);
		//return send_res;
	}
	http_release(request);

	// waiting for accept call
	int max_attempts = 10;
	for (int i = 0; i < max_attempts; i++) {
		TRACE("waiting for accept %d/%d", i, max_attempts);//safe_logger(spdlog::level::trace, "waiting for accept {}/{}", i, max_attempts);
		if (m_pSocketServerUdp2Wifi->m_bDevcClient2HostServ) {//client_connected) {
			TRACE("Connected \n");//safe_logger(spdlog::level::trace, "connected");
			break;
		} else {
			Sleep(300);
		}
	}
 	// freeze sampling rate
	m_bInitialized = true;
	res = send_config(CYTON_WIFI_SR250); // for cyton based boards - 250 for ganglion - 1600
	if (res != (int)STATUS_OK) {
		m_bInitialized = false;
		return res;
	}

	return (int)STATUS_OK;

}



int CMeBoardxjWifiOB::start_stream(int buffer_size, char *streamer_params)
{
	if (m_bKeepAlive) {
		//safe_logger(spdlog::level::err, "Streaming thread already running");
		return STREAM_ALREADY_RUN_ERROR;
	}
	if (buffer_size <= 0 || buffer_size > MAX_CAPTURE_SAMPLES) {
		//safe_logger(spdlog::level::err, "invalid array size");
		return INVALID_BUFFER_SIZE_ERROR;
	}

	if (m_pDataBuf) {
		delete m_pDataBuf;
		m_pDataBuf = NULL;
	}


	int res = prepare_streamer(streamer_params);
	if (res != STATUS_OK) {
		return res;
	}
	m_pDataBuf = new CDataBuffer(m_nChnl, buffer_size);
	if (!m_pDataBuf->is_ready()) {
		//safe_logger(spdlog::level::err, "unable to prepare buffer");
		delete m_pDataBuf;
		m_pDataBuf = NULL;
		return INVALID_BUFFER_SIZE_ERROR;
	}

	std::string url = "http://" + m_paramB.ip_address + "/stream/start";
	http_t *request = http_get(url.c_str(), NULL);
	if (!request) {
		//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
		return GENERAL_ERROR;
	}
	int send_res = wait_for_http_resp(request);
	if (send_res != STATUS_OK) {
		http_release(request);
		return send_res;
	}
	http_release(request);

	m_bKeepAlive = true;
	m_threadStreaming = std::thread([this] { this->read_thread(); });
	return STATUS_OK;
}

int CMeBoardxjWifiOB::start_streamAcq()
{
	if (m_bKeepAlive) {
		TRACE("Streaming thread already running");
		return STREAM_ALREADY_RUN_ERROR;
	}

	std::string url = "http://" + m_paramB.ip_address + "/stream/start";
	http_t *request = http_get(url.c_str(), NULL);
	if (!request) {
		TRACE("error during request creation, to %s \n", url.c_str());
		return GENERAL_ERROR;
	}
	int send_res = wait_for_http_resp(request);
	if (send_res != STATUS_OK) {
		http_release(request);
		return send_res;
	}
	http_release(request);

	m_bKeepAlive = true;
	return STATUS_OK;
	// m_threadStreaming = std::thread([this] { this->read_thread(); });

	//if (buffer_size <= 0 || buffer_size > MAX_CAPTURE_SAMPLES) {
	//	//safe_logger(spdlog::level::err, "invalid array size");
	//	return INVALID_BUFFER_SIZE_ERROR;
	//}

	//if (m_pDataBuf) {
	//	delete m_pDataBuf;
	//	m_pDataBuf = NULL;
	//}

	//m_pDataBuf = new CDataBuffer(m_nChnl, buffer_size);
	//if (!m_pDataBuf->is_ready()) {
	//	//safe_logger(spdlog::level::err, "unable to prepare buffer");
	//	delete m_pDataBuf;
	//	m_pDataBuf = NULL;
	//	return INVALID_BUFFER_SIZE_ERROR;
	//}

}

int CMeBoardxjWifiOB::stop_stream()
{
	if (m_bKeepAlive) {
		m_bKeepAlive = false;
		if (m_threadStreaming.joinable()) {
			m_threadStreaming.join();
		}
		if (m_pStreamer) {
			delete m_pStreamer;
			m_pStreamer = NULL;
		}

		std::string url = "http://" + m_paramB.ip_address + "/stream/stop";
		http_t *request = http_get(url.c_str(), NULL);
		if (!request) {
			//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
			return GENERAL_ERROR;
		}
		int send_res = wait_for_http_resp(request);
		if (send_res != STATUS_OK) {
			http_release(request);
			return send_res;
		}
		http_release(request);
		return STATUS_OK;
	} else {
		TRACE("Stop dead streaming...\n");
		return STREAM_THREAD_IS_NOT_RUNNING;
	}
}

int CMeBoardxjWifiOB::stop_streamAcq()
{
	if (m_bKeepAlive) {
		m_bKeepAlive = false;
  
		std::string url = "http://" + m_paramB.ip_address + "/stream/stop";
		http_t *request = http_get(url.c_str(), NULL);
		if (!request) {
			TRACE("error during request creation, to %s \n", url.c_str());
			return GENERAL_ERROR;
		}
		int send_res = wait_for_http_resp(request);
		if (send_res != STATUS_OK) {
			http_release(request);
			return send_res;
		}
		http_release(request);

		return STATUS_OK;
	} else {
		TRACE("Stop dead streaming...\n");
		return STREAM_THREAD_IS_NOT_RUNNING;
	}
}

int CMeBoardxjWifiOB::release_session()
{
	if (m_bInitialized) {
		if (m_bKeepAlive) {
			stop_stream();
		}
		m_bInitialized = false;
	}
	if (m_pSocketServerTcp2Wifi) {
		m_pSocketServerTcp2Wifi->closeListenClientSocks();
		delete m_pSocketServerTcp2Wifi;
		m_pSocketServerTcp2Wifi = NULL;
	}
	return STATUS_OK;
}


std::string CMeBoardxjWifiOB::find_wifi_shield()
{
	switch (m_nFindWifiShieldType) {
		case FIND_WIFISHIELDTYPE_PRO:
			return 	  find_wifi_shield_PRO();
			break;
		case 	FIND_WIFISHIELDTYPE_STD:
			return find_wifi_shield_STD();
			break;
		case FIND_WIFISHIELDTYPE_TCP:
			return find_wifi_shield_TCP();
			break;
		case FIND_WIFISHIELDTYPE_UDP:
			return find_wifi_shield_UDP();
			break;
		default:
			return find_wifi_shield_STD();
			break;
	}

	return 	OPENBCI_WIFI_IPADRES;
}

std::string CMeBoardxjWifiOB::find_wifi_shield_STD()
{

	//safe_logger(spdlog::level::info, "trying to autodiscover wifi shield using SSDP");
	// try to find device using SSDP if there is an error try to use ip address for direct mode
	// instead throwing exception
	m_bFindWifiShield = false;
	m_sIpAdrs = OPENBCI_WIFI_IPADRES; // "192.168.4.1";
	m_nPort = 80;

	CMeSocketClientUdp udp_client;// IPV4_MULTICASET_ADRES, UDP_MULTICASET_PORTNUM); // ssdp ip and port
	udp_client.m_nPortDevc = UDP_MULTICASET_PORTNUM;
	int a = _countof(udp_client.m_cIpDevc32);
	memset(udp_client.m_cIpDevc32, 0, a);
	if (0 != strcpy_s(udp_client.m_cIpDevc32, a, IPV4_MULTICASET_ADRES)) {// _countof(m_cIpDevc32), ip_addr)) {
		TRACE("Copy ip address error \n");//strcpy(this->m_cIpDevc32, ip_addr);
	}
	int res = udp_client.makeSocket();
	if (res != (int)SocketClientUDPReturnCodes::STATUS_OK) {
		TRACE("Failed to connect socket %d \n ", res);// safe_logger(spdlog::level::err, "Failed to connect socket {}", res);
		udp_client.close();
		return m_sIpAdrs;
	}//if (res == (int)SocketClientUDPReturnCodes::STATUS_OK) {
	
	std::stringstream msearch;
	msearch << "M-SEARCH * HTTP/1.1\r\nHost: 239.255.255.250:1900\r\nMAN: ssdp:discover\r\n";
	msearch << "ST: urn:schemas-upnp-org:device:Basic:1\r\n";
	msearch << "MX: 3\r\n";
	msearch << "\r\n";
	msearch << "\r\n";
	size_t nCmdSz = strlen(msearch.str().c_str());// strlen(msearch.str().c_str());
	TRACE("Using search request %s \n", msearch.str().c_str());//safe_logger(spdlog::level::trace, "Using search request {}", msearch.str().c_str());

	res =  udp_client.send2devc(msearch.str().c_str(), nCmdSz);
	if (res == nCmdSz) {//strlen(msearch.str().c_str())) {
		for (int i = 0; i < 3; i++) {
			unsigned char b[250] = { 0 };
			res = udp_client.recv4devc(b, 250);
			if (res > 0) {
				TRACE("OpenBci Wifi Recv %d %s \n", res, b);//safe_logger(spdlog::level::err, "Recv res {}", res);
				std::string response((const char *)b);
				std::regex rgx("LOCATION: http://([0-9]+\.[0-9]+\.[0-9]+\.[0-9]+)");
				std::smatch matches;
				if (std::regex_search(response, matches, rgx) == true) {
					if (matches.size() == 2) {
						m_sIpAdrs = matches.str(1);
						
						m_bFindWifiShield = true;
						TRACE("Found IP address1:%s \n", m_sIpAdrs.c_str());
						break;
					} else {
						TRACE("invalid number of groups found \n");//safe_logger(spdlog::level::err, "invalid number of groups found");
					}
				} else {
					TRACE("failed to find shield ip address \n");//safe_logger(spdlog::level::err, "failed to find shield ip address");
				}
			}
			Sleep(100);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", res, int(nCmdSz));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}
 //
	//udp_client.close();
	if (0 != m_sIpAdrs.compare(OPENBCI_WIFI_IPADRES)) {//s.Find(OPENBCI_WIFI_IPADRES)) {
		m_sIpAdrs = OPENBCI_WIFI_IPADRES;
	}

 	return m_sIpAdrs;
	//m_nPort = 80;
	//CStringA s(m_sIpAdrs.c_str()), sIp(OPENBCI_WIFI_IPADRES);
	//if (0 != s.Find(sIp)) {
	//	m_sIpAdrs = OPENBCI_WIFI_IPADRES;
	//}
	//if (res == 250) {
	//	std::string response((const char *)b);
	//	TRACE("Recived package %s \n", b);//safe_logger(spdlog::level::trace, "Recived package {}", b);
	//	std::regex rgx("LOCATION: http://([0-9]+\.[0-9]+\.[0-9]+\.[0-9]+)");
	//	std::smatch matches;
	//	if (std::regex_search(response, matches, rgx) == true) {
	//		if (matches.size() == 2) {
	//			m_sIpAdrs = matches.str(1);
	//			m_bFindWifiShield = true;
	//		} else {
	//			TRACE("invalid number of groups found \n");//safe_logger(spdlog::level::err, "invalid number of groups found");
	//		}
	//	} else {
	//		TRACE("failed to find shield ip address \n");//safe_logger(spdlog::level::err, "failed to find shield ip address");
	//	}
	//} else 

	/*
	The UPnP stack consists of 6 layers, one of which is optional:

	Discovery
	Description
	Control
	Eventing
	Presentation
	The extra, optional, step is 'addressing'.
	Addressing
	By default a UPnP-capable device tries to get an IP address through DHCP. 
	If no IP address can be obtained through DHCP an address is chosen 
	in the special link local address range (169.254.0.0/16), similar to what is described in RFC 3927.

	Discovery
	When a UPnP capable device joins a network and wants to know what UPnP services are available
	on the network, it sends out a discovery message to the multicast address 239.255.255.250 on port 1900 
	via the UDP protocol. This message contains a header, similar to a HTTP request. 
	This protocol is sometimes referred to as HTTPU (HTTP over UDP):

	M-SEARCH * HTTP/1.1
	HOST: 239.255.255.250:1900
	MAN: ssdp:discover
	MX: 10
	ST: ssdp:all

	All other UPnP devices or programs are required to respond to this message by sending a similar message back 
	to the device, using a UDP unicast, announcing which UPnP profiles the device or program implements. 
	An interesting quirk: it is sent back with UDP unicast to the port the device discovery message was sent 
	from. For every profile it implements one message is sent:

	HTTP/1.1 200 OK
	CACHE-CONTROL:max-age=1800
	EXT:
	LOCATION:http://10.0.0.138:80/IGD.xml
	SERVER:SpeedTouch 510 4.0.0.9.0 UPnP/1.0 (DG233B00011961)
	ST:urn:schemas-upnp-org:service:WANPPPConnection:1
	USN:uuid:UPnP-SpeedTouch510::urn:schemas-upnp-org:service:WANPPPConnection:1

	The above is a slightly edited response that is sent by an Alcatel/Thomson Speedtouch ADSL modem, 
	which implements the WANPPPConnection profile.

	At a regular interval UPnP capable devices or programs have to send a message to announce their services. 
	A notification message is more or less the same as a response message to a discovery, 
	but are sent to the UPnP multicast address 239.255.255.250 on port 1900 via UDP and 
	have the ST header replaced by a similar header called NT.
	Description
	Every profile offers a description of itself and the services it offers and makes this available via XML. 
	The response message from the discovery phase contains a header called LOCATION (case insensitive), 
	which is a URL where a file in XML format can be downloaded. 
	This file describes (or rather: should describe) the profile that the device or program implements, 
	specifically the URLs that the control and eventing phase should send commands to, 
	but possibly also other meta information about a device, such as an icon that should be displayed 
	by Windows Explorer, the manufacturer of the device, and so on.

	There is no default value for this header. In fact, in some devices, especially based on a Broadcom 
	chipset, it is set dynamically at boot time. The only way to be completely sure is to always do
	device discovery.
	Control
	The third step in the protocol is "control": a device or program can ask another device or 
	program to perform an action on the client's behalf, using SOAP. SOAP is a protocol that runs
	over HTTP and uses XML to describe remote procedure calls to a server and return results 
	from those calls. SOAP is mainly used for web based services. For every major programming language 
	libraries are available that can be used to implement SOAP requests and process SOAP responses.

	Requesting a service is done by sending a SOAP request to the so called "control URL" 
	of the control point, with the right parameters. The control URL for a specific profile can
	be found inside the <service> tag in the XML file found at the URL in the LOCATION header f
	rom the Description stage. The <service> tag from the Thomson Speedtouch 510 for
	the WANPPPConnection profile looks like this:

	<service>
	<serviceType>urn:schemas-upnp-org:service:WANPPPConnection:1</serviceType>
	<serviceId>urn:upnp-org:serviceId:wanpppc:pppoa</serviceId>
	<controlURL>/upnp/control/wanpppcpppoa</controlURL>
	<eventSubURL>/upnp/event/wanpppcpppoa</eventSubURL>
	<SCPDURL>/WANPPPConnection.xml</SCPDURL>
	</service>

	For sending SOAP requests only the URL inside the controlURL tag is necessary.  
	It depends on the profile which actions can be performed. The URL found at the URL 
	in the SCPDURL tag is the so called "URL for service description". 
	It describes which SOAP methods can be performed for that profile and what the
	so-called state variables for the profile are.  What is in this file should match the 
	services that are offered by the device, but in practice they don't always seem to match.
	Eventing
	In UPnP there is the concept of so called "state variables". These variables are, 
	as the name says, used for keeping some form of state in UPnP devices and programs. 
	A program can subscribe to state changes: when a state variable is changed, 
	the new state is sent to all programs/devices that have subscribed to the event. 
	A program/device can subscribe to the state variables of a service by subscribing to a URL,
	which can be found in the URL pointed to by LOCATION.

	<service>
	<serviceType>urn:schemas-upnp-org:service:WANPPPConnection:1</serviceType>
	<serviceId>urn:upnp-org:serviceId:wanpppc:pppoa</serviceId>
	<controlURL>/upnp/control/wanpppcpppoa</controlURL>
	<eventSubURL>/upnp/event/wanpppcpppoa</eventSubURL>
	<SCPDURL>/WANPPPConnection.xml</SCPDURL>
	</service>

	The eventing protocol in UPnP is based on GENA.
	Presentation
	The presentation layer in UPnP refers to the human controllable interface, for example, 
	the webinterface on a router. It is surprising to see that these interfaces
	often don't match with the functionality that you can use through SOAP. 
	For example, it is often impossible to even see on a router which portmappings are active, 
	let alone change them.

	UPnP profiles
	Actions and state variables can form a so called 'profile'. The UPnP standardization organizations 
	have standardized a few profiles, which are in widespread use. The most used profiles are:

	Internet Gateway Device (IGD)
	Audio/Video (A/V), basis for DLNA
	Many profiles have subprofiles, which implement specific behaviour, such as the
	WANIPConnection subprofile in the Internet Gateway Device profile. A device can sometimes 
	implement one (sub)profile multiple times. Top level profiles are usually just containers 
	for several subprofiles.
	Implementation caveats
	There are a few things you should keep in mind, if you want to implement UPnP functionality for 
	whatever reason.

	The most important one is that devices will send responses to M-SEARCH requests 
	to the port that was used for sending the request. You will need to have a program listening on
	that port. A good solution is to send from UD port 1900 and reuse the socket. There are some 
	incompatibilities between operating systems how you should do this. An extra benefit is that this
	will also capture a lot of the announcements that are sent regularly over the network.
	
	*/
}
 
std::string CMeBoardxjWifiOB::find_wifi_shield_UDP()
{
	//  find wifi shield using SSDP, if failed, use ip address for direct mode
	m_bFindWifiShield = false;
	m_sIpAdrs = OPENBCI_WIFI_IPADRES; // "192.168.4.1";
	m_nPort = 80;

	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)){
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP); //IPPROTO_UDP  imply UDP
	if (INVALID_SOCKET == sock) {
		TRACE("Could not create socket : %d", WSAGetLastError());
		return false;
	}
	// ensure that library will not hang in blocking recv/send call
	setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));
	setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));

	struct sockaddr_in wifiAdrs;
	ZeroMemory(&wifiAdrs, sizeof(sockaddr_in));
	wifiAdrs.sin_family = AF_INET;
	wifiAdrs.sin_addr.s_addr =   inet_addr(IPV4_MULTICASET_ADRES);// "239.255.255.250");
	wifiAdrs.sin_port = htons(UDP_MULTICASET_PORTNUM);
	//if (connect(sock, (struct sockaddr *)&wifiAdrs, sizeof(wifiAdrs))) {
	//	TRACE("Connect error \n");
	//}

	//send some data;
	//char* message  = "GET / HTTP/1.1\r\n\r\n";
	int iResult = sendto(sock, GETWIFISHIELD_HTTP1_1, strlen(GETWIFISHIELD_HTTP1_1), 0, (struct sockaddr*)&wifiAdrs, sizeof(struct sockaddr_in));
	if (iResult < 0) {	
		TRACE("Send failed \n");
		//return false;
	}
	//Receive a reply from the server
	char server_reply[2000] = { 0 };
	int nSz = sizeof(struct sockaddr_in);
	iResult = recvfrom(sock, server_reply, 2000, 0, (struct sockaddr*)&wifiAdrs, &nSz);
	if (iResult < 0){
		TRACE("recv failed");
	}  
	TRACE("Using search request %s \n", server_reply);//safe_logger(spdlog::level::trace, "Using search request {}", msearch.str().c_str());
	 

	TRACE("Using search request %s \n", MULTICAST_WIFISHIELD_OPENBCI);//safe_logger(spdlog::level::trace, "Using search request {}", msearch.str().c_str());
	int nSnd = sendto(sock, MULTICAST_WIFISHIELD_OPENBCI, strlen(MULTICAST_WIFISHIELD_OPENBCI), 0, (struct sockaddr*)&wifiAdrs, sizeof(struct sockaddr_in));
	if (nSnd > 0) {
		TRACE("\n\nwaiting to recv:\n");
		for (int i = 0; i < 3; i++) {
			char rcvdbuff[1000] = { 0 };
			memset(rcvdbuff, 0, sizeof(rcvdbuff));

			int nAdrSz = sizeof(struct sockaddr_in);
			int nRcv = recvfrom(sock, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&wifiAdrs, &nAdrSz);
			if (nRcv > 0) {
				rcvdbuff[nRcv - 1] = '\0';
				TRACE("OpenBci Wifi Recv %d %s \n", nRcv, rcvdbuff);//safe_logger(spdlog::level::err, "Recv res {}", res);
				std::string response((const char *)rcvdbuff);
				std::regex rgx("LOCATION: http://([0-9]+\.[0-9]+\.[0-9]+\.[0-9]+)");
				std::smatch matches;
				if (std::regex_search(response, matches, rgx) == true) {
					if (matches.size() == 2) {
						m_sIpAdrs = matches.str(1);
						m_bFindWifiShield = true;
						TRACE("Found IP address1:%s \n", m_sIpAdrs.c_str());
						break;
					} else {
						TRACE("invalid number of groups found \n");//safe_logger(spdlog::level::err, "invalid number of groups found");
					}
				} else {
					TRACE("failed to find shield ip address \n");//safe_logger(spdlog::level::err, "failed to find shield ip address");
				}
			}
			Sleep(3 * 1000);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", nSnd, int(strlen(MULTICAST_WIFISHIELD_OPENBCI)));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}

	closesocket(sock);
	WSACleanup();
	if (0 != m_sIpAdrs.compare(OPENBCI_WIFI_IPADRES)) {//s.Find(OPENBCI_WIFI_IPADRES)) {
		m_sIpAdrs = OPENBCI_WIFI_IPADRES;
	}
	m_nPort = 80;
	return m_sIpAdrs;
	//#define SERVERPORT 80 //3589
	//	char msearchx[] = "M-SEARCH * HTTP/1.1\r\n"\
	//		"HOST: 239.255.255.250:1900\r\n"\
	//		"MAN: \ssdp:discover\r\n"\
	//		"ST: urn:schemas-upnp-org:device:Basic:1\r\n"\
	//		"MX: 3\r\n"\
	//		"\r\n"; // "USER-AGENT: RTLINUX/5.0 UDAP/2.0 printer/4\r\n\r\n";
	//	size_t nCmdSz = strlen(msearchx);// strlen(msearch.str().c_str());
	//
	//std::stringstream msearch;
	//msearch << "M-SEARCH * HTTP/1.1\r\nHost: 239.255.255.250:1900\r\nMAN: ssdp:discover\r\n";
	//msearch << "ST: urn:schemas-upnp-org:device:Basic:1\r\n";
	//msearch << "MX: 3\r\n";
	//msearch << "\r\n";
	//msearch << "\r\n";
	//const char* msearchx = msearch.str().c_str();
	//size_t nCmdSz = strlen(msearch.str().c_str());// strlen(msearch.str().c_str());


	////bind local;
	//// set content of struct saddr and imreq to zero
	//struct sockaddr_in adrs4bind;
	//memset(&adrs4bind, 0, sizeof(struct sockaddr_in));
	//adrs4bind.sin_family = PF_INET;
	//adrs4bind.sin_port = htons(0); // Use the first free port
	//adrs4bind.sin_addr.s_addr = htonl(INADDR_ANY); // bind socket to any interface


}
 
std::string CMeBoardxjWifiOB::find_wifi_shield_TCP()
{
	//  find wifi shield using SSDP, if failed, use ip address for direct mode
	m_bFindWifiShield = false;
	m_sIpAdrs = OPENBCI_WIFI_IPADRES; // "192.168.4.1";
	m_nPort = 80;

	// Initialize Winsock
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed with error: %d\n", iResult);
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return m_sIpAdrs;
 	}

	SOCKET sockWifi = INVALID_SOCKET;
	{ //try to find the 
		struct addrinfo *result = NULL, *ptr = NULL, hints;
		ZeroMemory(&hints, sizeof(hints));
		hints.ai_family = AF_INET;	//AF_UNSPEC
		hints.ai_socktype = SOCK_STREAM;
		hints.ai_protocol = IPPROTO_TCP;

		// Resolve the Wifi shield server address and port
		iResult = getaddrinfo(OPENBCI_WIFI_IPADRES, OPENBCI_WIFI_SERVICENAME, &hints, &result);
		if (iResult != 0) {
			TRACE("getaddrinfo failed with error: %d\n", iResult);
			WSACleanup();
			return m_sIpAdrs;
		}

		// Attempt to connect to an address until one succeeds
		for (ptr = result; ptr != NULL; ptr = ptr->ai_next) {

			// Create a SOCKET for connecting to server
			sockWifi = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
			if (sockWifi == INVALID_SOCKET) {
				TRACE("socket failed with error: %ld\n", WSAGetLastError());
				continue;
				//WSACleanup();
				//return m_sIpAdrs;
			} else {
				TRACE("find sock  family %d type%d protocol%d \n", ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
 			}

			// Connect to server.
			iResult = connect(sockWifi, ptr->ai_addr, (int)ptr->ai_addrlen);
			if (iResult == SOCKET_ERROR) {
				closesocket(sockWifi);
				sockWifi = INVALID_SOCKET;
				continue;
			} else {
				struct sockaddr_in *sin = (struct sockaddr_in *)ptr->ai_addr;
				if (sin) {
					CStringA ipAdrsx;
					ipAdrsx.Format("%s", inet_ntoa(sin->sin_addr));
					if (0 == ipAdrsx.CompareNoCase(OPENBCI_WIFI_IPADRES)) {
						m_bFindWifiShield = true;
						break;
					}
				}
				CMeSocket::tracesockAdr(ptr->ai_addr, "FindWifiShieldTcp adrs:");
 			}
		}

		freeaddrinfo(result);

	}



	if (sockWifi == INVALID_SOCKET) {
		TRACE("Unable to find and connect to server!\n");

		sockWifi = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); //SOCK_STREAM  imply TCP
		if (INVALID_SOCKET == sockWifi) {
			TRACE("Could not create socket : %d", WSAGetLastError());
			WSACleanup();
			return m_sIpAdrs;
		}

		struct sockaddr_in wifiAdrs;
		ZeroMemory(&wifiAdrs, sizeof(sockaddr_in));
		wifiAdrs.sin_family = AF_INET;
		wifiAdrs.sin_addr.s_addr = inet_addr(OPENBCI_WIFI_IPADRES);// "192.168.4.1");
		wifiAdrs.sin_port = htons(OPENBCI_WIFI_HTTP_PORT);
		iResult = connect(sockWifi, (struct sockaddr *)&wifiAdrs, sizeof(wifiAdrs));
		if (iResult == SOCKET_ERROR) {
			closesocket(sockWifi);
			sockWifi = INVALID_SOCKET;
			WSACleanup();
			return m_sIpAdrs;
		} else {
			m_bFindWifiShield = true;
			CMeSocket::getSockInfo(sockWifi, "FindWifiShieldTcp");
		}
	}

  	// ensure that library will not hang in blocking recv/send call
	setsockopt(sockWifi, SOL_SOCKET, SO_RCVTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));
	setsockopt(sockWifi, SOL_SOCKET, SO_SNDTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));

	//send some data;
	//char* message  = "GET / HTTP/1.1\r\n\r\n";
	iResult = send(sockWifi, GETWIFISHIELD_HTTP1_1, strlen(GETWIFISHIELD_HTTP1_1), 0);
	if (iResult < 0) {	
		TRACE("Send failed \n");
		//return false;
	}
	//Receive a reply from the server
	char server_reply[2000] = { 0 };
	iResult = recv(sockWifi, server_reply, 2000, 0);
	if (iResult <= 0) {
		TRACE("recv failed \n");
	} else {
		server_reply[iResult - 1] = '\0';
		TRACE("\n %s \n", server_reply);
	}
 
	//TRACE("Using search request %s \n", MULTICAST_WIFISHIELD_OPENBCI);//safe_logger(spdlog::level::trace, "Using search request {}", msearch.str().c_str());
	int nSnd = send(sockWifi, MULTICAST_WIFISHIELD_OPENBCI, strlen(MULTICAST_WIFISHIELD_OPENBCI), 0);// (struct sockaddr*)&wifiAdrs, sizeof(struct sockaddr_in));
	if (nSnd > 0) {
		for (int i = 0; i < 3; i++) {
			char rcvdbuff[2000] = { 0 };
			memset(rcvdbuff, 0, sizeof(rcvdbuff));

			int nAdrSz = sizeof(struct sockaddr_in);
			//int nRcv = recvfrom(sockWifi, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&wifiAdrs, &nAdrSz);
			int nRcv = recv(sockWifi, rcvdbuff, sizeof(rcvdbuff), 0);// (struct sockaddr *)&wifiAdrs, &nAdrSz);
			if (nRcv > 0) {
				rcvdbuff[nRcv - 1] = '\0';
				TRACE("\n%d OpenBci Wifi Recv %d %s \n", i, nRcv, rcvdbuff);
				std::string response((const char *)rcvdbuff);
				std::regex rgx("LOCATION: http://([0-9]+\.[0-9]+\.[0-9]+\.[0-9]+)");
				std::smatch matches;
				if (std::regex_search(response, matches, rgx) == true) {
					if (matches.size() == 2) {
						m_sIpAdrs = matches.str(1);
						m_bFindWifiShield = true;
						TRACE("Found IP address1:%s \n", m_sIpAdrs.c_str());
						//break;
					} else {
						TRACE("invalid number of groups found \n");//safe_logger(spdlog::level::err, "invalid number of groups found");
					}
				} else {
					TRACE("failed to find shield ip address \n");//safe_logger(spdlog::level::err, "failed to find shield ip address");
				}
			}
			Sleep(3 * 1000);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", nSnd, int(strlen(MULTICAST_WIFISHIELD_OPENBCI)));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}


	closesocket(sockWifi);
	WSACleanup();
	if (0 != m_sIpAdrs.compare(OPENBCI_WIFI_IPADRES)) {//s.Find(OPENBCI_WIFI_IPADRES)) {
		m_sIpAdrs = OPENBCI_WIFI_IPADRES;
	}
	m_nPort = 80;
	return m_sIpAdrs;

}

std::string CMeBoardxjWifiOB::find_wifi_shield_PRO()
{

	//safe_logger(spdlog::level::info, "trying to autodiscover wifi shield using SSDP");
	// try to find device using SSDP if there is an error try to use ip address for direct mode
	// instead throwing exception
	m_bFindWifiShield = false;
	m_sIpAdrs = OPENBCI_WIFI_IPADRES; // "192.168.4.1";
	m_nPort = 80;

	//sockaddr_in* sockAdr4 = NULL;
 
	//CMeSocketClientUdp udp_client(IPV4_MULTICASET_ADRES, UDP_PORT_NUM); // ssdp ip and port
	CMeSocketClientUdp udp_client(IPV4_MULTICASET_ADRES, UDP_MULTICASET_PORTNUM); // ssdp ip and port
	int res = udp_client.makeSocket();
	if (res != (int)SocketClientUDPReturnCodes::STATUS_OK) {
		TRACE("Failed to connect socket %d \n ", res);// safe_logger(spdlog::level::err, "Failed to connect socket {}", res);
		udp_client.close();
		return m_sIpAdrs;// sockAdr4;
	}//if (res == (int)SocketClientUDPReturnCodes::STATUS_OK) {

	//TRACE("Using search request %s \n", msearchx);//safe_logger(spdlog::level::trace, "Using search request {}", msearch.str().c_str());
	res = udp_client.send2devc(MULTICAST_WIFISHIELD_OPENBCI, strlen(MULTICAST_WIFISHIELD_OPENBCI));
	if (res == strlen(MULTICAST_WIFISHIELD_OPENBCI)) {
		for (int i = 0; i < 3; i++) {
			unsigned char b[251] = { 0 };
			res = udp_client.recv4devc(b, 250);
			if (res > 0) {
				TRACE("Recived package %d %s \n", res, b);//safe_logger(spdlog::level::trace, "Recived package {}", b);
				std::string response((const char *)b);
				std::regex rgx("LOCATION: http://([0-9]+\.[0-9]+\.[0-9]+\.[0-9]+)");
				std::smatch matches;
				if (std::regex_search(response, matches, rgx) == true) {
					if (matches.size() == 2) {
						m_sIpAdrs = matches.str(1);
						m_bFindWifiShield = true;
						TRACE("Found IP address2:%s \n", m_sIpAdrs.c_str());
						break;
					} else {
						TRACE("invalid number of groups found \n");//safe_logger(spdlog::level::err, "invalid number of groups found");
					}
				} else {
					TRACE("failed to find shield ip address \n");//safe_logger(spdlog::level::err, "failed to find shield ip address");
				}
			} else {
				TRACE("OpenBci Wifi Recv %d \n", res);//safe_logger(spdlog::level::err, "Recv res {}", res);
			}
			Sleep(100);

		}
	} else {
		TRACE("CMeSocketClientUdp send res%d  to OpenBci Wifi Recv \n", res);////safe_logger(spdlog::level::err, "Sent res {}", res);
	}
	udp_client.close();

	//setup default
	//CStringA s(m_sIpAdrs.c_str()), sIp("192.168.4.1");// OPENBCI_WIFI_IPADRES);
	if (0 != m_sIpAdrs.compare(OPENBCI_WIFI_IPADRES)){//s.Find(OPENBCI_WIFI_IPADRES)) {
		m_sIpAdrs = OPENBCI_WIFI_IPADRES;
	}
	m_nPort = 80;

	return m_sIpAdrs;
	/*

	M-SEARCH * HTTP/1.1
	HOST: 239.255.255.250:1900
	MAN: "ssdp:discover"
	MX: seconds to delay response
	ST: search target

	//char msearchx[] = "M-SEARCH * HTTP/1.1\r\n"\
	//	"HOST: 239.255.255.250:1900\r\n"\
	//	"MAN: ssdp:discover\r\n"\
	//	"ST: urn:schemas-upnp-org:device:Basic:1\r\n"\
	//	"MX: 3\r\n"\
	//	"\r\n\r\n"; // "USER-AGENT: RTLINUX/5.0 UDAP/2.0 printer/4\r\n\r\n";



HTTP / 1.1 200 OK
EXT :
CACHE - CONTROL : max - age = 1200 == seconds until advertisement expires
SERVER : Arduino / 1.0 UPNP / 1.1 PTW - 0001 - C92A / 929000226503
 USN : uuid : 38323636 - 4558 - 4dda - 9188 - cda0e645c92a  == advertisement UUID
 ST : urn : schemas - upnp - org : device : Basic : 1     == search target
LOCATION : http ://0.0.0.0:80/description.xml   ==URL for UPnp description for toot device


//std::stringstream msearch;
//msearch << "M-SEARCH * HTTP/1.1\r\nHost: 239.255.255.250:1900\r\nMAN: ssdp:discover\r\n";
//msearch << "ST: urn:schemas-upnp-org:device:Basic:1\r\n";
//msearch << "MX: 3\r\n";//seconds to delay response
//msearch << "\r\n";
//msearch << "\r\n";
	*/
}

int CMeBoardxjWifiOB::link_wifi_shield(const char *ip_addr, int nPort)
{
	if (-1 == nPort) {
		nPort = UDP_MULTICASET_PORTNUM;
	}

	CMeSocketClientUdp udp_client(ip_addr, nPort); // ssdp ip and port
	int res = udp_client.makeSocket();
	if (res != (int)SocketClientUDPReturnCodes::STATUS_OK) {
		TRACE("Failed to connect socket %d \n ", res);// safe_logger(spdlog::level::err, "Failed to connect socket {}", res);
		udp_client.close();
		return false;
	}//if (res == (int)SocketClientUDPReturnCodes::STATUS_OK) {
	
	std::stringstream msearch;
	msearch << "M-SEARCH * HTTP/1.1\r\nHost: 239.255.255.250:1900\r\nMAN: ssdp:discover\r\n";
	msearch << "ST: urn:schemas-upnp-org:device:Basic:1\r\n";
	msearch << "MX: 3\r\n";
	msearch << "\r\n";
	msearch << "\r\n";

	TRACE("Using search request %s \n", msearch.str().c_str());//safe_logger(spdlog::level::trace, "Using search request {}", msearch.str().c_str());
	std::string newIpAdrs; 
	res = udp_client.send2devc(msearch.str().c_str(), strlen(msearch.str().c_str()));
	if (res == strlen(msearch.str().c_str())) {
		unsigned char b[250] = { 0 };
		res = udp_client.recv4devc(b, 250);
		if (res == 250) {
			std::string response((const char *)b);
			TRACE("Recived package %s \n", b);//safe_logger(spdlog::level::trace, "Recived package {}", b);
			std::regex rgx("LOCATION: http://([0-9]+\.[0-9]+\.[0-9]+\.[0-9]+)");
			std::smatch matches;
			if (std::regex_search(response, matches, rgx) == true) {
				if (matches.size() == 2) {
					newIpAdrs = matches.str(1);
				} else {
					TRACE("invalid number of groups found \n");//safe_logger(spdlog::level::err, "invalid number of groups found");
				}
			} else {
				TRACE("failed to find shield ip address \n");//safe_logger(spdlog::level::err, "failed to find shield ip address");
			}
		} else {
			TRACE("OpenBci Wifi Recv %d \n", res);//safe_logger(spdlog::level::err, "Recv res {}", res);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d  to OpenBci Wifi Recv \n", res);////safe_logger(spdlog::level::err, "Sent res {}", res);
	}


	udp_client.close();

	//safe_logger(spdlog::level::info, "use ip address {}", ip_address.c_str());
	return true;// ip_address;
}

int CMeBoardxjWifiOB::wait_for_http_resp(void *pRequest)
{ 
	http_t* request = (http_t*)pRequest; 
	if (!request) return false;//by jing

	http_status_t status = HTTP_STATUS_PENDING;
	int prev_size = -1;
	int sleep_interval = 10;
	int max_attempts = (m_nHttpTimeOut * 1000) / sleep_interval;
	int i = 0;
	while (status == HTTP_STATUS_PENDING) {
		i++;
		if (i >= max_attempts){//(i == max_attempts) {
			TRACE("still pending after %d seconds \n", m_nHttpTimeOut);//safe_logger(spdlog::level::err, "still pending after {} seconds", m_nHttpTimeOut);
			return BOARD_WRITE_ERROR;
		}

		status = http_process(request);
		if (prev_size != (int)request->response_size) {
			prev_size = (int)request->response_size;

			TRACE("recieved %d bytes  \n", (int)request->response_size);
			TRACE("HTTP response code: %d \n", request->status_code);// 
			if (request->response_data != NULL) {
				TRACE("HTTP response data: %s \n", CString((char const *)request->response_data));//safe_logger( spdlog::level::trace, "response data {}", (char const *)request->response_data);
			}
			if (request->reason_phrase != NULL) {
				TRACE("HTTP response phase: %s \n", CString((char const *)request->reason_phrase));
			}
			if (request->content_type != NULL) {
				TRACE("HTTP response phase: %s \n", CString((char const *)request->content_type));
			}
		}
		Sleep((int)(sleep_interval));
	}

	if (status == HTTP_STATUS_FAILED) {
		TRACE("Http request to OpenBCI Wifi shield failed \n");
		return BOARD_WRITE_ERROR;
	}

	return STATUS_OK;
	/*
	    http_status_t status;
    int status_code;
    char const *reason_phrase;
    char const *content_type;
    size_t response_size;
    void *response_data;

	*/
}
