#include "stdafx.h"
#include "FaceBoardShim01Bsc.h"

#include "MeBoardxjStream.h"
#include <iostream>
#include <stdlib.h>
#include <string>
#include <fstream>
#include <windows.h>
using namespace std;

void check_error(int ec)
{
	if (ec != STATUS_OK) {
		cout << "exit code is " << ec << endl;
		exit(ec);
	}
}

void write_csv(const char *filename, double **data_buf, int data_count, int total_channels)
{
	ofstream output_file;
	output_file.open(filename);
	for (int i = 0; i < data_count; i++) {
		for (int j = 0; j < total_channels; j++) {
			output_file << data_buf[i][j] << ",";
		}
		output_file << endl;
	}
	output_file.close();
}

CFaceBoardShim01Bsc::CFaceBoardShim01Bsc()
{
}


CFaceBoardShim01Bsc::~CFaceBoardShim01Bsc()
{
}


int CFaceBoardShim01Bsc::stream2socket()
{
	// choose any valid multicast address(from "224.0.0.0" to "239.255.255.255") and port
	CMeBoardxjStream bs;
	bs.start_stream(450000, "streaming_board://225.1.1.1:6677");

	return true;
	/*
	m_nBoardID: -2

	ip_address field of BrainFlowInputParams structure, for example above it’s 225.1.1.1
	ip_port field of BrainFlowInputParams structure, for example above it’s 6677
	other_info field of BrainFlowInputParams structure, write there m_nBoardID for
	a board which acts like data provider(master board)

	*/
}

int CFaceBoardShim01Bsc::getChannels()
{
	CMeBoardxjWifiOBxj* pBd = getDevice(false);
	if (!pBd) return 0;

	m_BfParams = pBd->m_paramB;
	m_nTotalChnl = pBd->m_nChnl;

	return m_nTotalChnl;

/*
	CMeBoardxjWifiOBxjCytonDaisy* pCytonDaisy = NULL;
	if (!m_pWifiCytonDaisy) {
		pCytonDaisy = new CMeBoardxjWifiOBxjCytonDaisy(m_BfParams);
		if (!pCytonDaisy) return false;
	} else {
		pCytonDaisy = (CMeBoardxjWifiOBxjCytonDaisy*)m_pWifiCytonDaisy;
		if (!pCytonDaisy) return false;
	}
	
	To choose this board in BoardShim constructor please specify:

	m_nBoardID: 2

	serial_port field of BrainFlowInputParams structure

	*/
}

void CFaceBoardShim01Bsc::print_head(double **data_buf, int num_channels, int num_data_points)
{
	std::cout << "Total Channels for this board: " << num_channels << std::endl;
	int num_points = (num_data_points < 5) ? num_data_points : 5;
	for (int i = 0; i < num_channels; i++) {
		std::cout << "Channel " << i << ": ";
		for (int j = 0; j < num_points; j++) {
			std::cout << data_buf[i][j] << ",";
		}
		std::cout << std::endl;
	}
}

bool CFaceBoardShim01Bsc::parse_args(int argc, char **argv, struct BrainFlowInputParams *params, int *m_nBoardID)
{
	bool board_id_found = false;
	for (int i = 1; i < argc; i++) {
		if (std::string(argv[i]) == std::string("--board-id")) {
			if (i + 1 < argc) {
				i++;
				board_id_found = true;
				*m_nBoardID = std::stoi(std::string(argv[i]));
			} else {
				std::cerr << "missed argument" << std::endl;
				return false;
			}
		}
		if (std::string(argv[i]) == std::string("--ip-address")) {
			if (i + 1 < argc) {
				i++;
				params->ip_address = std::string(argv[i]);
			} else {
				std::cerr << "missed argument" << std::endl;
				return false;
			}
		}
		if (std::string(argv[i]) == std::string("--ip-port")) {
			if (i + 1 < argc) {
				i++;
				params->ip_port = std::stoi(std::string(argv[i]));
			} else {
				std::cerr << "missed argument" << std::endl;
				return false;
			}
		}
		if (std::string(argv[i]) == std::string("--serial-port")) {
			if (i + 1 < argc) {
				i++;
				params->serial_port = std::string(argv[i]);
			} else {
				std::cerr << "missed argument" << std::endl;
				return false;
			}
		}
		if (std::string(argv[i]) == std::string("--ip-protocol")) {
			if (i + 1 < argc) {
				i++;
				params->ip_protocol = std::stoi(std::string(argv[i]));
			} else {
				std::cerr << "missed argument" << std::endl;
				return false;
			}
		}
		if (std::string(argv[i]) == std::string("--timeout")) {
			if (i + 1 < argc) {
				i++;
				params->timeout = std::stoi(std::string(argv[i]));
			} else {
				std::cerr << "missed argument" << std::endl;
				return false;
			}
		}
		if (std::string(argv[i]) == std::string("--other-info")) {
			if (i + 1 < argc) {
				i++;
				params->other_info = std::string(argv[i]);
			} else {
				std::cerr << "missed argument" << std::endl;
				return false;
			}
		}
		if (std::string(argv[i]) == std::string("--mac-address")) {
			if (i + 1 < argc) {
				i++;
				params->mac_address = std::string(argv[i]);
			} else {
				std::cerr << "missed argument" << std::endl;
				return false;
			}
		}
	}
	if (!board_id_found) {
		std::cerr << "board id is not provided" << std::endl;
		return false;
	}
	return true;
}

int CFaceBoardShim01Bsc::readData(int argc, char** argv)
{
	struct BrainFlowInputParams param;
	int boardId = 0;
	if (!parse_args(argc, argv, &param, &boardId)) {
		return -1;
	}

	//BoardShim::enable_dev_board_logger();

	//BoardShim *board = new BoardShim(m_nBoardID, params);
	m_nBoardID = boardId;
	m_BfParams = param;
	//
	double **data = NULL;
	int res = 0;
	int num_rows = 0;

	//try {
	//	prepare_session();
	//	start_stream();
	//	// board->start_stream (45000, (char *)"file://file_stream_test.csv:a"); // store data in a
	//	// file directly during streaming
	//	//BoardShim::log_message((int)LogLevels::LEVEL_INFO, "Start sleeping in the main thread");

	//	Sleep(5000);


	//	stop_stream();

	//	int data_count = 0;
	//	data = get_board_data(&data_count);
	//	//BoardShim::log_message((int)LogLevels::LEVEL_INFO, "read %d packages", data_count);
	//	release_session();

	//	// for STREAMING_BOARD you have to query information using board id for master board
	//	// because for STREAMING_BOARD data format is determined by master board!
	//	if (m_nBoardID == HDWR_WIFI_NET_STREAMER) {
	//		m_nBoardID = std::stoi(m_BfParams.other_info);// .m_BfParams);
	//		//BoardShim::log_message((int)LogLevels::LEVEL_INFO, "Use Board Id %d", m_nBoardID);
	//	}
	//	num_rows = get_num_rows(m_nBoardID);
	//	std::cout << std::endl << "Data from the board" << std::endl << std::endl;
	//	print_head(data, num_rows, data_count);
	//} catch (const std::exception &err) {// BrainFlowException &err) {
	//	//BoardShim::log_message((int)LogLevels::LEVEL_ERROR, err.what());
	//	res = 0;// err.exit_code;
	//	if (is_prepared()) {
	//		release_session();
	//	}
	//}

	if (data != NULL) {
		for (int i = 0; i < num_rows; i++) {
			delete[] data[i];
		}
	}
	delete[] data;
	//delete board;

	return res;
}

int CFaceBoardShim01Bsc::writeData2File(int argc, char** argv)
{
	struct BrainFlowInputParams params;
	// use synthetic board for demo
	m_nBoardID = HDWR_VIRT_EEG19C2R;
	double **data = NULL;
	int res = 0;
	int num_rows = 0;

	//try {
	//	prepare_session();
	//	start_stream();

	//	Sleep(5000);

	//	stop_stream();
	//	int data_count = 0;
	//	data = get_board_data(&data_count);

	//	release_session();
	//	num_rows = get_num_rows(m_nBoardID);
	//	std::cout << std::endl << "Data from the board" << std::endl << std::endl;
	//	print_head(data, num_rows, data_count);

	//	// demo for serialization
	//	//DataFilter::write_file(
	//	//	data, num_rows, data_count, "test.csv", "w"); // use "a" for append mode
	//	int restored_num_rows = 0;
	//	int restored_num_cols = 0;
	//	double **restored_data = NULL;
	//	//	DataFilter::read_file(&restored_num_rows, &restored_num_cols, "test.csv");
	//	std::cout << std::endl << "Data from the file, num packages is " << restored_num_cols << std::endl << std::endl;
	//	print_head(restored_data, restored_num_rows, restored_num_cols);
	//	for (int i = 0; i < restored_num_rows; i++) {
	//		delete[] restored_data[i];
	//	}
	//	delete[] restored_data;
	//} catch (const std::exception &err) {// BrainFlowException &err) {
	//	//BoardShim::log_message((int)LogLevels::LEVEL_ERROR, err.what());
	//	res = false;// err.exit_code;
	//}

	if (data != NULL) {
		for (int i = 0; i < num_rows; i++) {
			delete[] data[i];
		}
	}
	delete[] data;

	return res;
}

int CFaceBoardShim01Bsc::writeData2File2(int argc, char** argv)
{
	if (argc != 2) {
		cout << "port name is required" << endl;
		return -1;
	}
	m_nBoardID = HDWR_COM_OPENBCI_CYTON;
	//BoardShim *cyton = new BoardShim(CYTON_BOARD, argv[1]);
	//DataHandler *dh = new DataHandler(CYTON_BOARD);
	int buffer_size = 250 * 60;
	double **data_buf = (double **)malloc(sizeof(double *) * buffer_size);
	for (int i = 0; i < buffer_size; i++) {
		data_buf[i] = (double *)malloc(sizeof(double) *  m_nTotalChnl);
	}
	int res = STATUS_OK;
	int data_count;

	//res =  prepare_session();
	//check_error(res);
	//res =  start_stream(buffer_size);
	//check_error(res);
	//
	//Sleep(5000);
	//

	//res =  stop_stream();
	//check_error(res);
	//res =  get_board_data_count(&data_count);
	//check_error(res);
	//res =  get_board_data(data_count, data_buf);
	//check_error(res);
	//res =  release_session();
	//check_error(res);
	//dh->preprocess_data(data_buf, data_count);

	//write_csv("board_data.csv", data_buf, data_count, total_channels);

	//for (int i = 0; i < buffer_size; i++)
	//	free(data_buf[i]);
	//free(data_buf);

	//delete dh;
	//delete cyton;

	return 0;
}

