#pragma once
#include <thread>

#include "MeMultiCastClient.h"
#include "MeBoardxj.h"

//STREAMING_BOARD = -2,

class  AFX_EXT_CLASS CMeBoardxjStream : public CMeBoardxj
{
public:
	CMeBoardxjStream();
	CMeBoardxjStream(struct BrainFlowInputParams params);
	~CMeBoardxjStream();
public:
	volatile bool keep_alive;
	bool m_bInitialized;
	bool is_streaming;
	std::thread m_threadStreaming;

	CMeMultiCastClient *client;

public:

	int prepare_session();
	int start_stream(int buffer_size, char *streamer_params);
	int stop_stream();
	int release_session();
	int config_board(char *config);

	void read_thread();

};

