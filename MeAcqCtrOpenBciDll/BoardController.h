#pragma once
#include "BoardInfoGetter.h"
//
//#ifdef __cplusplus
//extern "C"
//{
//#endif
//	// I dont use const char * because I am not sure that all
//	// languages support passing const char * instead char *
//
//	// data acquisition methods
//	SHARED_EXPORT int CALLING_CONVENTION prepare_session( int board_id, char *json_brainflow_input_params);
//	SHARED_EXPORT int CALLING_CONVENTION start_stream( int buffer_size, char *streamer_params, int board_id, char *json_brainflow_input_params);
//	SHARED_EXPORT int CALLING_CONVENTION stop_stream( int board_id, char *json_brainflow_input_params);
//	SHARED_EXPORT int CALLING_CONVENTION release_session( int board_id, char *json_brainflow_input_params);
//	SHARED_EXPORT int get_current_board_data(int num_samples, double *data_buf, int *returned_samples, int board_id, char *json_brainflow_input_params);
//	SHARED_EXPORT int CALLING_CONVENTION get_board_data_count( int *result, int board_id, char *json_brainflow_input_params);
//	SHARED_EXPORT int CALLING_CONVENTION get_board_data( int data_count, double *data_buf, int board_id, char *json_brainflow_input_params);
//	SHARED_EXPORT int CALLING_CONVENTION config_board( char *config, int board_id, char *json_brainflow_input_params);
//	SHARED_EXPORT int CALLING_CONVENTION is_prepared( int *prepared, int board_id, char *json_brainflow_input_params);
//
//#ifdef __cplusplus
//}
//#endif


class  AFX_EXT_CLASS  CBoardController
{
public:
	CBoardController();
	~CBoardController();
};

/*
 1. we direct all the Device-board, by pass( remove) all the shared export functional
*/


//// logging methods
//SHARED_EXPORT int CALLING_CONVENTION set_log_level(int log_level);
//SHARED_EXPORT int CALLING_CONVENTION set_log_file(char *log_file);
//SHARED_EXPORT int CALLING_CONVENTION log_message(int log_level, char *message);
//
//int set_log_level(int log_level)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//	return CMeBoardxj::set_log_level(log_level);
//}
//
//int log_message(int log_level, char *log_message)
//{
//	// its a method for loggging from high level api dont add it to CMeBoardxj class since it should not
//	// be used internally
//	std::lock_guard<std::mutex> lock(mutex);
//	int level;
//	if (log_level < 0) {
//		//CMeBoardxj::board_logger->warn("log level should be >= 0");
//		level = 0;
//	} else if (log_level > 6) {
//		//CMeBoardxj::board_logger->warn("log level should be <= 6");
//		level = 6;
//	} else {
//		level = log_level;
//	}
//
//	//CMeBoardxj::board_logger->log(spdlog::level::level_enum(log_level), "{}", log_message);
//
//	return STATUS_OK;
//}
//
//int set_log_file(char *log_file)
//{
//	std::lock_guard<std::mutex> lock(mutex);
//	return CMeBoardxj::set_log_file(log_file);
//}
