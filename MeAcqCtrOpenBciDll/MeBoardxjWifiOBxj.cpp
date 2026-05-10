#include "stdafx.h"
#include "MeBoardxjWifiOBxj.h"

int setCtrExgSnsParmWifi(CMeAcqTrialxj* pMDTrial) // ESensorDirection direction)
{
	if (!pMDTrial) return false;
	CMeAcgChannelxj** ppC = pMDTrial->getAllChannelPt();
	int nTc = pMDTrial->getTotalChannel();
	for (int c = 0; c < nTc; c++) {
		//setSensorParam(ppC[c]);// AddSensor(ppC[c]);
		if (ppC[c]->isEEGChannel()) {
			;// m_aEegChnl.Add(sensor);// add sensors to our lists
		} else if (ppC[c]->isAcceleratChnl()) {
			//sensor->m_dAcqSampleRate = m_dSamplingRate;
			ppC[c]->m_dMinPhysical = -2000.0;// GetChannel()->SetMinValue(-2000.0);
			ppC[c]->m_dMaxPhysical = 1996.1;//GetChannel()->SetMaxValue(1996.1);
			ppC[c]->m_sUnit = "mm/s^2";//GetChannel()->SetUnit("mm/s^2");

		} else {
			//has nothing to set currently
			;
		}
	}


	return true;
}

CMeBoardxjWifiOBxj::CMeBoardxjWifiOBxj()
{
}

CMeBoardxjWifiOBxj::CMeBoardxjWifiOBxj(int num_channels, struct BrainFlowInputParams params, int board_id)
	:CMeBoardxjWifiOB(num_channels,params,board_id)
{
}

CMeBoardxjWifiOBxj::~CMeBoardxjWifiOBxj()
{
}


int CMeBoardxjWifiOBxj::acgSns2chnl(CMeAcqDataxj*  pMegData, int nTrial, __int64 nSample, BOOL bRecordTrial)
{
	assert(pMegData);

	//1.check  sensors
	if (m_chnlGeomAry.Size() <= 0) {
		AfxMessageBox(_T("Initialize hardware sensors first!?"));
		return false;
	}


	//2. check channel;
	if (!pMegData) return false;
	if (0 < pMegData->getTotalMEGChannel(false, false)) {
		if (IDNO == AfxMessageBox(_T("Exist channels will be deleted?!"), MB_YESNO)) {
			return false;
		}
	}

	CMEGRecordInfoxj* pRcd = pMegData->getMEGRecordInfoxj(); ASSERT(pRcd);
	pRcd->m_dSampleRate = pRcd->m_dBkSamplRate = m_dSamplingRate;
	if (nTrial <= 0) {
		nTrial = pRcd->m_nTrials;
	}
	if (nSample <= 0) {
		nSample = pRcd->m_nSamples;
	}

	if (bRecordTrial) {
		CString sDir = pMegData->m_sDirectory, sName = pMegData->m_sFileName;

		//record trials;
		if (!pMegData->acqInitDataTrlChnlGeom4Record(sDir, sName, nTrial, nSample, &m_chnlGeomAry, setCtrExgSnsParmWifi)) {
			return false;
		}

		//CMeAcqTrialxj* pMDTrial = pMegData->m_pTrialMonit;// getTrialxj(0);
		//if (pMDTrial) {
		//	CMeAcgChannelxj** ppC = pMDTrial->getAllChannelPt();
		//	int nTc = pMDTrial->getTotalChannel();
		//	for (int c = 0; c < nTc; c++) {
		//		setSensorParam(ppC[c]);// AddSensor(ppC[c]);
		//	}
		//}
	} else {
		//monitor trial;
		if (!pMegData->acqInitDataTrlChnlGeom4Monit(1, nSample, &m_chnlGeomAry, setCtrExgSnsParmWifi)) {
			return false;
		}

		//CMeAcqTrialxj* pMDTrial = pMegData->m_pTrialMonit;// getTrialxj(0);
		//if (pMDTrial) {
		//	CMeAcgChannelxj** ppC = pMDTrial->getAllChannelPt();
		//	int nTc = pMDTrial->getTotalChannel();
		//	for (int c = 0; c < nTc; c++) {
		//		setSensorParam(ppC[c]);// AddSensor(ppC[c]);
		//	}
		//}
	}



	return true;
}


int CMeBoardxjWifiOBxj::shutdownSend()
{
	switch (m_nStreamAcqType) {
		case ACQ_STREAMSOCK_TYPE_STD:
 			if (m_pSocketServerTcp2Wifi) {
				return m_pSocketServerTcp2Wifi->shutDownSend();
			}			
			break;
		case ACQ_STREAMSOCK_TYPE_PRO:
			if (m_pSocketServerTcp2Wifi) {
				return m_pSocketServerTcp2Wifi->shutDownSend();
			}
			break;
		case ACQ_STREAMSOCK_TYPE_TCPC:
			if (m_pSocketClientTcp2Wifi) {
				return m_pSocketClientTcp2Wifi->shutdownSend();
			}
			break;
		case ACQ_STREAMSOCK_TYPE_TCPS:
			if (m_pSocketServerTcp2Wifi) {
				return m_pSocketServerTcp2Wifi->shutDownSend();
			}
			break;
		case  ACQ_STREAMSOCK_TYPE_UDTC:
			if (m_pSocketClientUdp2Wifi) {
				return m_pSocketClientUdp2Wifi->shutdownSend();
			}
			break;
		case  ACQ_STREAMSOCK_TYPE_UDTS:
			if (m_pSocketServerUdp2Wifi) {
				return m_pSocketServerUdp2Wifi->shutDownSend();
			}
			break;
		default:
			ASSERT(false);
			break;
	}

 
	return true;
}


int CMeBoardxjWifiOBxj::recvData(void* pData, int nSize)
{
	// check start byte
	int res = 0;
	switch (m_nStreamAcqType) {
		case ACQ_STREAMSOCK_TYPE_STD:
			ASSERT(m_pSocketServerTcp2Wifi);
			return  m_pSocketServerTcp2Wifi->recv4AcceptCliient(pData, nSize);
			break;
		case ACQ_STREAMSOCK_TYPE_PRO:
			ASSERT(m_pSocketServerTcp2Wifi);
			return  m_pSocketServerTcp2Wifi->recv4AcceptCliient(pData, nSize);
			break;
		case ACQ_STREAMSOCK_TYPE_TCPC:
			ASSERT(m_pSocketClientTcp2Wifi);
			return  m_pSocketClientTcp2Wifi->recv(pData, nSize);
			break;
		case ACQ_STREAMSOCK_TYPE_TCPS:
			ASSERT(m_pSocketServerTcp2Wifi2);
			return  m_pSocketServerTcp2Wifi2->acq2Recv((char* )pData, nSize);
			break;
		case  ACQ_STREAMSOCK_TYPE_UDTC:
			ASSERT(m_pSocketClientUdp2Wifi);
			return  m_pSocketClientUdp2Wifi->recv4devc(pData, nSize);
			break;
		case  ACQ_STREAMSOCK_TYPE_UDTS:
			ASSERT(m_pSocketServerUdp2Wifi);
			return  m_pSocketServerUdp2Wifi->recvFromClient((char*)pData, nSize);
			break;
		default:
			ASSERT(false);
			break;
	}

	return -1;
}


int CMeBoardxjWifiOBxj::isPrepared()
{
	// check start byte
	int res = 0;
	switch (m_nStreamAcqType) {
		case ACQ_STREAMSOCK_TYPE_STD:
			if(!m_pSocketServerTcp2Wifi) return false;
			if (!m_pSocketServerTcp2Wifi->isReady4Stream()) return false;
			break;
		case ACQ_STREAMSOCK_TYPE_PRO:
			if (!m_pSocketServerTcp2Wifi) return false;
			if (!m_pSocketServerTcp2Wifi->isReady4Stream()) return false;
			break;
		case ACQ_STREAMSOCK_TYPE_TCPC:
			if (!m_pSocketClientTcp2Wifi) return false;
			if (!m_pSocketClientTcp2Wifi->isReady4Stream()) return false;
			break;
		case ACQ_STREAMSOCK_TYPE_TCPS:
			if (!m_pSocketServerTcp2Wifi2) return false;
			if (!m_pSocketServerTcp2Wifi2->isReady4Stream()) return false;
			break;
		case  ACQ_STREAMSOCK_TYPE_UDTC:
			if (!m_pSocketClientUdp2Wifi) return false;
			if (!m_pSocketClientUdp2Wifi->isReady4Stream()) return false;
			ASSERT(m_pSocketClientUdp2Wifi);
			break;
		case  ACQ_STREAMSOCK_TYPE_UDTS:
			if (!m_pSocketServerUdp2Wifi) return false;
			if (!m_pSocketServerUdp2Wifi->isReady4Stream()) return false;
			break;
		default:
			ASSERT(false);
			break;
	}
	return m_bInitialized;

 }
