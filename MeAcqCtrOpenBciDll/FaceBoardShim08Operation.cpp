#include "stdafx.h"
#include "FaceBoardShim08Operation.h"


CFaceBoardShim08Operation::CFaceBoardShim08Operation()
{
}


CFaceBoardShim08Operation::~CFaceBoardShim08Operation()
{
}

int CFaceBoardShim08Operation::prepare_session()
{
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (!m_pWifiCytonDaisy) {
				m_pWifiCytonDaisy = new  CMeBoardxjWifiOBxjCytonDaisy();
				if (!m_pWifiCytonDaisy) return false;
			}
			return m_pWifiCytonDaisy->prepare_session();
			break;
		case HDWR_WIFI_OPENBCI_CYTON:
			if (!m_pWifiCyton) {
				m_pWifiCyton = new 	CMeBoardxjWifiOBxjCyton();
				if (!m_pWifiCyton) return false;
			}
			return m_pWifiCyton->prepare_session();
			break;
		default:
			break;
	}
	return false;
	//int res = ::prepare_session(board_id, const_cast<char *> (serialized_params.c_str()));
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed to prepare session", res);
	//}

}

bool CFaceBoardShim08Operation::is_prepared()
{
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (!m_pWifiCytonDaisy) return false;
			if (!m_pWifiCytonDaisy->isPrepared()) return false;
			break;
		case HDWR_WIFI_OPENBCI_CYTON:
			if (!m_pWifiCyton) return false;
			if (!m_pWifiCyton->isPrepared())	 return false;
			break;
		default:
			return false;
			break;
	}
	return true;
	//int res = ::is_prepared(&prepared, board_id, const_cast<char *> (serialized_params.c_str()));
	//if (res != STATUS_OK) {
	//	return false;// throw BrainFlowException("failed to check session", res);
	//}
}

int CFaceBoardShim08Operation::start_stream() //int buffer_size, char *streamer_params)
{
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				return m_pWifiCytonDaisy->start_streamAcq();// buffer_size, streamer_params);
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				return m_pWifiCyton->start_streamAcq();// buffer_size, streamer_params);
			}
			break;
		default:
			break;
	}
	return false;
	/**
	//int res = ::start_stream(
	//	buffer_size, streamer_params, board_id, const_cast<char *> (serialized_params.c_str()));
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed to start stream", res);
	//}


	* start streaming thread and store data in ringbuffer
	* @param buffer_size size of internal ring buffer
	* @param streamer_params use it to pass data packages further or store them directly during streaming,
	supported values: "file://%file_name%:w", "file://%file_name%:a", "streaming_board://%multicast_group_ip%:%port%"".
	Range for multicast addresses is from "224.0.0.0" to "239.255.255.255"


	use it to pass data packages further or store them directly during streaming, supported values: “file://%file_name%:w”, “file://%file_name%:a”, “streaming_board://%multicast_group_ip%:%port%”“.

	Range for multicast addresses is from “224.0.0.0” to “239.255.255.255”
	*/
}

int CFaceBoardShim08Operation::stop_stream()
{
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				return m_pWifiCytonDaisy->stop_stream();
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				return m_pWifiCyton->stop_stream();
			}
			break;
		default:
			break;
	}
	return false;
	//int res = ::stop_stream(board_id, const_cast<char *> (serialized_params.c_str()));
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed to stop stream", res);
	//}
}

int CFaceBoardShim08Operation::release_session()
{
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				return m_pWifiCytonDaisy->release_session();
			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				return m_pWifiCyton->release_session();
			}
			break;
		default:
			break;
	}

	return false;
	//int res = ::release_session(board_id, const_cast<char *> (serialized_params.c_str()));
	//if (res != STATUS_OK) {
	//	//throw BrainFlowException("failed to release session", res);
	//}
}

