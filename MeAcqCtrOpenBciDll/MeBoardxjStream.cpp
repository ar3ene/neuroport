#include "stdafx.h"
#include "MeBoardxjStream.h"
#include "BoardInfoGetter.h"

CMeBoardxjStream::CMeBoardxjStream()
{
}
CMeBoardxjStream::CMeBoardxjStream(struct BrainFlowInputParams params)
	: CMeBoardxj((int)HDWR_WIFI_NET_STREAMER,//	BoardIds::
	params) // its a hack - set board_id for streaming board here temporary and override it
	// with master board id in prepare_session, board_id is protected and there is no
	// api to get it so its ok
{
	client = NULL;
	is_streaming = false;
	keep_alive = false;
	m_bInitialized = false;
}

CMeBoardxjStream::~CMeBoardxjStream()
{
	//skip_logs = true;
	release_session();
}

int CMeBoardxjStream::prepare_session()
{
	if (m_bInitialized) {
		//safe_logger(spdlog::level::info, "Session is already prepared");
		return STATUS_OK;
	}
	if ((m_paramB.ip_address.empty()) || (m_paramB.other_info.empty()) || (m_paramB.ip_port == 0)) {
		//safe_logger(spdlog::level::err,
					//"write multicast group ip to ip_address field, ip port to ip_port field and original "
					//"board id to other info");
		return INVALID_ARGUMENTS_ERROR;
	}
	try {
		m_nBoardId = std::stoi(m_paramB.other_info);
	} catch (const std::exception &e) {
		//safe_logger(spdlog::level::err,
					//"Write board id for the board which streams data to other_info field");
		//safe_logger(spdlog::level::err, e.what());
		return INVALID_ARGUMENTS_ERROR;
	}

	client = new CMeMultiCastClient(m_paramB.ip_address.c_str(), m_paramB.ip_port);
	int res = client->init();
	if (res != (int)MultiCastReturnCodes::STATUS_OK) {
#ifdef _WIN32
		//safe_logger(spdlog::level::err, "WSAGetLastError is {}", WSAGetLastError());
#else
		//safe_logger(spdlog::level::err, "errno {} message {}", errno, strerror(errno));
#endif
		//safe_logger(spdlog::level::err, "failed to init socket: {}", res);
		return GENERAL_ERROR;
	}
	m_bInitialized = true;
	return STATUS_OK;
}

int CMeBoardxjStream::config_board(char *config)
{
	// dont allow streaming boards to change config for master board
	return  UNSUPPORTED_BOARD_ERROR;
}

int CMeBoardxjStream::start_stream(int buffer_size, char *streamer_params)
{
	if (is_streaming) {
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
	if (m_pStreamer) {
		delete m_pStreamer;
		m_pStreamer = NULL;
	}

	int res = prepare_streamer(streamer_params);
	if (res != STATUS_OK) {
		return res;
	}
	int num_channels = getRows2AllChnl();// (board_id, &num_channels);
	//if (res != STATUS_OK) {
	//	//safe_logger(spdlog::level::err, "failed to get num rows for {}", board_id);
	//	return res;
	//}
	m_pDataBuf = new CDataBuffer(num_channels - 1, buffer_size); // -1 due to timestamps
	if (!m_pDataBuf->is_ready()) {
		//safe_logger(spdlog::level::err, "unable to prepare buffer");
		return INVALID_BUFFER_SIZE_ERROR;
	}

	keep_alive = true;
	m_threadStreaming = std::thread([this] { this->read_thread(); });
	is_streaming = true;
	return STATUS_OK;
}

int CMeBoardxjStream::stop_stream()
{
	if (is_streaming) {
		keep_alive = false;
		is_streaming = false;
		m_threadStreaming.join();
		if (m_pStreamer) {
			delete m_pStreamer;
			m_pStreamer = NULL;
		}
		return STATUS_OK;
	} else {
		return STREAM_THREAD_IS_NOT_RUNNING;
	}
}

int CMeBoardxjStream::release_session()
{
	if (m_bInitialized) {
		if (is_streaming) {
			stop_stream();
		}
		m_bInitialized = false;
		if (client) {
			delete client;
			client = NULL;
		}
	}
	return STATUS_OK;
}

void CMeBoardxjStream::read_thread()
{
	// format for incomming package is determined by original board
	int num_channels = getRows2AllChnl();// get_num_rows(board_id);// , &num_channels);
	int bytes_per_recv = sizeof(double) * num_channels;
	double *package = new double[num_channels];
	num_channels--;
	int timestamp_channel = m_nChnlNumTimeStamp;
	//get_timestamp_channel(board_id, &timestamp_channel);
	int res = 0;

	while (keep_alive) {
		res = client->recv(package, bytes_per_recv);
		if (res != bytes_per_recv) {
			//safe_logger(
				//spdlog::level::trace, "unable to read {} bytes, read {}", bytes_per_recv, res);
			continue;
		}

		double timestamp = package[timestamp_channel];
		m_pStreamer->stream_data(package, num_channels, timestamp);
		m_pDataBuf->add_data(timestamp, package); // here package is bigger but add_data will not copy bytes for timestamp
	}
	delete[] package;
}
