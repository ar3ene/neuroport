#include "stdafx.h"
#include "MeBoardxjWifiOBxjCyton.h"
#include "MeCustomCast.h"



CMeBoardxjWifiOBxjCyton::CMeBoardxjWifiOBxjCyton()
{
	initDefault();
}

CMeBoardxjWifiOBxjCyton::CMeBoardxjWifiOBxjCyton(struct BrainFlowInputParams params)
	: CMeBoardxjWifiOBxj(22, params, (int)HDWR_WIFI_OPENBCI_CYTON)
{
  	initDefault();

}

CMeBoardxjWifiOBxjCyton::~CMeBoardxjWifiOBxjCyton()
{
}
// load default settings for cyton boards
int CMeBoardxjWifiOBxjCyton::prepare_session()
{
	int res = CMeBoardxjWifiOB::prepare_session();
	if (res != (int)BrainFlowExitCodes::STATUS_OK) {
		return res;
	}
	return config_board("d");
}

void CMeBoardxjWifiOBxjCyton::read_threadOld()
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
	unsigned char b[TRANSACTION_SIZE]; // transaction_size = 6*33
	double accel[3] = { 0. };

	while (m_bKeepAlive) {
		// check start byte
		res = m_pSocketServerTcp2Wifi->recv4AcceptCliient(b, TRANSACTION_SIZE);
		if (res != 6 * 33) {
			continue;
		}
		for (int cur_package = 0;
			 cur_package <  nOpenBciPkg6Transact; cur_package++) {
			int offset = cur_package *  nOpenBciPkgSz33;
			if (b[0 + offset] != OBPKG_END_BYTE_STANDARD) {
				continue;
			}
			unsigned char *bytes = b + 1; // for better consistency between plain cyton and wifi, in
			// plain cyton index is shifted by 1

			if ((bytes[31 + offset] < OBPKG_END_BYTE_STANDARD) || (bytes[31 + offset] > OBPKG_END_BYTE_MAX)) {
				//safe_logger(spdlog::level::warn, "Wrong end byte {}", bytes[31 + offset]);
				continue;
			}

			double package[22] = { 0. };
			// package num
			package[0] = (double)bytes[0 + offset];
			// eeg
			for (int i = 0; i < 8; i++) {
				package[i + 1] = eeg_scale * BrainFlow_Cast24To32bits(bytes + 1 + 3 * i + offset);
			}
			package[12] = (double)bytes[31 + offset]; // end byte
			// place unprocessed bytes for all modes to other_channels
			package[13] = (double)bytes[25 + offset];
			package[14] = (double)bytes[26 + offset];
			package[15] = (double)bytes[27 + offset];
			package[16] = (double)bytes[28 + offset];
			package[17] = (double)bytes[29 + offset];
			package[18] = (double)bytes[30 + offset];
			// place processed bytes for accel
			if (bytes[31 + offset] == OBPKG_END_BYTE_STANDARD) {
				package[9] = accel_scale * BrainFlow_Cast16To32bits(bytes + 25 + offset);
				package[10] = accel_scale * BrainFlow_Cast16To32bits(bytes + 27 + offset);
				package[11] = accel_scale * BrainFlow_Cast16To32bits(bytes + 29 + offset);
			}
			// place processed bytes for analog
			if (bytes[31 + offset] == OBPKG_END_BYTE_ANALOG) {
				package[19] = BrainFlow_Cast16To32bits(bytes + 25 + offset);
				package[20] = BrainFlow_Cast16To32bits(bytes + 27 + offset);
				package[21] = BrainFlow_Cast16To32bits(bytes + 29 + offset);
			}

			double timestamp = get_timestamp();
			m_pDataBuf->add_data(timestamp, package);
			m_pStreamer->stream_data(package, 22, timestamp);
		}
	}
}

void CMeBoardxjWifiOBxjCyton::read_thread()
{

	unsigned __int64 ns = 0;
	CString sData;
	m_sEegDataReading.Empty();
	int res;
	unsigned char b[CYTON_DATAPKG_SIZE];
	double accel[3] = { 0. };
	while (m_bKeepAlive) {
		// check start byte
		res = m_pSocketServerTcp2Wifi->recv4AcceptCliient(b, CYTON_DATAPKG_SIZE);
		if (res != CYTON_DATAPKG_SIZE) {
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

		double package[22] = { 0. };
		// package num
		package[0] = (double)bytes[0];
		// eeg
		for (int i = 0; i < 8; i++) {
			package[i + 1] = eeg_scale * BrainFlow_Cast24To32bits(bytes + 1 + 3 * i);
		}
		package[12] = (double)bytes[31]; // end byte
		// place unprocessed bytes for all modes to other_channels
		package[13] = (double)bytes[25];
		package[14] = (double)bytes[26];
		package[15] = (double)bytes[27];
		package[16] = (double)bytes[28];
		package[17] = (double)bytes[29];
		package[18] = (double)bytes[30];
		// place processed bytes for accel
		if (bytes[31] == END_BYTE_STANDARD) {
			int32_t accel_temp[3] = { 0 };
			accel_temp[0] = BrainFlow_Cast16To32bits(bytes + 25);
			accel_temp[1] = BrainFlow_Cast16To32bits(bytes + 27);
			accel_temp[2] = BrainFlow_Cast16To32bits(bytes + 29);

			if (accel_temp[0] != 0) {
				accel[0] = accel_scale * accel_temp[0];
				accel[1] = accel_scale * accel_temp[1];
				accel[2] = accel_scale * accel_temp[2];
			}

			package[9] = accel[0];
			package[10] = accel[1];
			package[11] = accel[2];
		}
		// place processed bytes for analog
		if (bytes[31] == END_BYTE_ANALOG) {
			package[19] = BrainFlow_Cast16To32bits(bytes + 25);
			package[20] = BrainFlow_Cast16To32bits(bytes + 27);
			package[21] = BrainFlow_Cast16To32bits(bytes + 29);
		}

		double timestamp = get_timestamp();
		if (m_pDataBuf) {
			m_pDataBuf->add_data(timestamp, package);
		}
		if (m_pStreamer) {
			m_pStreamer->stream_data(package, 22, timestamp);
		}
		sData.Format(_T("EEG %I64d: %f %f %f %f %f %f %f %f %f \n"), ns,
			  package[0], package[1], package[2], package[3], package[4], package[5], package[6], package[7], timestamp);
		//m_sEegDataReading += sData;
		if (m_psDataReading) {
			*m_psDataReading = sData;
		}
		ns++;
	}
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


int CMeBoardxjWifiOBxjCyton::initDefault()
{
	m_paramB.ip_address = OPENBCI_WIFI_IPADRES;
	m_paramB.ip_port = 1080;
	m_paramB.ip_protocol = (int)IpProtocolType::TCP;

	resetChnl();

	m_sName = "CytonWifi";
	m_dSmpRate = 1000; //256?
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

	return true;
}


int CMeBoardxjWifiOBxjCyton::makeAcgSns()
{

	//copy from the COM
	cleanGeom();
	for (int i = 0; i < 16; i++) {
		if (!addSns(OPENBCI_DAISY[i].sName, GEOM_EEG_ELTD, true)) return false;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[0] = OPENBCI_DAISY[i].dPosX;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[1] = OPENBCI_DAISY[i].dPosY;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[2] = OPENBCI_DAISY[i].dPosZ;
		m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_nChannelType = OPENBCI_DAISY[i].nChnlType;
		m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->setAcqElcParam(&OPENBCI_DAISY[i]);

		//OPENBCIPARAMV1* pParam = new OPENBCIPARAMV1();
		//if (!pParam) return false;
		//pParam->pAcqChnl = m_chnlGeomAry[m_nChnlCrnt]; //cross-references;
		m_chnlGeomAry[m_nChnlCrnt]->pExData = NULL;// pParam;
		m_chnlGeomAry[m_nChnlCrnt]->nExSize = 0;// sizeof(OPENBCIPARAMV1);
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
