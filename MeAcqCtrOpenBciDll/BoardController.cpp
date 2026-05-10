#include "stdafx.h"
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
// windows sockets version 2 should be added before windows.h(seems like there is a version
// conflict), windows sockets are used for wifi boards
#include <windows.h>
#endif

#include <map>
#include <memory>
#include <mutex>
#include <utility>

#include "MeBoardxj.h" //board.h"
#include "BoardController.h"//#include "board_controller.h"

#include "MeBoard06SerialCytonDaisy.h"//cyton.h"
#include "MeBoard04SerialCyton.h" ////#include "cyton_daisy.h"
#include "MeBoardxjWifiOBxjCyton.h" //cyton_daisy_wifi.h"
#include "MeBoardxjWifiOBxjCytonDaisy.h" //cyton_wifi.h"
#include "MeBoardxjStream.h" ////#include "streaming_board.h"
#include "MeBoardxjSynthetic.h" //#include "synthetic_board.h"
#include "MeBoardxjWifiOBxjGanglion.h" //#include "ganglion_wifi.h"


//#include "brainbit.h"
//#include "brainflow_input_params.h"
//#include "MeBoardxjGanglion.h" //#include "ganglion.h"
//#include "novaxr.h"


//#include "unicorn_board.h"
//
//#include "json.hpp"
//
//using json = nlohmann::json;
//#include "json\jsonCpp\json.h"
//
//
//std::map<std::pair<int, struct BrainFlowInputParams>, std::shared_ptr<CMeBoardxj>> boards;
////std::mutex mutex;	   //disabled by jing
//
//std::pair<int, struct BrainFlowInputParams> get_key(int board_id, struct BrainFlowInputParams params);
//static int check_board_session(int board_id, char *json_brainflow_input_params, std::pair<int, struct BrainFlowInputParams> &key, bool log_error = true);
//static int string_to_brainflow_input_params( const char *json_brainflow_input_params, struct BrainFlowInputParams *params);
//
//
//int prepare_session(int board_id, char *json_brainflow_input_params)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//
//	//CMeBoardxj::board_logger->info("incomming json: {}", json_brainflow_input_params);
//	struct BrainFlowInputParams params;
//	int res = string_to_brainflow_input_params(json_brainflow_input_params, &params);
//	if (res != STATUS_OK) {
//		return res;
//	}
//
//	std::pair<int, struct BrainFlowInputParams> key = get_key(board_id, params);
//	if (boards.find(key) != boards.end()) {
//		//CMeBoardxj::board_logger->error(
//		//	"CMeBoardxj with id {} and the same config already exists", board_id);
//		return ANOTHER_BOARD_IS_CREATED_ERROR;
//	}
//
//	std::shared_ptr<CMeBoardxj> board = NULL;
//	switch (board_id) {
//		case STREAMING_BOARD:
//			board = std::shared_ptr<CMeBoardxj>(new CMeBoardxjStream(params));
//			break;
//		case SYNTHETIC_BOARD:
//			board = std::shared_ptr<CMeBoardxj>(new CMeBoardxjSynthetic(params));
//			break;
//		case CYTON_BOARD:
//			board = std::shared_ptr<CMeBoardxj>(new CMeBoardxjSerialOBxjCyton(params));
//			break;
//		case CYTON_DAISY_BOARD:
//			board = std::shared_ptr<CMeBoardxj>(new CMeBoardxjSerialOBxjCytonDaisy(params));
//			break;
//		case CYTON_WIFI_BOARD:
//			board = std::shared_ptr<CMeBoardxj>(new CMeBoardxjWifiOBxjCyton(params));
//			break;
//		case CYTON_DAISY_WIFI_BOARD:
//			board = std::shared_ptr<CMeBoardxj>(new CMeBoardxjWifiOBxjCytonDaisy(params));
//			break;
//		case GANGLION_WIFI_BOARD:
//			board = std::shared_ptr<CMeBoardxj>(new CMeBoardxjWifiOBxjGanglion(params));
//			break;	
//		//case GANGLION_BOARD:
//		//	board = std::shared_ptr<CMeBoardxj>(new CMeBoardxjGanglion(params));
//		//	break;
//
//		//case NOVAXR_BOARD:
//		//	board = std::shared_ptr<CMeBoardxj>(new NovaXR(params));
//		//	break;
//		//case BRAINBIT_BOARD:
//		//	board = std::shared_ptr<CMeBoardxj>(new BrainBit(params));
//		//	break;
//		//case UNICORN_BOARD:
//		//	board = std::shared_ptr<CMeBoardxj>(new UnicornBoard(params));
//		//	break;
//		default:
//			return UNSUPPORTED_BOARD_ERROR;
//	}
//	res = board->prepare_session();
//	if (res != STATUS_OK) {
//		board = NULL;
//	} else {
//		boards[key] = board;
//	}
//	return res;
//}
//
//int is_prepared(int *prepared, int board_id, char *json_brainflow_input_params)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//
//	std::pair<int, struct BrainFlowInputParams> key;
//	int res = check_board_session(board_id, json_brainflow_input_params, key, false);
//	if (res == STATUS_OK) {
//		*prepared = 1;
//	}
//	if (res == BOARD_NOT_CREATED_ERROR) {
//		*prepared = 0;
//		res = STATUS_OK;
//	}
//	return res;
//}
//
//int start_stream( int buffer_size, char *streamer_params, int board_id, char *json_brainflow_input_params)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//
//	std::pair<int, struct BrainFlowInputParams> key;
//	int res = check_board_session(board_id, json_brainflow_input_params, key, false);
//	if (res != STATUS_OK) {
//		return res;
//	}
//	auto board_it = boards.find(key);
//	return board_it->second->start_stream(buffer_size, streamer_params);
//}
//
//int stop_stream(int board_id, char *json_brainflow_input_params)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//
//	std::pair<int, struct BrainFlowInputParams> key;
//	int res = check_board_session(board_id, json_brainflow_input_params, key, false);
//	if (res != STATUS_OK) {
//		return res;
//	}
//	auto board_it = boards.find(key);
//	return board_it->second->stop_stream();
//}
//
//int release_session(int board_id, char *json_brainflow_input_params)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//
//	std::pair<int, struct BrainFlowInputParams> key;
//	int res = check_board_session(board_id, json_brainflow_input_params, key, false);
//	if (res != STATUS_OK) {
//		return res;
//	}
//	auto board_it = boards.find(key);
//	res = board_it->second->release_session();
//	boards.erase(board_it);
//	return res;
//}
//
//int get_current_board_data(int num_samples, double *data_buf, int *returned_samples, int board_id, char *json_brainflow_input_params)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//
//	std::pair<int, struct BrainFlowInputParams> key;
//	int res = check_board_session(board_id, json_brainflow_input_params, key, false);
//	if (res != STATUS_OK) {
//		return res;
//	}
//	auto board_it = boards.find(key);
//	return board_it->second->get_current_board_data(num_samples, data_buf, returned_samples);
//}
//
//int get_board_data_count(int *result, int board_id, char *json_brainflow_input_params)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//
//	std::pair<int, struct BrainFlowInputParams> key;
//	int res = check_board_session(board_id, json_brainflow_input_params, key, false);
//	if (res != STATUS_OK) {
//		return res;
//	}
//	auto board_it = boards.find(key);
//	return board_it->second->get_board_data_count(result);
//}
//
//int get_board_data( int data_count, double *data_buf, int board_id, char *json_brainflow_input_params)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//
//	std::pair<int, struct BrainFlowInputParams> key;
//	int res = check_board_session(board_id, json_brainflow_input_params, key, false);
//	if (res != STATUS_OK) {
//		return res;
//	}
//	auto board_it = boards.find(key);
//	return board_it->second->get_board_data(data_count, data_buf);
//}
//
//int config_board(char *config, int board_id, char *json_brainflow_input_params)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//
//	std::pair<int, struct BrainFlowInputParams> key;
//	int res = check_board_session(board_id, json_brainflow_input_params, key, false);
//	if (res != STATUS_OK) {
//		return res;
//	}
//	auto board_it = boards.find(key);
//	return board_it->second->config_board(config);
//}
//
///////////////////////////////////////////////////
////////////////////// helpers ////////////////////
///////////////////////////////////////////////////
//
//std::pair<int, struct BrainFlowInputParams> get_key( int board_id, struct BrainFlowInputParams params)
//{
//	std::pair<int, struct BrainFlowInputParams> key = std::make_pair(board_id, params);
//	return key;
//}
//
//int check_board_session(int board_id, char *json_brainflow_input_params,  std::pair<int, struct BrainFlowInputParams> &key, bool log_error)
//{
//	struct BrainFlowInputParams params;
//	int res = string_to_brainflow_input_params(json_brainflow_input_params, &params);
//	if (res != STATUS_OK) {
//		return res;
//	}
//
//	key = get_key(board_id, params);
//
//	if (boards.find(key) == boards.end()) {
//		if (log_error) {
//			//CMeBoardxj::board_logger->error(
//			//	"CMeBoardxj with id {} and port provided config is not created", key.first);
//		}
//		return BOARD_NOT_CREATED_ERROR;
//	}
//	return STATUS_OK;
//}
//
//int string_to_brainflow_input_params( const char *json_brainflow_input_params, struct BrainFlowInputParams *params)
//{
//
//	// input string -> json -> struct BrainFlowInputParams
//	try {
//		std::string rawJson = json_brainflow_input_params;
//		const auto rawJsonLength = static_cast<int>(rawJson.length());
//
//		JSONCPP_STRING err;
//		Json::Value config;
//		Json::CharReaderBuilder builder;
//		const std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
//		if (!reader->parse(rawJson.c_str(), rawJson.c_str() + rawJsonLength, &config, &err)) {
//			TRACE("Error \n");
//			return false;
//		}
//
//		//json config = json::parse(std::string(json_brainflow_input_params));
//		params->serial_port = config["serial_port"].asString();
//		params->ip_protocol = config["ip_protocol"].asInt();
//		params->ip_port = config["ip_port"].asInt();
//		params->other_info = config["other_info"].asString();
//		params->mac_address = config["mac_address"].asString();
//		params->ip_address = config["ip_address"].asString();
//		params->timeout = config["timeout"].asInt();
//		params->serial_number = config["serial_number"].asString();
//		return (int)BrainFlowExitCodes::STATUS_OK;
//	} catch (CException &e){//json::exception &e) {
//		//Board::board_logger->error("invalid input json, {}", e.what());
//		return (int)BrainFlowExitCodes::GENERAL_ERROR;
//	}
//
//
//	//// input string -> json -> struct BrainFlowInputParams
//	//try {
//	//	//json config = json::parse(std::string(json_brainflow_input_params));
//	//	params->serial_port = "COM2";// config["serial_port"];
//	//	params->ip_protocol = 10996;// "TCP/IP"; // config["ip_protocol"];
//	//	params->ip_port = 10996;// config["ip_port"];
//	//	params->other_info = "127.0.0.1";// config["other_info"];
//	//	params->mac_address = "127.0.0.1";//config["mac_address"];
//	//	params->ip_address = "127.0.0.1";//config["ip_address"];
//	//	params->timeout = 10;// config["timeout"];
//	//	return STATUS_OK;
//	//} catch (...) {
//	//	//CMeBoardxj::board_logger->error("invalid input json, {}", e.what());
//	//	return GENERAL_ERROR;
//	//}
//
//	// input string -> json -> struct BrainFlowInputParams
//	//try {
//	//	json config = json::parse(std::string(json_brainflow_input_params));
//	//	params->serial_port = config["serial_port"];
//	//	params->ip_protocol = config["ip_protocol"];
//	//	params->ip_port = config["ip_port"];
//	//	params->other_info = config["other_info"];
//	//	params->mac_address = config["mac_address"];
//	//	params->ip_address = config["ip_address"];
//	//	params->timeout = config["timeout"];
//	//	return STATUS_OK;
//	//} catch (json::exception &e) {
//	//	CMeBoardxj::board_logger->error("invalid input json, {}", e.what());
//	//	return GENERAL_ERROR;
//	//}
//}
//

CBoardController::CBoardController()
{

}


CBoardController::~CBoardController()
{

}
