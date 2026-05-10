#include "stdafx.h"
#include "MeBoardxjWifiOBxjGanglion.h"
#include "MeCustomCast.h"

#include "http\http.h" //http.h"
//
//#define START_BYTE 0xA0
//#define END_BYTE_STANDARD 0xC0
//#define END_BYTE_ANALOG 0xC1
//#define END_BYTE_MAX 0xC6

CMeBoardxjWifiOBxjGanglion::CMeBoardxjWifiOBxjGanglion()
{
	initDefault();
}

CMeBoardxjWifiOBxjGanglion::CMeBoardxjWifiOBxjGanglion(BrainFlowInputParams params)
	: CMeBoardxjWifiOBxj(23, params, HDWR_WIFI_OPENBCI_GANGLION) //(int)BoardIds::GANGLION_WIFI_BOARD) //18, params, (int)GANGLION_WIFI_BOARD)
{
	m_bCheckingImpedance = false;
	initDefault();

}

CMeBoardxjWifiOBxjGanglion::~CMeBoardxjWifiOBxjGanglion()
{
}

void CMeBoardxjWifiOBxjGanglion::read_threadOld()
{
	/*  
	Only for Ganglion + WIFI shield, 
	plain Ganglion has another format

	Byte 1: 0xA0
	Byte 2: Sample Number
	Bytes 3-5: Data value for EEG channel 1
	Bytes 6-8: Data value for EEG channel 2
	Bytes 9-11: Data value for EEG channel 3
	Bytes 12-14: Data value for EEG channel 4
	Bytes 15-26: zeroes
	Aux Data Bytes 27-32: 6 bytes of data
	Byte 33: 0xCX where X is 0-F in hex

	*/
	int res;
	unsigned char b[TRANSACTION_SIZE]; //transaction_size
	while (m_bKeepAlive) {
		// check start byte
		res = m_pSocketServerTcp2Wifi->recv4AcceptCliient(b, TRANSACTION_SIZE);//OpenBCIWifiShieldBoard::transaction_size
		if (res != TRANSACTION_SIZE){// OpenBCIWifiShieldBoard::transaction_size) {
			continue;
		}
		for (int cur_package = 0;
			 cur_package < nOpenBciPkg6Transact; cur_package++) {
			int offset = cur_package *  nOpenBciPkgSz33;
			if (b[0 + offset] != OBPKG_START_BYTE) {
				continue;
			}
			if ((b[32 + offset] < OBPKG_END_BYTE_STANDARD) || (b[32 + offset] > OBPKG_END_BYTE_MAX)) {
				//safe_logger(spdlog::level::warn, "Wrong end byte, found {}", b[32 + offset]);
				continue;
			}

			double package[18] = { 0. };
			// package num
			package[0] = (double)b[1 + offset];
			// eeg
			for (int i = 0; i < 4; i++) {
				package[i + 1] = eeg_scale * BrainFlow_Cast24To32bits(b + 2 + 3 * i + offset);
			}
			// end byte
			package[8] = (double)b[32 + offset];
			// place raw bytes to other_channels with end byte
			package[9] = (double)b[26 + offset];
			package[10] = (double)b[27 + offset];
			package[11] = (double)b[28 + offset];
			package[12] = (double)b[29 + offset];
			package[13] = (double)b[30 + offset];
			package[14] = (double)b[31 + offset];
			// place accel data
			if (b[32 + offset] == OBPKG_END_BYTE_STANDARD) {
				// accel
				package[5] = accel_scale * BrainFlow_Cast16To32bits(b + 26 + offset);
				package[6] = accel_scale * BrainFlow_Cast16To32bits(b + 28 + offset);
				package[7] = accel_scale * BrainFlow_Cast16To32bits(b + 30 + offset);
			}
			// place analog data
			if (b[32 + offset] == OBPKG_END_BYTE_ANALOG) {
				// analog
				package[15] = BrainFlow_Cast16To32bits(b + 26 + offset);
				package[16] = BrainFlow_Cast16To32bits(b + 28 + offset);
				package[17] = BrainFlow_Cast16To32bits(b + 30 + offset);
			}

			double timestamp = get_timestamp();
			m_pDataBuf->add_data(timestamp, package);
			m_pStreamer->stream_data(package, 18, timestamp);
		}
	}
}

void CMeBoardxjWifiOBxjGanglion::read_thread()
{
	int res;
	unsigned char b[CYTON_DATAPKG_SIZE];// OpenBCIWifiShieldBoard::nOpenBciPkgSz33];
	double *package = new double[m_nChnl];	//m_nChnl = 23;
	for (int i = 0; i < m_nChnl; i++) {
		package[i] = 0.0;
	}
	while (m_bKeepAlive) {
		// check start byte
		res = m_pSocketServerTcp2Wifi->recv4AcceptCliient(b, CYTON_DATAPKG_SIZE);// OpenBCIWifiShieldBoard::nOpenBciPkgSz33);
		if (res != CYTON_DATAPKG_SIZE){//OpenBCIWifiShieldBoard::nOpenBciPkgSz33) {
			if (res < 0) {
				//safe_logger(spdlog::level::warn, "WSAGetLastError is {}", WSAGetLastError());
			}
 			continue;
		}

		if (b[0] != OBPKG_START_BYTE) {
			continue;
		}
		if ((b[32] < OBPKG_END_BYTE_STANDARD) || (b[32] > OBPKG_END_BYTE_MAX)) {
			//safe_logger(spdlog::level::warn, "Wrong end byte, found {}", b[32]);
			continue;
		}

		// package num
		package[0] = (double)b[1];
		// eeg
		for (int i = 0; i < 4; i++) {
			package[i + 1] = eeg_scale * BrainFlow_Cast24To32bits(b + 2 + 3 * i);
		}
		// end byte
		package[8] = (double)b[32];
		// place raw bytes to other_channels with end byte
		package[9] = (double)b[26];
		package[10] = (double)b[27];
		package[11] = (double)b[28];
		package[12] = (double)b[29];
		package[13] = (double)b[30];
		package[14] = (double)b[31];
		// place accel data
		if (b[32] == OBPKG_END_BYTE_STANDARD) {
			// accel
			// mistake in firmware in axis
			package[5] = accel_scale * BrainFlow_Cast16To32bits(b + 28);
			package[6] = accel_scale * BrainFlow_Cast16To32bits(b + 26);
			package[7] = -accel_scale * BrainFlow_Cast16To32bits(b + 30);
		}
		// place analog data
		if (b[32] == OBPKG_END_BYTE_ANALOG) {
			// analog
			package[15] = BrainFlow_Cast16To32bits(b + 26);
			package[16] = BrainFlow_Cast16To32bits(b + 28);
			package[17] = BrainFlow_Cast16To32bits(b + 30);
		}

		double timestamp = get_timestamp();
		m_pDataBuf->add_data(timestamp, package);
		m_pStreamer->stream_data(package, m_nChnl, timestamp);
	}
	delete[] package;


	/*  Only for Ganglion + WIFI shield, plain Ganglion has another format
	Byte 1: 0xA0
	Byte 2: Sample Number
	Bytes 3-5: Data value for EEG channel 1
	Bytes 6-8: Data value for EEG channel 2
	Bytes 9-11: Data value for EEG channel 3
	Bytes 12-14: Data value for EEG channel 4
	Bytes 15-26: zeroes
	Aux Data Bytes 27-32: 6 bytes of data
	Byte 33: 0xCX where X is 0-F in hex
	*/
}

void CMeBoardxjWifiOBxjGanglion::read_thread_impedance()
{
	int res;
	unsigned char b[CYTON_DATAPKG_SIZE];// OpenBCIWifiShieldBoard::nOpenBciPkgSz33];
	double *package = new double[m_nChnl];
	for (int i = 0; i < m_nChnl; i++) {
		package[i] = 0.0;
	}
	while (m_bKeepAlive) {
		// check start byte
		res = m_pSocketServerTcp2Wifi->recv4AcceptCliient(b, CYTON_DATAPKG_SIZE);// OpenBCIWifiShieldBoard::nOpenBciPkgSz33);
		if (res != CYTON_DATAPKG_SIZE){//OpenBCIWifiShieldBoard::nOpenBciPkgSz33) {
			//safe_logger(spdlog::level::warn, "recv result: {}", res);
			if (res == -1) {
				//safe_logger(spdlog::level::warn, "WSAGetLastError is {}", WSAGetLastError());
 			}
 			continue;
		}

		if (b[0] != OBPKG_START_BYTE) {
			continue;
		}
		int channel_num = (int)(b[1]);
		// parsing resistance value for channel as asci string
		int val = 0;
		int i = 0;
		// find first non zero byte
		for (i = 20; i > 2; i--) {
			if (b[i] != 0) {
				break;
			}
		}
		std::string asci_value((const char *)(b + 2), i - 1);
		try {
			val = std::stoi(asci_value);
		} catch (...) {
			//safe_logger( spdlog::level::err, "failed to parse impedance data: {}", asci_value.c_str());
			continue;
		}

		// channel_num starts from 1, first resistance channel is 18
		//safe_logger( spdlog::level::trace, "resistance value is {}, channel number is {}", val, channel_num);
		if (!((channel_num > 0) && (channel_num < 6))) {
			//safe_logger(spdlog::level::warn, "channel number is {}", channel_num);
			continue;
		}
		package[18 + channel_num - 1] = val;

		double timestamp = get_timestamp();
		m_pDataBuf->add_data(timestamp, package);
		m_pStreamer->stream_data(package, m_nChnl, timestamp);
	}
	delete[] package;
}

int CMeBoardxjWifiOBxjGanglion::config_board(char *config)
{
	if ((config == NULL) || (strlen(config) == 0)) {
		return (int)BrainFlowExitCodes::INVALID_ARGUMENTS_ERROR;
	}
	if ((m_bKeepAlive) && ((config[0] == 'z') || (config[0] == 'Z'))) {
		//safe_logger(  spdlog::level::err, "For Ganglion WIFI impedance works only if streaming is stopped");
		return (int)BrainFlowExitCodes::INVALID_ARGUMENTS_ERROR;
	}
	if (config[0] == 'z') {
		m_bCheckingImpedance = true;
		return (int)BrainFlowExitCodes::STATUS_OK;
	}
	if (config[0] == 'Z') {
		m_bCheckingImpedance = false;
		return (int)BrainFlowExitCodes::STATUS_OK;
	}
	return send_config(config);
}

int CMeBoardxjWifiOBxjGanglion::start_stream(int buffer_size, char *streamer_params)
{
	if (m_bKeepAlive) {
		//safe_logger(spdlog::level::err, "Streaming thread already running");
		return (int)BrainFlowExitCodes::STREAM_ALREADY_RUN_ERROR;
	}
	if (buffer_size <= 0 || buffer_size > MAX_CAPTURE_SAMPLES) {
		//safe_logger(spdlog::level::err, "invalid array size");
		return (int)BrainFlowExitCodes::INVALID_BUFFER_SIZE_ERROR;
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
	if (res != (int)BrainFlowExitCodes::STATUS_OK) {
		return res;
	}
	m_pDataBuf = new CDataBuffer(m_nChnl, buffer_size);
	if (!m_pDataBuf->is_ready()) {
		//safe_logger(spdlog::level::err, "unable to prepare buffer");
		delete m_pDataBuf;
		m_pDataBuf = NULL;
		return (int)BrainFlowExitCodes::INVALID_BUFFER_SIZE_ERROR;
	}

	// need to start impedance streaming
	if (m_bCheckingImpedance) {
		res = send_config("z");
		if (res == (int)BrainFlowExitCodes::STATUS_OK) {
			m_bKeepAlive = true;
			m_threadStreaming = std::thread([this] { this->read_thread_impedance(); });
			return (int)BrainFlowExitCodes::STATUS_OK;
		} else {
			return res;
		}
	} else { // start plain streaming
		std::string url = "http://" + m_paramB.ip_address + "/stream/start";
		http_t *request = http_get(url.c_str(), NULL);
		if (!request) {
			//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
			return (int)BrainFlowExitCodes::GENERAL_ERROR;
		}
		int send_res = wait_for_http_resp(request);
		if (send_res != (int)BrainFlowExitCodes::STATUS_OK) {
			http_release(request);
			return send_res;
		}
		http_release(request);

		m_bKeepAlive = true;
		m_threadStreaming = std::thread([this] { this->read_thread(); });
		return (int)BrainFlowExitCodes::STATUS_OK;
	}
	return (int)BrainFlowExitCodes::STATUS_OK;
}

int CMeBoardxjWifiOBxjGanglion::stop_stream()
{
	if (m_bKeepAlive) {
		m_bKeepAlive = false;
		m_threadStreaming.join();
		if (m_pStreamer) {
			delete m_pStreamer;
			m_pStreamer = NULL;
		}
		// Board fails to receive/handle "Z" almost all the time
		// workaround - still send 'Z' and send /stream/stop after that, maybe it will work
		if (m_bCheckingImpedance) {
			send_config("Z");
		}
		std::string url = "http://" + m_paramB.ip_address + "/stream/stop";
		http_t *request = http_get(url.c_str(), NULL);
		if (!request) {
			//safe_logger(spdlog::level::err, "error during request creation, to {}", url.c_str());
			return (int)BrainFlowExitCodes::GENERAL_ERROR;
		}
		int send_res = wait_for_http_resp(request);
		if (send_res != (int)BrainFlowExitCodes::STATUS_OK) {
			http_release(request);
			return send_res;
		}
		http_release(request);

		return (int)BrainFlowExitCodes::STATUS_OK;
	} else {
		return (int)BrainFlowExitCodes::STREAM_THREAD_IS_NOT_RUNNING;
	}
}

int CMeBoardxjWifiOBxjGanglion::initDefault()
{
	m_sName = "GanglionWifi";
	m_dSmpRate = 1600; //256?
	m_nChnlNumPkg = 0;

	m_nNumRows = 24;
	//m_vChnlName.assign({ "Fp1", "Fp2", "C3", "C4", "P7", "P8", "O1", "O2" });
	//m_vChnlBattery.push_back(29);
	m_vChnlTimeStmp.assign({ 23 });
	for (int c = 0; c < 4; c++) {
		m_vChnlEeg.push_back(1 + c);
		m_vChnlEmg.push_back(1 + c);
		m_vChnlEcg.push_back(1 + c);
		m_vChnlEog.push_back(1 + c);

	}
	m_vChnlAcc.assign({ 5, 6, 7 });
	m_vChnlRsist.assign({ 18, 19, 20, 21, 22 });
	//m_vChnlAnlg.assign({ 19, 20, 21 });
	m_vChnlOther.assign({ 8, 9, 10, 11, 12, 13, 14 });

	return true;
}
