#include "stdafx.h"
#include "MeBoard.h"
#include "json\jsonCpp\json.h"
//

CMeBoard::CMeBoard()
{
 	m_pDataBuf = NULL;   // should be m_bInitialized in start_stream
	m_pStreamer = NULL; // should be m_bInitialized in start_stream
	this->m_nBoardId = HDWR_VIRT_EEG19C2R;
	
	m_dSmpRate = 1.0;	 //by default,

	resetChnl();

}

CMeBoard::CMeBoard(int board_id, struct BrainFlowInputParams params)
{
//	skip_logs = false;
	m_pDataBuf = NULL;       // should be m_bInitialized in start_stream
	m_pStreamer = NULL; // should be m_bInitialized in start_stream
	this->m_nBoardId = board_id;
	this->m_paramB = params;

	resetChnl();
}

CMeBoard::~CMeBoard()
{
//	skip_logs = true; // also should be set in inherited class destructor because it will be
	// called before
	if (m_pDataBuf != NULL) {
		delete m_pDataBuf;
		m_pDataBuf = NULL;
	}

	if (m_pStreamer != NULL) {
		delete m_pStreamer;
		m_pStreamer = NULL;
	}
}

int CMeBoard::prepare_streamer(char *streamer_params)
{
	//clean old;
	if (m_pStreamer) {
		delete m_pStreamer;
		m_pStreamer = NULL;
	}

	// to dont write smth like if (m_pStreamer) every time for all boards create dummy m_pStreamer which
	// does nothing and return an instance of this m_pStreamer if user dont specify streamer_params
	if (streamer_params == NULL) {
		//safe_logger(spdlog::level::debug, "use stub m_pStreamer");
		m_pStreamer = new CStreamerStub();
	} else if (streamer_params[0] == '\0') {
		//safe_logger(spdlog::level::debug, "use stub m_pStreamer");
		m_pStreamer = new CStreamerStub();
	} else {
		// parse string, sscanf doesnt work
		std::string streamer_params_str(streamer_params);
		size_t idx1 = streamer_params_str.find("://");
		if (idx1 == std::string::npos) {
			//safe_logger( spdlog::level::err, "format is streamer_type://streamer_dest:streamer_args");
			return INVALID_ARGUMENTS_ERROR;
		}
		std::string streamer_type = streamer_params_str.substr(0, idx1);
		size_t idx2 = streamer_params_str.find(":", idx1 + 3);
		if (idx2 == std::string::npos) {
			//safe_logger( spdlog::level::err, "format is streamer_type://streamer_dest:streamer_args");
			return INVALID_ARGUMENTS_ERROR;
		}
		std::string streamer_dest = streamer_params_str.substr(idx1 + 3, idx2 - idx1 - 3);
		std::string streamer_mods = streamer_params_str.substr(idx2 + 1);

		if (streamer_type == "file") {
			m_pStreamer = new CStreamerFile(streamer_dest.c_str(), streamer_mods.c_str());
		}
		if (streamer_type == "streaming_board") {
			int port = 0;
			try {
				port = std::stoi(streamer_mods);
			} catch (const std::exception &e) {
				//safe_logger(spdlog::level::err, e.what());
				return INVALID_ARGUMENTS_ERROR;
			}
			m_pStreamer = new CStreamerMultiCast(streamer_dest.c_str(), port);
		}

		if (m_pStreamer == NULL) {
			//safe_logger(  spdlog::level::err, "unsupported m_pStreamer type {}", streamer_type.c_str());
			return INVALID_ARGUMENTS_ERROR;
		}
	}

	int res = m_pStreamer->init_streamer();
	if (res != STATUS_OK) {
		//safe_logger(spdlog::level::err, "failed to init m_pStreamer");
		delete m_pStreamer;
		m_pStreamer = NULL;
	}

	return res;
}

int CMeBoard::get_current_board_data(int num_samples, double *data_buf, int *returned_samples)
{
	if (m_pDataBuf && data_buf && returned_samples) {
		int num_data_channels = getRows2AllChnl();// -1;
		//int res = get_num_rows(board_id, &num_data_channels);
		//if (res != STATUS_OK) {
		//	return res;
		//}
		num_data_channels--; // columns_size includes timestamp channel, which is a separated field
		// in DataBuffer class

		double *buf = new double[num_samples * num_data_channels];
		double *ts_buf = new double[num_samples];
		int num_data_points = (int)m_pDataBuf->get_current_data(num_samples, ts_buf, buf);
		reshape_data(num_data_points, buf, ts_buf, data_buf);
		delete[] buf;
		delete[] ts_buf;
		*returned_samples = num_data_points;
		return STATUS_OK;
	} else {
		return INVALID_ARGUMENTS_ERROR;
	}
}

int CMeBoard::get_board_data_count(int *result)
{
	if (!m_pDataBuf) {
		return EMPTY_BUFFER_ERROR;
	}
	if (!result) {
		return INVALID_ARGUMENTS_ERROR;
	}

	*result = (int)m_pDataBuf->get_data_count();
	return STATUS_OK;
}

int CMeBoard::get_board_data(int data_count, double *data_buf)
{
	if (!m_pDataBuf) {
		return EMPTY_BUFFER_ERROR;
	}
	if (!data_buf) {
		return INVALID_ARGUMENTS_ERROR;
	}
	int num_data_channels = getRows2AllChnl();// 0;
	//int res = get_num_rows(board_id, &num_data_channels);
	//if (res != STATUS_OK) {
	//	return res;
	//}
	num_data_channels--; // columns_size includes timestamp channel, which is a separated field
	// in DataBuffer class

	double *buf = new double[data_count * num_data_channels];
	double *ts_buf = new double[data_count];
	int num_data_points = (int)m_pDataBuf->get_data(data_count, ts_buf, buf);
	reshape_data(num_data_points, buf, ts_buf, data_buf);
	delete[] buf;
	delete[] ts_buf;
	return STATUS_OK;
}

void CMeBoard::reshape_data( int data_count, const double *buf, const double *ts_buf, double *output_buf)
{
	int num_data_channels = getRows2AllChnl();// 0;
	//get_num_rows(board_id, &num_data_channels); // here we know that board id is valid
	num_data_channels--;                         // -1 because of timestamp

	for (int i = 0; i < data_count; i++) {
		for (int j = 0; j < num_data_channels; j++) {
			output_buf[j * data_count + i] = buf[i * num_data_channels + j];
		}
	}

	// add timestamp to resulting data table
	for (int i = 0; i < data_count; i++) {
		output_buf[num_data_channels * data_count + i] = ts_buf[i];
	}

	// reshapes data from DataBuffer format where all channels are mixed to linear buffer with sorted data

}


int CMeBoard::resetChnl()
{
	m_nNumRows = 0;
	m_nChnlNumPkg = 0;// package_num_channel(board_id);
	m_nChnlNumTimeStamp = 0;
	m_nChnlNumBattery = 0;

	m_nChnlEeg = 0;
	m_nChnlEmg = 0;
	m_nChnlEcg = 0;
	m_nChnlEog = 0;
	m_nChnlPpg = 0;
	m_nChnlEda = 0;
	m_nChnlAcc = 0;
	m_nChnlAnlg = 0;
	m_nChnlGyro = 0;
	m_nChnlTmprt = 0;
	m_nChnlRsist = 0;
	m_nChnlOther = 0;

	m_vChnlEeg.clear();
	m_vChnlEmg.clear();
	m_vChnlEcg.clear();
	m_vChnlEog.clear();
	m_vChnlPpg.clear();
	m_vChnlEda.clear();
	m_vChnlAcc.clear();
	m_vChnlAnlg.clear();
	m_vChnlGyro.clear();
	m_vChnlTmprt.clear();
	m_vChnlRsist.clear();
	m_vChnlOther.clear();

	return true;
}


int CMeBoard::getRows2AllChnl()
{
	int nChnls = m_nChnlEeg = m_nChnlEmg + m_nChnlEcg + m_nChnlEog + m_nChnlPpg;
	nChnls += m_nChnlEda;
	nChnls += m_nChnlAcc;
	nChnls += m_nChnlAnlg;
	nChnls += m_nChnlGyro;
	nChnls += m_nChnlTmprt;
	nChnls += m_nChnlRsist;
	nChnls += m_nChnlOther;

	return nChnls;
}
