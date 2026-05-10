#pragma once
#include <thread>
#include "MeBoardxj.h"
#include "MeSerial.h"

class  AFX_EXT_CLASS CMeBoardxjSerialOB : public CMeBoardxj
{
public:
	CMeBoardxjSerialOB();
	CMeBoardxjSerialOB(int num_channels, struct BrainFlowInputParams params, int board_id);
	~CMeBoardxjSerialOB();
public:
	volatile bool keep_alive;
	bool m_bInitialized;
	bool is_streaming;
	std::thread m_threadStreaming;

	CMeSerial *serial;
	int num_channels;
public:
	virtual int prepare_session();
	virtual int start_stream(int buffer_size, char *streamer_params);
	virtual int stop_stream();
	virtual int release_session();
	virtual int config_board(char *config);

public:
	virtual void read_thread() = 0;

	virtual int open_port();
	virtual int status_check();
	virtual int set_port_settings();
	virtual int send_to_board(char *msg);
};

