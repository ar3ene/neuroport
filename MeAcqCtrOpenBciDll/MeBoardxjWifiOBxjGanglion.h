#pragma once
#include "MeBoardxjWifiOBxj.h"
#define ADS1299_Vref 4.5
#define ADS1299_gain 24.0

class CMeBoardxjWifiOBxjGanglion : public CMeBoardxjWifiOBxj {
public:
	CMeBoardxjWifiOBxjGanglion();
	CMeBoardxjWifiOBxjGanglion(BrainFlowInputParams params);
	~CMeBoardxjWifiOBxjGanglion();
public:
	const float  accel_scale = (0.02f / 16.0f) / 1.25f; // 1.25 experimental number  0.032f;
	const float  eeg_scale = (1.2f * 1000000) / (8388607.0f * 1.5f * 51.0f);
	bool m_bCheckingImpedance;// is_cheking_impedance;	   volatile

private:
	void read_threadOld();

protected:
	void read_thread();
	void read_thread_impedance();
public:
	int start_stream(int buffer_size, char *streamer_params);
	int stop_stream();
	int config_board(char *config);
	int initDefault();
};

