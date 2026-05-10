#include "stdafx.h"
#include <chrono>
#include <fstream>
#include <math.h>
#include <random>
#include <string.h>
#include <string>
#include "MeBoardxjSynthetic.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

CMeBoardxjSynthetic::CMeBoardxjSynthetic()
{
}

CMeBoardxjSynthetic::CMeBoardxjSynthetic(BrainFlowInputParams params)
	: CMeBoardxj(HDWR_VIRT_EEG19C2R, params)//	 (int)BoardIds::HDWR_VIRT_EEG19C2R,
{
	this->is_streaming = false;
	this->keep_alive = false;
	this->m_bInitialized = false;
	this->num_channels = 8;
	this->amplitude = 1000;
	this->shift = 0.3f;
	this->noise = 0.75f;
	//this->sampling_rate = 256;

	m_sName = "synthetic";
	m_dSmpRate = 250; //256?
	m_nChnlNumPkg = 0;

	m_nNumRows = 31;
	m_vChnlBattery.push_back(29);
	m_vChnlTimeStmp.push_back(30);
	for (int c = 0; c < 16; c++) {
		m_vChnlEeg.push_back(1 + c);
		m_vChnlEmg.push_back(1 + c);
		m_vChnlEcg.push_back(1 + c);
		m_vChnlEog.push_back(1 + c);

	}
	m_vChnlAcc.push_back(17);
	m_vChnlAcc.push_back(18);
	m_vChnlAcc.push_back(19);

	m_vChnlGyro.assign({ 20, 21, 22 });// push_back(20);
	//m_vChnlGyro.push_back(21);
	//m_vChnlGyro.push_back(22);

	m_vChnlEda.push_back(23);
	m_vChnlPpg.assign({ 24, 25 });
	m_vChnlTmprt.assign({ 25 });

	m_vChnlRsist.assign({ 27, 28 });

}

CMeBoardxjSynthetic::~CMeBoardxjSynthetic()
{
//	skip_logs = true;
	release_session();
}

int CMeBoardxjSynthetic::prepare_session()
{
	//safe_logger(spdlog::level::trace, "prepare session");
	if (m_bInitialized) {
		//safe_logger(spdlog::level::info, "Session is already prepared");
		return STATUS_OK;
	}
	m_bInitialized = true;
	return STATUS_OK;
}

int CMeBoardxjSynthetic::start_stream(int buffer_size, char *streamer_params)
{
	//safe_logger(spdlog::level::trace, "start stream");
	if (this->is_streaming) {
		//safe_logger(spdlog::level::err, "Streaming thread already running");
		return STREAM_ALREADY_RUN_ERROR;
	}
	if (buffer_size <= 0 || buffer_size > MAX_CAPTURE_SAMPLES) {
		//safe_logger(spdlog::level::err, "invalid array size");
		return INVALID_BUFFER_SIZE_ERROR;
	}

	if (this->m_pStreamer) {
		delete this->m_pStreamer;
		this->m_pStreamer = NULL;
	}
	if (this->m_pDataBuf) {
		delete this->m_pDataBuf;
		this->m_pDataBuf = NULL;
	}
	int res = prepare_streamer(streamer_params);
	if (res !=  STATUS_OK) {
		return res;
	}
	this->m_pDataBuf = new CDataBuffer(num_channels + 4, buffer_size);
	if (!this->m_pDataBuf->is_ready()) {
		//safe_logger(spdlog::level::err, "unable to prepare buffer with size {}", buffer_size);
		delete m_pDataBuf;
		m_pDataBuf = NULL;
		return INVALID_BUFFER_SIZE_ERROR;
	}

	this->keep_alive = true;
	this->m_threadStreaming = std::thread([this] { this->read_thread(); });
	this->is_streaming = true;
	return  STATUS_OK;
}

int CMeBoardxjSynthetic::stop_stream()
{
	//safe_logger(spdlog::level::trace, "stop stream");
	if (this->is_streaming) {
		this->keep_alive = false;
		this->is_streaming = false;
		this->m_threadStreaming.join();
		if (this->m_pStreamer) {
			delete this->m_pStreamer;
			this->m_pStreamer = NULL;
		}
		return STATUS_OK;
	} else {
		return STREAM_THREAD_IS_NOT_RUNNING;
	}
}

int CMeBoardxjSynthetic::release_session()
{
	//safe_logger(spdlog::level::trace, "release session");
	if (this->m_bInitialized) {
		this->stop_stream();

		if (this->m_pDataBuf) {
			delete this->m_pDataBuf;
			this->m_pDataBuf = NULL;
		}
		this->m_bInitialized = false;
	}
	return STATUS_OK;
}


void CMeBoardxjSynthetic::read_thread()
{
	// predefined based sin wave
	unsigned char counter = 0;
	int num_samples = 256;//constexpr 
	float base_wave[256];
	for (int i = 0; i < num_samples; i++) {
		float rads = (float)(M_PI / 180.0f);
		base_wave[i] = this->amplitude * sin(1.8f * i * rads + this->shift);
	}
	// eeg channels + 3 accel channels + package num
	double *package = new double[this->num_channels + 3 + 1];
	// random distr for noise
	uint64_t seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
	std::mt19937 mt(static_cast<uint32_t> (seed));
	float max_noise = (this->noise > 0.001f) ? this->noise : 0.001f;
	float range = (this->amplitude * max_noise) / 2.0f;
	//safe_logger(spdlog::level::info, "noise range is {}:{}", -range, range);
	//safe_logger(spdlog::level::info, "amplitude is {}", this->amplitude);
	//safe_logger(spdlog::level::info, "shift is {}", this->shift);
	std::uniform_real_distribution<float> dist(0 - range, range);

	while (this->keep_alive) {
		// package num
		package[0] = (double)counter;
		// eeg
		for (int i = 0; i < this->num_channels; i++) {
			package[i + 1] = base_wave[counter] + dist(mt);
		}
		// accel
		package[1 + this->num_channels] = dist(mt);
		package[2 + this->num_channels] = dist(mt);
		package[3 + this->num_channels] = dist(mt);

		double timestamp = get_timestamp();
		this->m_pDataBuf->add_data(timestamp, package);
		this->m_pStreamer->stream_data(package, this->num_channels + 3 + 1, timestamp);
		counter++;

		Sleep((int)(1000 / m_dSmpRate));// this->sampling_rate));

	}
	delete[] package;

	/*
#ifdef _WIN32
		Sleep((int)(1000 / this->sampling_rate));
#else
		usleep((int)(1000000 / this->sampling_rate));
#endif
	}	
	
	*/
}

int CMeBoardxjSynthetic::config_board(char *config)
{
	return validate_config(config);
}
