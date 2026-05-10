#include "stdafx.h"


#include "MeBoard06SerialCytonDaisy.h"
#include "BoardController.h"
 #include "FaceBoardShim.h"
#include "json\jsonCpp\json.h"

//std::string params_to_string(struct BrainFlowInputParams params)
//{
//	//json j;
//	std::string post_str =
//		"serial_port" + params.serial_port;
//	/*
//	+ "ip_protocol:" + std::inparams.ip_protocol;
//	j["ip_port"] = params.ip_port;
//	j["ip_address"] = params.ip_address;
//	j["mac_address"] = params.mac_address;
//	j["other_info"] = params.other_info;
//	j["timeout"] = params.timeout;
//	*/
//	return post_str;
//
//	//json j;
//	//j["serial_port"] = params.serial_port;
//	//j["ip_protocol"] = params.ip_protocol;
//	//j["ip_port"] = params.ip_port;
//	//j["ip_address"] = params.ip_address;
//	//j["mac_address"] = params.mac_address;
//	//j["other_info"] = params.other_info;
//	//j["timeout"] = params.timeout;
//	//std::string post_str = j.dump();
//	//return post_str;
//}


CFaceBoardShim::CFaceBoardShim()
	:  m_pWifiUtility(NULL)
	//,m_pExgDriver(NULL)
{
	m_nBoardID = HDWR_WIFI_OPENBCI_CYTON;// CYTON_DAISY_BOARD;
	m_pHdwrCnfg = NULL;
 
	m_pWifiCyton = NULL;
	m_pWifiCytonDaisy = NULL;

	m_nTotalChnl = 0;
	m_dSampleRate = 1000;

	this->m_pMegData = NULL;
	this->m_pMDTrial = NULL;
	m_pStimTrigxj = NULL;
	m_pDlgParent = NULL;

	m_nWorkMode = OPENBCI_DRVWORK_UNKNOWN;
	m_nAcqStage = OPENBCI_ACQ_STAGE_NOTBGN;

	m_nPauseReading = false;
	m_bStopReadStatus = false;
	m_bStopReadData = false;

	m_pWiThreadReadSnsStat = NULL;
	m_pWnThOpenBciMonit = NULL;
	m_pWnThOpenBciRecord = NULL;

	m_nReadStreamMode = READSTREAM0FAST;
 
}


CFaceBoardShim::~CFaceBoardShim()
{
	clean();
}

//////////////////////////////////////////
/////// data acquisition methods /////////
//////////////////////////////////////////

CFaceBoardShim::CFaceBoardShim(int board_id,  BrainFlowInputParams params)
{
	//serialized_params = params_to_string(params);
	this->m_BfParams = params;
	this->m_nBoardID = board_id;
}

int CFaceBoardShim::get_board_data_count()
{
	int data_count = 0;
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				m_pWifiCytonDaisy->get_board_data_count(&data_count);
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				return m_pWifiCyton->get_board_data_count(&data_count);
			}
			break;
		default:
			break;
	}
	return data_count;
	//int res = ::get_board_data_count(
	//	&data_count, m_nBoardID, const_cast<char *> (serialized_params.c_str()));
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed to get board data count", res);
	//}
}

double **CFaceBoardShim::get_board_data(int *num_data_points)
{
	int num_samples = get_board_data_count();
	int num_data_channels = get_num_rows(get_master_board_id());
	double *buf = new double[num_samples * num_data_channels];
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				m_pWifiCytonDaisy->get_board_data(num_samples, buf);
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				m_pWifiCyton->get_board_data(num_samples, buf);
			}
			break;
		default:
			break;
	}
	double **output_buf = new double *[num_data_channels];
	for (int i = 0; i < num_data_channels; i++) {
		output_buf[i] = new double[num_samples];
	}
	reshape_data(num_samples, buf, output_buf);
	delete[] buf;
	*num_data_points = num_samples;

	return output_buf;

	//int res = ::get_board_data(num_samples, buf, m_nBoardID, const_cast<char *> (serialized_params.c_str()));
	//if (res != STATUS_OK) {
	//	delete[] buf;
	//	//throw BrainFlowException("failed to get board data", res);
	//}



}

double **CFaceBoardShim::get_current_board_data(int num_samples, int *num_data_points)
{
	int num_data_channels = CFaceBoardShim::get_num_rows(get_master_board_id());
	double *buf = new double[num_samples * num_data_channels];

	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				m_pWifiCytonDaisy->get_current_board_data(num_samples, buf, num_data_points);
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				m_pWifiCyton->get_current_board_data(num_samples, buf, num_data_points);
			}
			break;
		default:
			break;
	}

	double **output_buf = new double *[num_data_channels];
	for (int i = 0; i < num_data_channels; i++) {
		output_buf[i] = new double[*num_data_points];
	}
	reshape_data(*num_data_points, buf, output_buf);
	delete[] buf;

	return output_buf;

	//int res = ::get_current_board_data(num_samples, buf, num_data_points, m_nBoardID, const_cast<char *> (serialized_params.c_str()));
	//if (res != STATUS_OK) {
	//	delete[] buf;
	//	//throw BrainFlowException("failed to get board data", res);
	//}

}

int CFaceBoardShim::config_board(char *config)
{
	//if (NULL == config) {
	//	m_p
	//}
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				 return m_pWifiCytonDaisy->config_board(config);
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				return m_pWifiCyton->config_board(config);
			}
			break;
		default:
			break;
	}

	return false;
	//int res = ::config_board(config, m_nBoardID, const_cast<char *> (serialized_params.c_str()));
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed to config board", res);
	//}
}


void CFaceBoardShim::reshape_data(int num_data_points, double *linear_buffer, double **output_buf)
{
	int num_data_channels =  get_num_rows(get_master_board_id());
	for (int i = 0; i < num_data_channels; i++) {
		memcpy( output_buf[i], linear_buffer + i * num_data_points, sizeof(double) * num_data_points);
	}

// for better user experience and consistency accross bindings we return 2d array from user api, we
// can not do it directly in low level api because some languages can not pass multidim array to C++
}

int CFaceBoardShim::get_master_board_id()
{
	int master_board_id = m_nBoardID;
	if (m_nBoardID == HDWR_WIFI_NET_STREAMER) {
		try {
			master_board_id = std::stoi(m_BfParams.other_info);
		} catch (const std::exception &e) {
			TRACE("specify master board id for STREAMING_BOARD using params.other_info is invalide! \n");
			//throw BrainFlowException( "specify master board id for STREAMING_BOARD using params.other_info", INVALID_ARGUMENTS_ERROR);
		}
	}
	return master_board_id;
	// can not init master_board_id in constructor cause we can not raise an exception from
	// constructor, also can not do it only in prepare_session cause it might not be a first called
	// method.
}

//////////////////////////////////////////
///////////// data desc methods //////////
//////////////////////////////////////////

int CFaceBoardShim::get_sampling_rate(int board_id)
{
	//int sampling_rate = -1;
	switch (board_id) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				m_dSampleRate = m_pWifiCytonDaisy->m_dSmpRate;
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				m_dSampleRate = m_pWifiCyton->m_dSmpRate;
			}
			break;
		default:
			break;
	}
	return m_dSampleRate;
	//int res = ::get_sampling_rate(board_id, &sampling_rate);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	/**
	* get sampling rate for this board
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int CFaceBoardShim::get_package_num_channel(int board_id)
{
	int package_num_channel = -1;
	switch (board_id) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				package_num_channel = m_pWifiCytonDaisy->m_nChnlNumPkg;
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				package_num_channel = m_pWifiCyton->m_nChnlNumPkg;
			}
			break;
		default:
			break;
	}
	return package_num_channel;

	//int res = ::get_package_num_channel(board_id, &package_num_channel);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	/*
	xceptions
BrainFlowException: If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR

/**
* get row index which holds package nums
* @param board_id board if for your board
* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
*/

}

int CFaceBoardShim::get_timestamp_channel(int board_id)
{
	int timestamp_channel = 0;
	switch (board_id) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				timestamp_channel = m_pWifiCytonDaisy->m_nChnlNumTimeStamp;
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				timestamp_channel = m_pWifiCyton->m_nChnlNumTimeStamp;
			}
			break;
		default:
			break;
	}
	return timestamp_channel;
	//int res = ::get_timestamp_channel(board_id, &timestamp_channel);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	/**
	* get row index which holds timestamps
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int CFaceBoardShim::get_battery_channel(int board_id)
{
	int battery_channel = 0;
	switch (board_id) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				battery_channel = m_pWifiCytonDaisy->m_nChnlNumBattery;
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				battery_channel = m_pWifiCyton->m_nChnlNumBattery;
			}
			break;
		default:
			break;
	}
	return battery_channel;
	//int res = ::get_battery_channel(board_id, &battery_channel);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	/**
	* get row index which holds battery level info
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int CFaceBoardShim::get_num_rows(int board_id)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return -1;
	return pDvcBd->m_nNumRows;

	//int num_rows = 0;
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			num_rows = m_pWifiCytonDaisy->m_nNumRows;
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return num_rows;
	//int res = ::get_num_rows(board_id, &num_rows);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	/**
	* get number of rows in returned from @ref get_board_data() 2d array
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_eeg_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlEeg;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;
 
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlEeg;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//int res = ::get_eeg_channels(board_id, eeg_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	/**
	* get row indices which hold EEG data, for some board we can not split EEG\EMG\...
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_emg_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlEmg;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;

	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlEmg;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;

	//int *emg_channels = new int[MAX_CHANNELS];
	//int res = ::get_emg_channels(board_id, emg_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return emg_channels;
	/**
	* get row indices which hold EMG data, for some board we can not split EEG\EMG\...
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_ecg_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlEcg;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;

	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlEcg;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;
	//int *ecg_channels = new int[MAX_CHANNELS];
	//int res = ::get_ecg_channels(board_id, ecg_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return ecg_channels;
	/**
	* get row indices which hold ECG data, for some board we can not split EEG\EMG\...
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_eog_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlEog;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;

	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlEog;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;
	//int *eog_channels = new int[MAX_CHANNELS];
	//int res = ::get_eog_channels(board_id, eog_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return eog_channels;
	/**
	* get row indices which hold EOG data, for some board we can not split EEG\EMG\...
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_eda_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlEda;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;
/*
	int *output_array = new int[MAX_CHANNELS];
	switch (board_id) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				std::vector<int> values = m_pWifiCytonDaisy->m_vChnlEda;
				if (!values.empty()) {
					memcpy(output_array, &values[0], sizeof(int) * values.size());
				}
				*len = values.size();
			}
			break;
		default:
			break;
	}
	return output_array;*/
	//int *eda_channels = new int[MAX_CHANNELS];
	//int res = ::get_eda_channels(board_id, eda_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return eda_channels;
	/**
	* get row indices which hold EDA data
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_ppg_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlPpg;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;

	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlPpg;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;
	//int *ppg_channels = new int[MAX_CHANNELS];
	//int res = ::get_ppg_channels(board_id, ppg_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return ppg_channels;
	/**
	* get row indices which hold PPG data
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_accel_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlAcc;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;


	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlAcc;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;
	//int *accel_channels = new int[MAX_CHANNELS];
	//int res = ::get_accel_channels(board_id, accel_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return accel_channels;
	/**
	* get row indices which hold accel data
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_analog_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlAnlg;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;

	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlAnlg;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;
	//int *analog_channels = new int[MAX_CHANNELS];
	//int res = ::get_analog_channels(board_id, analog_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return analog_channels;
	/**
	* get row indices which hold analog data
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_gyro_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlGyro;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;

	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlGyro;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;
	//int *gyro_channels = new int[MAX_CHANNELS];
	//int res = ::get_gyro_channels(board_id, gyro_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return gyro_channels;
	/**
	* get row indices which hold gyro data
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_other_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlOther;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;

	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlOther;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;
	//int *other_channels = new int[MAX_CHANNELS];
	//int res = ::get_other_channels(board_id, other_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return other_channels;
	/**
	* get row indices which hold other information
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}

int *CFaceBoardShim::get_temperature_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlTmprt;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;

	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlTmprt;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;
	//int *temperature_channels = new int[MAX_CHANNELS];
	//int res = ::get_temperature_channels(board_id, temperature_channels, len);
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed get board info", res);
	//}
	//return temperature_channels;
	/**
	* get row indices which hold temperature data
	* @param board_id board if for your board
	* @throw BrainFlowException If this board has no such data exit code is UNSUPPORTED_BOARD_ERROR
	*/
}
int *CFaceBoardShim::get_resistance_channels(int board_id, int *len)
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	int *output_array = new int[MAX_CHANNELS];
	std::vector<int> values = pDvcBd->m_vChnlRsist;
	if (!values.empty()) {
		memcpy(output_array, &values[0], sizeof(int) * values.size());
	}
	*len = values.size();
	return output_array;


	//int *output_array = new int[MAX_CHANNELS];
	//switch (board_id) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			std::vector<int> values = m_pWifiCytonDaisy->m_vChnlRsist;
	//			if (!values.empty()) {
	//				memcpy(output_array, &values[0], sizeof(int) * values.size());
	//			}
	//			*len = values.size();
	//		}
	//		break;
	//	default:
	//		break;
	//}
	//return output_array;
	//int *resistance_channels = new int[MAX_CHANNELS];
	//int res = ::get_eeg_channels(board_id, resistance_channels, len);
	//if (res != (int)BrainFlowExitCodes::STATUS_OK) {
	//	// throw BrainFlowException("failed get board info", res);	
	//	return 0;
	//}																		   
	//return resistance_channels;
}


std::string *CFaceBoardShim::get_eeg_names(int board_id, int *len)
{
	std::string stest = "test";

	char *eeg_names = new char[4096];
	int string_len = 0;
	//int res = ::get_eeg_names(board_id, eeg_names, &string_len);
	//if (res != (int)BrainFlowExitCodes::STATUS_OK) {
	//	return new std::string[3];// throw BrainFlowException("failed get board info", res);
	//}
	std::string line(eeg_names, 0, string_len);
	std::istringstream ss(line);
	std::vector<std::string> out;
	std::string single_name;
	while (std::getline(ss, single_name, ',')) {
		out.push_back(single_name);
	}
	delete[] eeg_names;

	std::string *result = new std::string[out.size()];
	std::copy(out.begin(), out.end(), result);
	*len = out.size();

	return result;

	 return &stest;
}


int CFaceBoardShim::resetChnl()
{
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;
	return pDvcBd->resetChnl();


	//switch (m_nBoardID) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			return m_pWifiCytonDaisy->resetChnl();
	//		}
	//		break;
	//	default:
	//		break;
	//}

	//return 0;
}


int CFaceBoardShim::cleanDevice()
{
	if (m_pWifiCyton) {
		delete m_pWifiCyton;
		m_pWifiCyton = NULL;
	}
	if (m_pWifiCytonDaisy) {
		delete m_pWifiCytonDaisy;
		m_pWifiCytonDaisy = NULL;
	}

	return true;
}


CMeBoardxjWifiOBxj* CFaceBoardShim::getDevice(BOOL bInit)
{
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (bInit) {
				if (!m_pWifiCytonDaisy) {
					m_pWifiCytonDaisy = new CMeBoardxjWifiOBxjCytonDaisy();
				}
			}
			return m_pWifiCytonDaisy;
			break;
		case   HDWR_WIFI_OPENBCI_CYTON:
			if (bInit) {
				if (!m_pWifiCyton) {
					m_pWifiCyton = new CMeBoardxjWifiOBxjCyton();
				}
			}	
			return m_pWifiCyton;
			break;
		default:
			break;
	}

	return NULL;
}


int CFaceBoardShim::setDriverDevice2BoardId(CHdwrConfigxj* pHdwrCnfg)
{
	if (!pHdwrCnfg) return false;
	switch (pHdwrCnfg->m_nDeviceType) {
		case HDWR_WIFI_OPENBCI_CYTON:
			m_nBoardID = HDWR_WIFI_OPENBCI_CYTON;
			break;
		case HDWR_WIFI_OPENBCI_DAISY:
			m_nBoardID = HDWR_WIFI_OPENBCI_DAISY;
			break;
		default:
			ASSERT(false);
	}

	return true;
}


int CFaceBoardShim::setParams2string(BrainFlowInputParams params)
{
	Json::Value  j;
	Json::StreamWriterBuilder builder; //Json::FastWriter writer;
	j["serial_port"] = params.serial_port;
	j["ip_protocol"] = params.ip_protocol;
	j["ip_port"] = params.ip_port;
	j["ip_address"] = params.ip_address;
	j["mac_address"] = params.mac_address;
	j["other_info"] = params.other_info;
	j["timeout"] = params.timeout;
	j["serial_number"] = params.serial_number;
	serialized_params = Json::writeString(builder, j);// j.dump();

	return true;
}


int CFaceBoardShim::clean()
{
	if (m_pWifiCyton) {
		delete m_pWifiCyton;
		m_pWifiCyton = NULL;
	}
	if (m_pWifiCytonDaisy) {
		delete m_pWifiCytonDaisy;
		m_pWifiCytonDaisy = NULL;
	}
	m_pWiThreadReadSnsStat = NULL;
	m_pWnThOpenBciMonit = NULL;
	m_pWnThOpenBciRecord = NULL;

	return true;
}


int CFaceBoardShim::registDeviceBoardInfoInfo(int nSet)
{
	CWinApp* pApp = AfxGetApp();
	if (!pApp) {
		AfxMessageBox(_T("Get App error!?"));
		return false;
	}

	CString sSectionName = _T("OPENBCI_WIFI_DRIVERFACE_PARAMS");
	CString sEntryCom = _T("OPENBCI_COM_NAME");
	CString sEntryMacAdrs = _T("OPENBCI_WIFI_MACADRS");
	CString sEntryIpAdrs = _T("OPENBCI_WIFI_IPADDRESS");
	CString sEntryIpPort = _T("OPENBCI_WIFI_IPPORT");
	CString sEntryIpProtocol = _T("OPENBCI_WIFI_IP_PROTOCOL");
	CString sEntryOtherInfo = _T("OPENBCI_WIFI_OTHER_INFO");
	CString sEntryTimeOut = _T("OPENBCI_WIFI_TIME_OUT");
	CString sEntrySrlNum = _T("OPENBCI_SERIAL_NUMBER");

	if (nSet) {
		CMeBoardxjWifiOBxj* pBd = getDevice(false);
		if (!pBd) return false;
		if (pBd) {
			pApp->WriteProfileString(sSectionName, sEntryCom, CString(m_BfParams.serial_port.c_str()));
			pApp->WriteProfileString(sSectionName, sEntryMacAdrs, CString(m_BfParams.mac_address.c_str()));
			pApp->WriteProfileString(sSectionName, sEntryIpAdrs, CString(m_BfParams.ip_address.c_str()));

			pApp->WriteProfileInt(sSectionName, sEntryIpPort, m_BfParams.ip_port);
			pApp->WriteProfileInt(sSectionName, sEntryIpProtocol, m_BfParams.ip_protocol);

			pApp->WriteProfileString(sSectionName, sEntryOtherInfo, CString(m_BfParams.other_info.c_str()));
			pApp->WriteProfileInt(sSectionName, sEntryTimeOut, m_BfParams.timeout);
			pApp->WriteProfileString(sSectionName, sEntrySrlNum, CString(m_BfParams.serial_number.c_str()));

			pApp->WriteProfileInt(sSectionName, sEntryIpPort, m_nBoardID);

			//m_sDriverName = CString(pBd->m_sIpAdrs.c_str());
		}

	} else {
		m_BfParams.serial_port = (CStringA)pApp->GetProfileString(sSectionName, sEntryCom, _T(""));
		m_BfParams.mac_address = (CStringA)pApp->GetProfileString(sSectionName, sEntryMacAdrs, _T(""));
		m_BfParams.ip_address = (CStringA)pApp->GetProfileString(sSectionName, sEntryIpAdrs, _T(""));

		m_BfParams.ip_port = pApp->GetProfileInt(sSectionName, sEntryIpPort, m_BfParams.ip_port);
		m_BfParams.ip_protocol = pApp->GetProfileInt(sSectionName, sEntryIpProtocol, m_BfParams.ip_protocol);

		m_BfParams.other_info = (CStringA)pApp->GetProfileString(sSectionName, sEntryOtherInfo, _T(""));
		m_BfParams.timeout = pApp->GetProfileInt(sSectionName, sEntryTimeOut, m_BfParams.timeout);
		m_BfParams.serial_number = (CStringA)pApp->GetProfileString(sSectionName, sEntrySrlNum, _T(""));

		m_nBoardID = pApp->GetProfileInt(sSectionName, sEntryIpPort, m_nBoardID);
 
	}

	return true;
}
