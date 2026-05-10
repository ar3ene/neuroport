#include "stdafx.h"
#include "MeBoard04SerialCyton.h"
#include "MeCustomCast.h"

#define START_BYTE 0xA0
#define END_BYTE_STANDARD 0xC0
#define END_BYTE_ANALOG 0xC1
#define END_BYTE_MAX 0xC6


CMeBoardxjSerialOBxjCyton::CMeBoardxjSerialOBxjCyton()
{
}
CMeBoardxjSerialOBxjCyton::CMeBoardxjSerialOBxjCyton(struct BrainFlowInputParams params)
	: CMeBoardxjSerialOBxj(22, params, HDWR_COM_OPENBCI_CYTON) //(int)CYTON_BOARD)
{
	m_sName = "Cyton";
	m_dSmpRate = 250; //256?
	m_nChnlNumPkg = 0;

	m_nNumRows = 23;
	m_vChnlName.assign({ "Fp1", "Fp2", "C3", "C4", "P7", "P8", "O1", "O2" });
	m_vChnlBattery.push_back(29);
	m_vChnlTimeStmp.assign({ 22 });
	for (int c = 0; c < 8; c++) {
		m_vChnlEeg.push_back(1 + c);
		m_vChnlEmg.push_back(1 + c);
		m_vChnlEcg.push_back(1 + c);
		m_vChnlEog.push_back(1 + c);

	}
	m_vChnlAcc.assign({ 9, 10, 11 });
	m_vChnlAnlg.assign({ 19, 20, 21 });
	m_vChnlOther.assign({ 12, 13, 14, 15, 16, 17, 18 });



}

CMeBoardxjSerialOBxjCyton::~CMeBoardxjSerialOBxjCyton()
{
}

void CMeBoardxjSerialOBxjCyton::read_thread()
{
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

		double package[22] = { 0. };
		// package num
		package[0] = (double)b[0];
		// eeg
		for (int i = 0; i < 8; i++) {
			package[i + 1] = eeg_scale * BrainFlow_Cast24To32bits(b + 1 + 3 * i);
		}
		// end byte
		package[12] = (double)b[31];
		// place unprocessed bytes for all modes to other_channels
		package[13] = (double)b[25];
		package[14] = (double)b[26];
		package[15] = (double)b[27];
		package[16] = (double)b[28];
		package[17] = (double)b[29];
		package[18] = (double)b[30];
		// place processed bytes for accel
		if (b[31] == END_BYTE_STANDARD) {
			package[9] = accel_scale * BrainFlow_Cast16To32bits(b + 25);
			package[10] = accel_scale * BrainFlow_Cast16To32bits(b + 27);
			package[11] = accel_scale * BrainFlow_Cast16To32bits(b + 29);
		}
		// place processed bytes for analog
		if (b[31] == END_BYTE_ANALOG) {
			package[19] = BrainFlow_Cast16To32bits(b + 25);
			package[20] = BrainFlow_Cast16To32bits(b + 27);
			package[21] = BrainFlow_Cast16To32bits(b + 29);
		}

		double timestamp = get_timestamp();
		m_pDataBuf->add_data(timestamp, package);
		m_pStreamer->stream_data(package, 22, timestamp);
	}
}