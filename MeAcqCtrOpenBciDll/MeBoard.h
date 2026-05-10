#pragma once
//#include <fstream>
//#include <sstream>
//#include <string.h>
//#include <string>
//#include <vector>

//#include <spdlog/spdlog.h>
#include "..\CommonHardwareMesDll\HardWareInfoxj.h"
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"

#include "AcqBoardConstant.h"
#include "BoardInfoGetter.h"
#include "MeTimeStamp.h"
#include "DataBuffer.h"
#include "MeMultiCastClient.h"
#include "Streamer.h"
#include "StreamerStub.h"
#include "StreamerFile.h"
#include "StreamerMultiCast.h"
//#include "DataPacketADS1299.h"
//#include "spdlog/spdlog.h"


inline int validate_config(char *config)
{
	if (!config) {
		//Board::board_logger->error("empty config message");
		TRACE("empty config message \n");
		return INVALID_ARGUMENTS_ERROR;
	}
	if ((config[0] == 'b') || (config[0] == 's')) {
		//Board::board_logger->error("Config message can not starts with 'b' or 's', to start and "
		//						   "stop streaming you need to use dedicated methods");
		TRACE("Config message can not starts with 'b' or 's', use dedicated methods to start and  stop streaming \n");
		return INVALID_ARGUMENTS_ERROR;
	}
	return STATUS_OK;
}

class  AFX_EXT_CLASS CMeBoard : public CHardWareInfoxj {
public:
	CMeBoard();
	CMeBoard(int board_id, struct BrainFlowInputParams params);
	~CMeBoard();
public:
	BrainFlowInputParams m_paramB;// params;
	std::string m_sName;
	int m_nBoardId;// board_id;
	CDataBuffer *m_pDataBuf;// m_pDataBuf;
	CStreamer *m_pStreamer;

   //jing for easy manager;
	double m_dSmpRate;// static int get_sampling_rate(int board_id);
	int m_nChnl;// total num_channels;

	int m_nNumRows;
	int m_nChnlNumPkg;// package_num_channel(int board_id);
	int m_nChnlNumTimeStamp;
	int m_nChnlNumBattery;

	int m_nChnlEeg;
	int m_nChnlEmg;// t *get_emg_channels(int board_id, int *len);
	int m_nChnlEcg;// static int *get_ecg_channels(int board_id, int *len);
	int m_nChnlEog;// get_eog_channels(int board_id, int *len);
	int m_nChnlPpg;// static int *get_ppg_channels(int board_id, int *len);
	int m_nChnlEda;// static int *get_eda_channels(int board_id, int *len);
	int m_nChnlAcc;// static int *get_accel_channels(int board_id, int *len);
	int m_nChnlAnlg;// static int *get_analog_channels(int board_id, int *len);
	int m_nChnlGyro;// static int *get_gyro_channels(int board_id, int *len);
	int m_nChnlTmprt; //	m_static int *get_temperature_channels(int board_id, int *len);
	int m_nChnlRsist;// static int *get_resistance_channels(int board_id, int *len);
	int m_nChnlOther; // static int *get_other_channels(int board_id, int *len);

	std::vector<std::string> m_vChnlName;

	std::vector<int> m_vChnlTimeStmp;  
	std::vector<int> m_vChnlBattery;  

	std::vector<int> m_vChnlEeg;
	std::vector<int> m_vChnlEmg;// t *get_emg_channels(int board_id, int *len);
	std::vector<int> m_vChnlEcg;// static int *get_ecg_channels(int board_id, int *len);
	std::vector<int> m_vChnlEog;// get_eog_channels(int board_id, int *len);
	std::vector<int> m_vChnlPpg;// static int *get_ppg_channels(int board_id, int *len);
	std::vector<int> m_vChnlEda;// static int *get_eda_channels(int board_id, int *len);
	std::vector<int> m_vChnlAcc;// static int *get_accel_channels(int board_id, int *len);
	std::vector<int> m_vChnlAnlg;// static int *get_analog_channels(int board_id, int *len);
	std::vector<int> m_vChnlGyro;// static int *get_gyro_channels(int board_id, int *len);
	std::vector<int> m_vChnlTmprt; //	m_static int *get_temperature_channels(int board_id, int *len);
	std::vector<int> m_vChnlRsist;// static int *get_resistance_channels(int board_id, int *len);
	std::vector<int> m_vChnlOther; // static int *get_other_channels(int board_id, int *len);


public:
	virtual int prepare_session() = 0;
	virtual int start_stream(int buffer_size, char *streamer_params) = 0;
	virtual int stop_stream() = 0;
	virtual int release_session() = 0;
	virtual int config_board(char *config) = 0;

public:
	int get_current_board_data(int num_samples, double *data_buf, int *returned_samples);
	int get_board_data_count(int *result);
	int get_board_data(int data_count, double *data_buf);
	int prepare_streamer(char *streamer_params);
 
	void reshape_data(int data_count, const double *buf, const double *ts_buf, double *output_buf);

	int resetChnl();
	int getRows2AllChnl();
};




//struct spdlogLogger {
//
//};
////static std::shared_ptr<int> board_logger;	//static std::shared_ptr<spdlog::logger> board_logger;
//static int set_log_level(int log_level);
//static int set_log_file(char *log_file);
//bool skip_logs;
//
//int CMeBoard::set_log_level(int level)
//{
//	int log_level = level;
//	if (level > 6) {
//		log_level = 6;
//	}
//	if (level < 0) {
//		log_level = 0;
//	}
//	//CMeBoard::board_logger->set_level(spdlog::level::level_enum(log_level));
//	//CMeBoard::board_logger->flush_on(spdlog::level::level_enum(log_level));
//	return STATUS_OK;
//}
//
//int CMeBoard::set_log_file(char *log_file)
//{
//	//spdlog::level::level_enum level = CMeBoard::board_logger->level();
//	//CMeBoard::board_logger = spdlog::create<spdlog::sinks::null_sink_st>(
//	//	"null_logger"); // to dont set logger to nullptr and avoid raice condition
//	//spdlog::drop(LOGGER_NAME);
//	//CMeBoard::board_logger = spdlog::basic_logger_mt(LOGGER_NAME, log_file);
//	//CMeBoard::board_logger->set_level(level);
//	//CMeBoard::board_logger->flush_on(level);
//	//spdlog::drop("null_logger");
//	return STATUS_OK;
//}



//// Board::board_logger should not be called from destructors, to ensure that there are safe log
//// methods Board::board_logger still available but should be used only outside destructors
//template <typename Arg1, typename... Args>
//void safe_logger(spdlog::level::level_enum log_level, const char *fmt, const Arg1 &arg1,
//				 const Args &... args)
//{
//	if (!skip_logs) {
//		Board::board_logger->log(log_level, fmt, arg1, args...);
//	}
//}
//
//template <typename T> void safe_logger(spdlog::level::level_enum log_level, const T &msg)
//{
//	if (!skip_logs) {
//		Board::board_logger->log(log_level, msg);
//	}
//}