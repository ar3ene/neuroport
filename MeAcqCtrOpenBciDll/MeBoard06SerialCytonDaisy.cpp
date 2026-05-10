#include "stdafx.h"
#include "MeBoard06SerialCytonDaisy.h"
#include "MeCustomCast.h"

#define START_BYTE 0xA0
#define END_BYTE_STANDARD 0xC0
#define END_BYTE_ANALOG 0xC1
#define END_BYTE_MAX 0xC6

CMeBoardxjSerialOBxjCytonDaisy::CMeBoardxjSerialOBxjCytonDaisy()
{
}
CMeBoardxjSerialOBxjCytonDaisy::CMeBoardxjSerialOBxjCytonDaisy(struct BrainFlowInputParams params)
	: CMeBoardxjSerialOBxj(30, params, HDWR_COM_OPENBCI_DAISY) //(int)CYTON_DAISY_BOARD)
{
	m_sName = "CytonDaisy";
	m_dSmpRate = 125;
	m_nChnlNumPkg = 0;

	m_nNumRows = 31;
	m_vChnlName.assign({ "Fp1", "Fp2", "C3", "C4", "P7", "P8", "O1", "O2", "F7", "F8", "F3", "F4", "T7", "T8", "P3", "P4" });
	m_vChnlTimeStmp.assign({ 30 });
	m_vChnlBattery.push_back(29);
	for (int c = 0; c < 16; c++) {
		m_vChnlEeg.push_back(1 + c);
		m_vChnlEmg.push_back(1 + c);
		m_vChnlEcg.push_back(1 + c);
		m_vChnlEog.push_back(1 + c);

	}
	m_vChnlAcc.assign({ 17, 18, 19 });
	m_vChnlAnlg.assign({ 27, 28, 29 });
	m_vChnlOther.assign({ 20, 21, 22, 23, 24, 25, 26 });
}

CMeBoardxjSerialOBxjCytonDaisy::~CMeBoardxjSerialOBxjCytonDaisy()
{
}

void CMeBoardxjSerialOBxjCytonDaisy::read_thread()
{
	// format is the same as for cyton but need to join two packages together
	/*
	Byte 1: 0xA0
	Byte 2: Sample Number
	Bytes 3-5: Data value for EEG channel 1
	Bytes 6-8: Data value for EEG channel 2
	Bytes 9-11: Data value for EEG channel 3
	Bytes 12-14: Data value for EEG channel 4
	Bytes 15-17: Data value for EEG channel 5
	Bytes 18-20: Data value for EEG channel 6
	Bytes 21-23: Data value for EEG channel 6
	Bytes 24-26: Data value for EEG channel 8
	Aux Data Bytes 27-32: 6 bytes of data
	Byte 33: 0xCX where X is 0-F in hex
	*/
	int res;
	unsigned char b[32];
	double package[30] = { 0. };
	bool first_sample = false;
	while (keep_alive) {
		// check start byte
		res = serial->read_from_serial_port(b, 1);
		if (res != 1) {
			//safe_logger(spdlog::level::debug, "unable to read 1 byte");
			continue;
		}
		if (b[0] != START_BYTE) {
			continue;
		}

		int remaining_bytes = 32;
		int pos = 0;
		while ((remaining_bytes > 0) && (keep_alive)) {
			res = serial->read_from_serial_port(b + pos, remaining_bytes);
			remaining_bytes -= res;
			pos += res;
		}
		if (!keep_alive) {
			return;
		}

		if ((b[31] < END_BYTE_STANDARD) || (b[31] > END_BYTE_MAX)) {
			//safe_logger(spdlog::level::warn, "Wrong end byte {}", b[31]);
			continue;
		}

		// place unprocessed bytes to other_channels for all modes
		if ((b[0] % 2 == 0) && (first_sample)) {
			// eeg
			for (int i = 0; i < 8; i++) {
				package[i + 9] = eeg_scale * cast_24bit_to_int32(b + 1 + 3 * i);
			}
			// need to average other_channels
			package[21] += (double)b[25];
			package[22] += (double)b[26];
			package[23] += (double)b[27];
			package[24] += (double)b[28];
			package[25] += (double)b[29];
			package[26] += (double)b[30];
			package[21] /= 2.0;
			package[22] /= 2.0;
			package[23] /= 2.0;
			package[24] /= 2.0;
			package[25] /= 2.0;
			package[26] /= 2.0;
			package[20] = (double)b[31];
		} else {
			first_sample = true;
			package[0] = (double)b[0];
			// eeg
			for (int i = 0; i < 8; i++) {
				package[i + 1] = eeg_scale * BrainFlow_Cast24To32bits(b + 1 + 3 * i);
			}
			// other_channels
			package[21] = (double)b[25];
			package[22] = (double)b[26];
			package[23] = (double)b[27];
			package[24] = (double)b[28];
			package[25] = (double)b[29];
			package[26] = (double)b[30];
		}

		// place processed accel data
		if (b[31] == END_BYTE_STANDARD) {
			if ((b[0] % 2 == 0) && (first_sample)) {
				// need to average accel data
				package[17] += accel_scale * BrainFlow_Cast16To32bits(b + 25);
				package[18] += accel_scale * BrainFlow_Cast16To32bits(b + 27);
				package[19] += accel_scale * BrainFlow_Cast16To32bits(b + 29);
				package[17] /= 2.0f;
				package[18] /= 2.0f;
				package[19] /= 2.0f;
				package[20] = (double)b[31];
			} else {
				first_sample = true;
				package[0] = (double)b[0];
				// accel
				package[17] = accel_scale * BrainFlow_Cast16To32bits(b + 25);
				package[18] = accel_scale * BrainFlow_Cast16To32bits(b + 27);
				package[19] = accel_scale * BrainFlow_Cast16To32bits(b + 29);
			}
		}
		// place processed analog data
		if (b[31] == END_BYTE_ANALOG) {
			if ((b[0] % 2 == 0) && (first_sample)) {
				// need to average analog data
				package[27] += BrainFlow_Cast16To32bits(b + 25);
				package[28] += BrainFlow_Cast16To32bits(b + 27);
				package[29] += BrainFlow_Cast16To32bits(b + 29);
				package[27] /= 2.0f;
				package[28] /= 2.0f;
				package[29] /= 2.0f;
				package[20] = (double)b[31]; // cyton end byte
			} else {
				first_sample = true;
				package[0] = (double)b[0];
				// analog
				package[27] = BrainFlow_Cast16To32bits(b + 25);
				package[28] = BrainFlow_Cast16To32bits(b + 27);
				package[29] = BrainFlow_Cast16To32bits(b + 29);
			}
		}
		// commit package
		if ((b[0] % 2 == 0) && (first_sample)) {
			double timestamp = get_timestamp();
			m_pDataBuf->add_data(timestamp, package);
			m_pStreamer->stream_data(package, 30, timestamp);
		}
	}
}