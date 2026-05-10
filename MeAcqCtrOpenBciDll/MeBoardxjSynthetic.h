#pragma once
#include <thread>
#include "MeBoardxj.h"
#include "BoardController.h"

class  AFX_EXT_CLASS CMeBoardxjSynthetic : public CMeBoardxj
{
public:
	CMeBoardxjSynthetic();
	CMeBoardxjSynthetic(BrainFlowInputParams params);
	~CMeBoardxjSynthetic();
public:
	volatile bool keep_alive;
	bool m_bInitialized;
	bool is_streaming;
	std::thread m_threadStreaming;

	int num_channels;
	float amplitude;
	float shift;
	float noise;
	//int sampling_rate;

public:

	int prepare_session();
	int start_stream(int buffer_size, char *streamer_params);
	int stop_stream();
	int release_session();
	int config_board(char *config);
	void read_thread();

};

