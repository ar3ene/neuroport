#include "stdafx.h"
#include "FaceBoardShim06Record.h"
#include "MeCustomCast.h"

CFaceBoardShim06Record::CFaceBoardShim06Record()
{
}


CFaceBoardShim06Record::~CFaceBoardShim06Record()
{
}


int CFaceBoardShim06Record::s0ReadCytonOld()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqInputPt = 0;
	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;
	m_pMDTrial->m_uAcqRepeat = 0;

	m_bStopReadData = false;

	//m_nBufPos4Read = 0;
	//m_nBufPos4Parse = 0;
	//m_nParsPkg2Chnl = 0;

	//clear buffers before sending / receiving the very first command
	assert(m_pWifiCyton);
	//assert((m_pWifiCyton->m_pSocketServerTcp2Wifi) && (m_pWifiCyton->m_bInitialized));
	//if (!m_pWifiCyton->m_pSocketServerTcp2Wifi) return false;// clear();
	if (!m_pWifiCyton->m_bInitialized) return false;
	m_pWifiCyton->start_streamAcq();
   
	m_pWifiCyton->m_bKeepAlive = true;
	m_bStopReadData = false;

	int res;
	unsigned char b[TRANSACTION_SIZE]; // transaction_size = 6*33
	double accel[3] = { 0. };

	while ((m_pWifiCyton->m_bKeepAlive) && (!m_bStopReadData)) {
		// check start byte
		res = m_pWifiCyton->recvData(b, TRANSACTION_SIZE);// m_pSocketServerTcp2Wifi->recv4AcceptCliient(b, TRANSACTION_SIZE);
		if (TRANSACTION_SIZE  != res) {//		6 * 33
			if (SOCKET_ERROR == res  ) {
				TRACE("s0ReadCyton WSAGetLastError is %d \n", WSAGetLastError());
			} else if (0 == res) {
				TRACE("s0ReadCyton socket closing? %d \n", WSAGetLastError());
			} else {
				TRACE("s0ReadCyton receive: %d \n", res);
			}
			continue;
		}


		for (int cur_package = 0;  cur_package <  nOpenBciPkg6Transact; cur_package++) {

			int offset = cur_package *  nOpenBciPkgSz33;
			if (b[0 + offset] != OBPKG_START_BYTE) {
				TRACE("Wrong head byte %c \n", b[0 + offset]);
				continue;
			}
			unsigned char *bytes = b + 1; // for better consistency between plain cyton and wifi, in plain cyton index is shifted by 1

			if ((bytes[31 + offset] < END_BYTE_STANDARD) || (bytes[31 + offset] > END_BYTE_MAX)) {
				TRACE("Wrong end byte %c \n", bytes[31 + offset]);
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

			//keep in my data
			__int64 nDp = m_pMDTrial->m_nAcqInputPt;
 			for (int ch  = 0; ch < 12; ch++) { //place 8 eeg + 3 accelarity
				ppChl[ch]->addData1(nDp, package[ch]);
			}
			m_pMDTrial->m_nAcqInputPt++;
 			if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
				m_pMDTrial->m_nAcqInputPt = 0;
				m_pMDTrial->m_uAcqRepeat++;
				TRACE("Acq:%I64d \n", m_pMDTrial->m_uAcqRepeat);
			}

		}
	}
	m_pWifiCyton->stop_streamAcq();


	return true;
			/*
			m_pDataBuf->add_data(timestamp, package);
			m_pStreamer->stream_data(package, 22, timestamp);
			*/

	//if (!m_pCom2openBci->clearBufWrite()) {
	//	TRACE("Clean write buffer error:%d \n", GetLastError());
	//}

	//if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
	//	m_pCom2openBci->traceComErr();
	//	//return false;
	//}
	//amPostMessage(WMU_MEACQ_END,0,0);

}

int CFaceBoardShim06Record::s0ReadCytonOld2()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqInputPt = 0;
	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;
	m_pMDTrial->m_uAcqRepeat = 0;

	m_bStopReadData = false;

	//m_nBufPos4Read = 0;
	//m_nBufPos4Parse = 0;
	//m_nParsPkg2Chnl = 0;

	//clear buffers before sending / receiving the very first command
	assert(m_pWifiCyton);
	//assert((m_pWifiCyton->m_pSocketServerTcp2Wifi) && (m_pWifiCyton->m_bInitialized));
	//if (!m_pWifiCyton->m_pSocketServerTcp2Wifi) return false;// clear();
	if (!m_pWifiCyton->m_bInitialized) return false;
   
	m_pWifiCyton->m_bKeepAlive = true;
	m_bStopReadData = false;
	//CMeSocketServerTcp* pSsTcp = m_pWifiCyton->m_pSocketServerTcp2Wifi;
	int res=0;
	unsigned char b[TRANSACTION_SIZE] = { 0 }; // transaction_size = 6*33
	double accel[3] = { 0. };

	m_pWifiCyton->start_streamAcq();
	while ((m_pWifiCyton->m_bKeepAlive) && (!m_bStopReadData)) {
		// check start byte
		res = m_pWifiCyton->recvData(b, TRANSACTION_SIZE);// pSsTcp->recv4AcceptCliient(b, TRANSACTION_SIZE);
		if (TRANSACTION_SIZE != res) {//		6 * 33
			if (res < 0) {
				TRACE("s0ReadCyton Recv WSAGetLastError is %d \n", WSAGetLastError());
			}
			continue;
		}
		if (b[0] != OBPKG_START_BYTE) {
			continue;
		}
		unsigned char *bytes = b + 1; // for better consistency between plain cyton and wifi, in
		// plain cyton index is shifted by 1

		if ((bytes[31] < END_BYTE_STANDARD) || (bytes[31] > END_BYTE_MAX)) {
			TRACE("s0ReadCyton Wrong end byte %d \n", bytes[31]);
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

		//keep in my data
		__int64 nDp = m_pMDTrial->m_nAcqInputPt;
		for (int ch = 0; ch < 12; ch++) { //place 8 eeg + 3 accelarity
			ppChl[ch]->addData1(nDp, package[ch]);
		}
		m_pMDTrial->m_nAcqInputPt++;
		if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
			m_pMDTrial->m_nAcqInputPt = 0;
			m_pMDTrial->m_uAcqRepeat++;
			TRACE("Acq:%I64d \n", m_pMDTrial->m_nAcqInputPt);
		}

	}
	m_pWifiCyton->stop_streamAcq();


	return true;
			/*
			m_pDataBuf->add_data(timestamp, package);
			m_pStreamer->stream_data(package, 22, timestamp);
			*/

	//if (!m_pCom2openBci->clearBufWrite()) {
	//	TRACE("Clean write buffer error:%d \n", GetLastError());
	//}

	//if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
	//	m_pCom2openBci->traceComErr();
	//	//return false;
	//}
	//amPostMessage(WMU_MEACQ_END,0,0);

}

int CFaceBoardShim06Record::s0ReadCytonOld3()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqInputPt = 0;
	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;
	m_pMDTrial->m_uAcqRepeat = 0;

	m_bStopReadData = false;

	//m_nBufPos4Read = 0;
	//m_nBufPos4Parse = 0;
	//m_nParsPkg2Chnl = 0;

	//clear buffers before sending / receiving the very first command
	assert(m_pWifiCyton);
	//assert((m_pWifiCyton->m_pSocketServerTcp2Wifi) && (m_pWifiCyton->m_bInitialized));
	//if (!m_pWifiCyton->m_pSocketServerTcp2Wifi) return false;// clear();
	if (!m_pWifiCyton->m_bInitialized) return false;
	//should we do this;
//	m_pWifiCyton->shutdownSend();
	m_pWifiCyton->start_streamAcq();
   
	m_pWifiCyton->m_bKeepAlive = true;
	m_bStopReadData = false;

	int res=0;
	unsigned char buf[TRANSACTION_SIZE] = { 0 }, *p=NULL; // transaction_size = 6*33CYTON_DATAPKG_SIZE
	double accel[3] = { 0. };

	while ((m_pWifiCyton->m_bKeepAlive) && (!m_bStopReadData)) {
		// check start byte
		res = m_pWifiCyton->recvData(buf, TRANSACTION_SIZE);// pSsTcp->recv4AcceptCliient(b, TRANSACTION_SIZE); //recvfrom?
		if (res <= 0){//TRANSACTION_SIZE != res) {//		6 * 33
			if (SOCKET_ERROR == res) {
				TRACE("s0ReadCyton WSAGetLastError is %d \n", WSAGetLastError());
			} else if (0 == res) {
				TRACE("s0ReadCyton socket closing? %d \n", WSAGetLastError());
			} else {
				TRACE("s0ReadCyton receive: %d \n", res);
			}
			continue;
		}

		for (int nPkg = 0; nPkg < res;) {
			p = buf + nPkg;
			if (p[0] != OBPKG_START_BYTE) {
				TRACE("s0ReadCyton wrong header \n");
				nPkg++;
				continue;
			}
			unsigned char *bytes = p + 1; // for better consistency between plain cyton and wifi, in
			// plain cyton index is shifted by 1

			if ((bytes[31] < END_BYTE_STANDARD) || (bytes[31] > END_BYTE_MAX)) {
				TRACE("s0ReadCyton Wrong end byte %d \n", bytes[31]);
				nPkg++;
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

			//keep in my data
			__int64 nDp = m_pMDTrial->m_nAcqInputPt;
			for (int ch = 0; ch < 12; ch++) { //place 8 eeg + 3 accelarity
				ppChl[ch]->addData1(nDp, package[ch]);
			}
			m_pMDTrial->m_nAcqInputPt++;
			if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
				m_pMDTrial->m_nAcqInputPt = 0;
				m_pMDTrial->m_uAcqRepeat++;
				TRACE("Acq:%I64d \n", m_pMDTrial->m_nAcqInputPt);
			}

			//jump 
			nPkg += nOpenBciPkgSz33;
		}

	}
	m_pWifiCyton->stop_streamAcq();


	return true;
			/*
			m_pDataBuf->add_data(timestamp, package);
			m_pStreamer->stream_data(package, 22, timestamp);
			*/

	//if (!m_pCom2openBci->clearBufWrite()) {
	//	TRACE("Clean write buffer error:%d \n", GetLastError());
	//}

	//if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
	//	m_pCom2openBci->traceComErr();
	//	//return false;
	//}
	//amPostMessage(WMU_MEACQ_END,0,0);

}

int CFaceBoardShim06Record::s0ReadCyton()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqInputPt = 0;
	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;
	m_pMDTrial->m_uAcqRepeat = 0;

	m_bStopReadData = false;

	//m_nBufPos4Read = 0;
	//m_nBufPos4Parse = 0;
	//m_nParsPkg2Chnl = 0;

	//clear buffers before sending / receiving the very first command
	assert(m_pWifiCyton);
	//assert((m_pWifiCyton->m_pSocketServerTcp2Wifi) && (m_pWifiCyton->m_bInitialized));
	//if (!m_pWifiCyton->m_pSocketServerTcp2Wifi) return false;// clear();
	if (!m_pWifiCyton->m_bInitialized) return false;
	//should we do this;
//	m_pWifiCyton->shutdownSend();
	m_pWifiCyton->start_streamAcq();
   
	m_pWifiCyton->m_bKeepAlive = true;
	m_bStopReadData = false;

	DWORD m_nBufPos4Read = 0, m_nBufPos4Parse=0;
	int res=0;
	unsigned char ucBufT[READBUFSZ_WIFISHIELD] = { 0 }, *p = NULL; // transaction_size = 6*33CYTON_DATAPKG_SIZE
	double accel[3] = { 0. };

	while ((m_pWifiCyton->m_bKeepAlive) && (!m_bStopReadData)) {
		//1. check and read data;
		int nExpect = TRANSACTION_SIZE;
		if ((m_nBufPos4Read + nExpect) >= READBUFSZ_WIFISHIELD) {//assumed to have a large buffer, which is much bigger than each read size;
			int residue = m_nBufPos4Read - m_nBufPos4Parse; ASSERT(residue <= OPENBCI_DATAPKGSZ_33BYTES);
			for (int i = 0; i < residue; i++) { //take care of the corner;
				ucBufT[i] = ucBufT[m_nBufPos4Parse + i];
			}
			m_nBufPos4Parse = m_nBufPos4Read = residue;
			TRACE("repeat buffer \n");
		}
		unsigned char* buf = ucBufT + m_nBufPos4Read;

		// check start byte
		res = m_pWifiCyton->recvData(buf, TRANSACTION_SIZE);// pSsTcp->recv4AcceptCliient(b, TRANSACTION_SIZE); //recvfrom?
		if (res <= 0){//TRANSACTION_SIZE != res) {//		6 * 33
			if (SOCKET_ERROR == res) {
				TRACE("s0ReadCyton WSAGetLastError is %d \n", WSAGetLastError());
			} else if (0 == res) {
				TRACE("s0ReadCyton socket closing? %d \n", WSAGetLastError());
			} else {
				TRACE("s0ReadCyton receive: %d \n", res);
			}
			continue;
		}

		m_nBufPos4Read += res;
		int nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
		p = ucBufT + m_nBufPos4Parse;

		while (nWait4ParseSz >= OPENBCI_DATAPKGSZ_33BYTES) { //at least one package size (>= 33);

			//p = buf + nPkg;
			if (p[0] != OBPKG_START_BYTE) {
				TRACE("s0ReadCyton wrong header %d \n", p[0]);
				m_nBufPos4Parse++;
				nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
				p = ucBufT + m_nBufPos4Parse;
				continue;
			}


			if ((p[32] < END_BYTE_STANDARD) || (p[32] > END_BYTE_MAX)) {
				TRACE("s0ReadCyton Wrong end byte %d \n", p[32]);
				m_nBufPos4Parse++;
				nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
				p = ucBufT + m_nBufPos4Parse;
				continue;
			}

			// plain cyton index is shifted by 1
			unsigned char *bytes = p + 1; // for better consistency between plain cyton and wifi, in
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

			//keep in my data
			__int64 nDp = m_pMDTrial->m_nAcqInputPt;
			for (int ch = 0; ch < 12; ch++) { //place 8 eeg + 3 accelarity
				ppChl[ch]->addData1(nDp, package[ch]);
			}
			m_pMDTrial->m_nAcqInputPt++;
			if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
				m_pMDTrial->m_nAcqInputPt = 0;
				m_pMDTrial->m_uAcqRepeat++;
				TRACE("Acq:%I64d \n", m_pMDTrial->m_nAcqInputPt);
			}

			//jump 
			//move the pointer forward;
			m_nBufPos4Parse += nOpenBciPkgSz33;// OPENBCI_DATAPKGSZ_33BYTES;
			nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
			p = ucBufT + m_nBufPos4Parse;
 		}

	}
	m_pWifiCyton->stop_streamAcq();


	return true;
			/*
			m_pDataBuf->add_data(timestamp, package);
			m_pStreamer->stream_data(package, 22, timestamp);
			*/

	//if (!m_pCom2openBci->clearBufWrite()) {
	//	TRACE("Clean write buffer error:%d \n", GetLastError());
	//}

	//if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
	//	m_pCom2openBci->traceComErr();
	//	//return false;
	//}
	//amPostMessage(WMU_MEACQ_END,0,0);

}


int CFaceBoardShim06Record::s0ReadDaisy()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqInputPt = 0;
	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;
	m_pMDTrial->m_uAcqRepeat = 0;

	assert(m_pWifiCytonDaisy);
	//assert((m_pWifiCytonDaisy->m_pSocketServerTcp2Wifi) && (m_pWifiCytonDaisy->m_bInitialized));
	//if (!m_pWifiCytonDaisy->m_pSocketServerTcp2Wifi) return false;// clear();
	if (!m_pWifiCytonDaisy->m_bInitialized) return false;
	m_pWifiCyton->start_streamAcq();

	m_pWifiCyton->m_bKeepAlive = true;
	m_bStopReadData = false;

	int res;
	unsigned char b[CYTON_DATAPKG_SIZE];
	double package[30] = { 0. };
	bool first_sample = true;
	double accel[3] = { 0. };
	unsigned char last_sample_id = 0;
	while ((m_pWifiCytonDaisy->m_bKeepAlive) && (m_bStopReadData)) {
		res = m_pWifiCytonDaisy->recvData(b, CYTON_DATAPKG_SIZE);// m_pSocketServerTcp2Wifi->recv4AcceptCliient(b, CYTON_DATAPKG_SIZE);// OpenBCIWifiShieldBoard::nOpenBciPkgSz33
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

		if ((bytes[31] < OBPKG_END_BYTE_STANDARD) || (bytes[31] > OBPKG_END_BYTE_MAX)) {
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
		if (bytes[31] == OBPKG_END_BYTE_STANDARD) {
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
		if (bytes[31] == OBPKG_END_BYTE_ANALOG) {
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
			//keep in my data
			__int64 nDp = m_pMDTrial->m_nAcqInputPt;
			for (int ch = 0; ch < 19; ch++) { //place 16 eeg + 3 accelarity
				ppChl[ch]->addData1(nDp, package[ch]);
			}
			m_pMDTrial->m_nAcqInputPt++;
			if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
				m_pMDTrial->m_nAcqInputPt = 0;
				m_pMDTrial->m_uAcqRepeat++;
			}
			//m_pDataBuf->add_data(timestamp, package);
			//m_pStreamer->stream_data(package, 30, timestamp);
		}

		first_sample = false;
	}
	m_pWifiCyton->stop_streamAcq();

	return true;

}


int CFaceBoardShim06Record::s0ReadStream()
{
	switch (m_nBoardID) {
		case HDWR_WIFI_OPENBCI_CYTON:
			return s0ReadCyton();
			break;
		case HDWR_WIFI_OPENBCI_DAISY:
			return s0ReadDaisy();
			break;
		default:
			assert(false);
			return false;
	}

	return false;
}
