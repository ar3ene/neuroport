#include "stdafx.h"
#include "..\CommonHardwareMesDll\HardWareInfo.h"
#include "MeBoardxjWifiOBxjCytonDaisy.h"
#include "MeCustomCast.h"
//#define START_BYTE 0xA0
//#define END_BYTE_STANDARD 0xC0
//#define END_BYTE_ANALOG 0xC1
//#define END_BYTE_MAX 0xC6

CMeBoardxjWifiOBxjCytonDaisy::CMeBoardxjWifiOBxjCytonDaisy()
{
	initDefault();
}

CMeBoardxjWifiOBxjCytonDaisy::CMeBoardxjWifiOBxjCytonDaisy(struct BrainFlowInputParams params)
	: CMeBoardxjWifiOBxj(30, params, (int)HDWR_WIFI_OPENBCI_DAISY)
{
	initDefault();
}

CMeBoardxjWifiOBxjCytonDaisy::~CMeBoardxjWifiOBxjCytonDaisy()
{
}

// load default settings for cyton boards
int CMeBoardxjWifiOBxjCytonDaisy::prepare_session()
{
	int res = CMeBoardxjWifiOB::prepare_session();
	if (res != (int)BrainFlowExitCodes::STATUS_OK) {
		return res;
	}
	return config_board("d");
}

void CMeBoardxjWifiOBxjCytonDaisy::read_thread_Old()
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
	unsigned char b[TRANSACTION_SIZE];// [OpenBCIWifiShieldBoard::transaction_size];
	while (m_bKeepAlive) {
		res = m_pSocketServerTcp2Wifi->recv4AcceptCliient(b, TRANSACTION_SIZE);// OpenBCIWifiShieldBoard::transaction_size);
		if (res != TRANSACTION_SIZE){//OpenBCIWifiShieldBoard::transaction_size) {
			continue;
		}
		double package[30] = { 0. };
		bool first_sample = false;
		for (int cur_package = 0;
			 cur_package <  nOpenBciPkg6Transact; cur_package++) {
			int offset = cur_package *  nOpenBciPkgSz33;
			if (b[0 + offset] != OBPKG_START_BYTE) {
				break; // drop entire transaction for daisy
			}
			unsigned char *bytes = b + 1; // for better consistency between plain cyton and wifi, in
			// plain cyton index is shifted by 1

			if ((bytes[31 + offset] < OBPKG_END_BYTE_STANDARD) || (bytes[31 + offset] > OBPKG_END_BYTE_MAX)) {
				//safe_logger(spdlog::level::warn, "Wrong end byte {}", bytes[31 + offset]);
				continue;
			}

			// place unprocessed bytes to other_channels for all modes
			if ((bytes[0 + offset] % 2 == 0) && (first_sample)) {
				// eeg
				for (int i = 0; i < 8; i++) {
					package[i + 9] = eeg_scale * BrainFlow_Cast24To32bits(bytes + 1 + 3 * i + offset);
				}
				// need to average other_channels
				package[21] += (double)bytes[25 + offset];
				package[22] += (double)bytes[28 + offset];
				package[23] += (double)bytes[27 + offset];
				package[24] += (double)bytes[28 + offset];
				package[25] += (double)bytes[29 + offset];
				package[26] += (double)bytes[30 + offset];
				package[21] /= 2.0;
				package[22] /= 2.0;
				package[23] /= 2.0;
				package[24] /= 2.0;
				package[25] /= 2.0;
				package[26] /= 2.0;
				package[20] = (double)bytes[31 + offset];
			} else {
				first_sample = true;
				package[0] = (double)bytes[0 + offset];
				// eeg
				for (int i = 0; i < 8; i++) {
					package[i + 1] = eeg_scale * BrainFlow_Cast24To32bits(bytes + 1 + 3 * i + offset);
				}
				// other_channels
				package[21] = (double)bytes[25 + offset];
				package[22] = (double)bytes[26 + offset];
				package[23] = (double)bytes[27 + offset];
				package[24] = (double)bytes[28 + offset];
				package[25] = (double)bytes[29 + offset];
				package[26] = (double)bytes[30 + offset];
			}

			// place processed accel data
			if (bytes[31 + offset] == OBPKG_END_BYTE_STANDARD) {
				if ((bytes[0 + offset] % 2 == 0) && (first_sample)) {
					// need to average accel data
					package[17] += accel_scale * BrainFlow_Cast16To32bits(bytes + 25 + offset);
					package[18] += accel_scale * BrainFlow_Cast16To32bits(bytes + 27 + offset);
					package[19] += accel_scale * BrainFlow_Cast16To32bits(bytes + 29 + offset);
					package[17] /= 2.0f;
					package[18] /= 2.0f;
					package[19] /= 2.0f;
					package[20] = (double)bytes[31 + offset];
				} else {
					first_sample = true;
					package[0] = (double)bytes[0 + offset];
					// accel
					package[17] = accel_scale * BrainFlow_Cast16To32bits(bytes + 25 + offset);
					package[18] = accel_scale * BrainFlow_Cast16To32bits(bytes + 27 + offset);
					package[19] = accel_scale * BrainFlow_Cast16To32bits(bytes + 29 + offset);
				}
			}
			// place processed analog data
			if (bytes[31 + offset] == OBPKG_END_BYTE_ANALOG) {
				if ((bytes[0 + offset] % 2 == 0) && (first_sample)) {
					// need to average analog data
					package[27] += BrainFlow_Cast16To32bits(bytes + 25 + offset);
					package[28] += BrainFlow_Cast16To32bits(bytes + 27 + offset);
					package[29] += BrainFlow_Cast16To32bits(bytes + 29 + offset);
					package[27] /= 2.0f;
					package[28] /= 2.0f;
					package[29] /= 2.0f;
					package[20] = (double)bytes[31 + offset]; // cyton end byte
				} else {
					first_sample = true;
					package[0] = (double)bytes[0 + offset];
					// analog
					package[27] = BrainFlow_Cast16To32bits(bytes + 25 + offset);
					package[28] = BrainFlow_Cast16To32bits(bytes + 27 + offset);
					package[29] = BrainFlow_Cast16To32bits(bytes + 29 + offset);
				}
			}
			// commit package
			if ((bytes[0 + offset] % 2 == 0) && (first_sample)) {
				double timestamp = get_timestamp();
				m_pDataBuf->add_data(timestamp, package);
				m_pStreamer->stream_data(package, 30, timestamp);
			}
		}
	}
}

void CMeBoardxjWifiOBxjCytonDaisy::read_thread()
{

	int res;
	unsigned char b[CYTON_DATAPKG_SIZE];
	double package[30] = { 0. };
	bool first_sample = true;
	double accel[3] = { 0. };
	unsigned char last_sample_id = 0;
	while (m_bKeepAlive) {
		res = m_pSocketServerTcp2Wifi->recv4AcceptCliient(b, CYTON_DATAPKG_SIZE);// OpenBCIWifiShieldBoard::nOpenBciPkgSz33
		if (res != CYTON_DATAPKG_SIZE){
			if (res < 0) {
				//safe_logger(spdlog::level::warn, "WSAGetLastError is {}", WSAGetLastError());
 			}
 			continue;
		}

		if (b[0] != OBPKG_START_BYTE) {
			continue;
		}
		unsigned char *bytes = b + 1; // for better consistency between plain cyton and wifi, in
		// plain cyton index is shifted by 1

		if ((bytes[31] < END_BYTE_STANDARD) || (bytes[31] > END_BYTE_MAX)) {
			//safe_logger(spdlog::level::warn, "Wrong end byte {}", bytes[31]);
			continue;
		}


		// For Cyton Daisy Wifi, sample IDs are repeated twice
		// (0, 0, 1, 1, 2, 2, 3, 3, ...) so when the sample id
		// changes, that's how we know it's the first sample
		if (last_sample_id != bytes[0]) {
			first_sample = true;
		}
		last_sample_id = bytes[0];

		// place unprocessed bytes to other_channels for all modes
		if (first_sample) {
			package[0] = (double)bytes[0];
			// eeg
			for (int i = 0; i < 8; i++) {
				package[i + 1] = eeg_scale * BrainFlow_Cast24To32bits(bytes + 1 + 3 * i);
			}
			// other_channels
			package[21] = (double)bytes[25];
			package[22] = (double)bytes[26];
			package[23] = (double)bytes[27];
			package[24] = (double)bytes[28];
			package[25] = (double)bytes[29];
			package[26] = (double)bytes[30];
		} else {
			// eeg
			for (int i = 0; i < 8; i++) {
				package[i + 9] = eeg_scale * BrainFlow_Cast24To32bits(bytes + 1 + 3 * i);
			}
			// need to average other_channels
			package[21] += (double)bytes[25];
			package[22] += (double)bytes[28];
			package[23] += (double)bytes[27];
			package[24] += (double)bytes[28];
			package[25] += (double)bytes[29];
			package[26] += (double)bytes[30];
			package[21] /= 2.0;
			package[22] /= 2.0;
			package[23] /= 2.0;
			package[24] /= 2.0;
			package[25] /= 2.0;
			package[26] /= 2.0;
			package[20] = (double)bytes[31];
		}

		// place processed accel data
		if (bytes[31] == END_BYTE_STANDARD) {
			int32_t accel_temp[3] = { 0 };
			accel_temp[0] = BrainFlow_Cast16To32bits(bytes + 25);
			accel_temp[1] = BrainFlow_Cast16To32bits(bytes + 27);
			accel_temp[2] = BrainFlow_Cast16To32bits(bytes + 29);

			if (first_sample) {
				package[0] = (double)bytes[0];

				// accel
				if (accel_temp[0] != 0) {
					accel[0] = accel_scale * accel_temp[0];
					accel[1] = accel_scale * accel_temp[1];
					accel[2] = accel_scale * accel_temp[2];
				}
			} else {
				// need to average accel data
				if (accel_temp[0] != 0) {
					accel[0] += accel_scale * accel_temp[0];
					accel[1] += accel_scale * accel_temp[1];
					accel[2] += accel_scale * accel_temp[2];

					accel[0] /= 2.f;
					accel[1] /= 2.f;
					accel[2] /= 2.f;
				}

				package[20] = (double)bytes[31];
			}

			package[17] = accel[0];
			package[18] = accel[1];
			package[19] = accel[2];
		}
		// place processed analog data
		if (bytes[31] == END_BYTE_ANALOG) {
			if (first_sample) {
				package[0] = (double)bytes[0];
				// analog
				package[27] = BrainFlow_Cast16To32bits(bytes + 25);
				package[28] = BrainFlow_Cast16To32bits(bytes + 27);
				package[29] = BrainFlow_Cast16To32bits(bytes + 29);
			} else {
				// need to average analog data
				package[27] += BrainFlow_Cast16To32bits(bytes + 25);
				package[28] += BrainFlow_Cast16To32bits(bytes + 27);
				package[29] += BrainFlow_Cast16To32bits(bytes + 29);
				package[27] /= 2.0f;
				package[28] /= 2.0f;
				package[29] /= 2.0f;
				package[20] = (double)bytes[31]; // cyton end byte
			}
		}
		// commit package
		if (!first_sample) {
			double timestamp = get_timestamp();
			m_pDataBuf->add_data(timestamp, package);
			m_pStreamer->stream_data(package, 30, timestamp);
		}

		first_sample = false;
	}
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
}


int CMeBoardxjWifiOBxjCytonDaisy::initDefault()
{
	m_paramB.ip_address = OPENBCI_WIFI_IPADRES;
	m_paramB.ip_port = 1080;
	m_paramB.ip_protocol = (int)IpProtocolType::TCP;

	m_sName = "CytonDaisyWifi";
	m_dSmpRate = 1000; //256?
	m_nChnlNumPkg = 0;

	m_nNumRows = 31;
	m_vChnlName.assign({ "Fp1", "Fp2", "C3", "C4", "P7", "P8", "O1", "O2", "F7", "F8", "F3", "F4", "T7", "T8", "P3", "P4" });
	//m_vChnlBattery.push_back(29);
	m_vChnlTimeStmp.assign({ 30 });
	for (int c = 0; c < 16; c++) {
		m_vChnlEeg.push_back(1 + c);
		m_vChnlEmg.push_back(1 + c);
		m_vChnlEcg.push_back(1 + c);
		m_vChnlEog.push_back(1 + c);

	}
	m_vChnlAcc.assign({ 17, 18, 19 });
	m_vChnlAnlg.assign({ 27, 28, 29 });
	m_vChnlOther.assign({ 20, 21, 22, 23, 24, 25, 26 });

	return true;
}


int CMeBoardxjWifiOBxjCytonDaisy::makeAcgSns()
{

	cleanGeom();
	for (int i = 0; i < 8; i++) {
		addSns(OPENBCI_CYTON[i].sName, GEOM_EEG_ELTD, true);
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[0] = OPENBCI_CYTON[i].dPosX;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[1] = OPENBCI_CYTON[i].dPosY;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[2] = OPENBCI_CYTON[i].dPosZ;
		m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_nChannelType = OPENBCI_CYTON[i].nChnlType;
		m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->setAcqElcParam(&OPENBCI_CYTON[i]);

		m_chnlGeomAry[m_nChnlCrnt]->pExData = NULL;
 		m_chnlGeomAry[m_nChnlCrnt]->nExSize = 0;
		m_chnlGeomAry[m_nChnlCrnt]->nExType = ACQ_DRIVER_OPENBCIWIFI;

		(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);
	}

	//accelerator;
	addSns(CString("AccLft"), GEOM_SNS_ACC, true);
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nAccDir = ACCLT_DIR_LEFT;
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nChnltype = CHNL_TYPE_ACCELERAT + ACCLT_DIR_LEFT;
	(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);

	addSns(CString("AccUp"), GEOM_SNS_ACC, true);
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nAccDir = ACCLT_DIR_UP;
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nChnltype = CHNL_TYPE_ACCELERAT + ACCLT_DIR_UP;
	(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);

	addSns(CString("AccfWD"), GEOM_SNS_ACC, true);
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nAccDir = ACCLT_DIR_FORWARD;
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nChnltype = CHNL_TYPE_ACCELERAT + ACCLT_DIR_FORWARD;
	(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);

	return true;

}
