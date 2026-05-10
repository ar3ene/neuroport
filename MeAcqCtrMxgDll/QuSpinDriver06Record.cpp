#include "stdafx.h"
#include "QuSpinDriver06Record.h"


CQuSpinDriver06Record::CQuSpinDriver06Record()
{
}


CQuSpinDriver06Record::~CQuSpinDriver06Record()
{
}

int CQuSpinDriver06Record::s0ReadStream()
{
	//stop monitoring;
	if (QSPN_DRVWORK_READSNSSTAT == m_nWorkMode) {	
		do {
			m_nPauseReading = 0;
			m_bStopRead = true;
			TRACE("Waiting for monitorSensorstatus ending... \n");
			Sleep(500);//waiting;
		} while ((m_pWiinThreadReadSnsStat) || (QSPN_DRVWORK_READSNSSTAT == m_nWorkMode));
 	}

	//stop record data;
 	m_nWorkMode = QSPN_DRVWORK_READ2STREAMDATA;
	switch (m_pDeviceQuspin->m_uDeviceType) {
		case HDWR_COM_QUSPIN_MAGSNS:
			{
				int nR = s0ReadQuspinV1();

			}
			break;

		default:
			assert(false);
			return false;
	}

	return false;
}

int CQuSpinDriver06Record::s0ReadQuspinV1()
{

	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;

	m_pMDTrial->m_uAcqRepeat = 0;
	m_pMDTrial->m_nAcqInputPt = 0;

	m_bStopRead = false;


	//clear buffers before sending / receiving the very first command
	const int nTc = m_aCom2sns.Size();
	for (int c = 0; c < nTc; c++) {
 		m_aCom2sns[c]->nBufPos4Read = 0;
		m_aCom2sns[c]->nBufPos4Parse = 0;
		m_aCom2sns[c]->nParsPkg2Chnl = 0;

 		assert(m_aCom2sns[c]->pCom2Qzfm);
		if (!m_aCom2sns[c]->pCom2Qzfm->clearBuf()) return false;// clear();
		if (!m_aCom2sns[c]->pCom2Qzfm->purgeAll()) return false;

		if (0 == m_aCom2sns[c]->pCom2Qzfm->writeCmdUc1('7', QUSPIN_CMD_TIME_MAX)) {// if (1 != m_pCom2quspin->writeCharCommand("b", 1)) //writeCharCommand("b", 1);
			m_aCom2sns[c]->pCom2Qzfm->traceComErr();
			return false;
		}
	}


	//unsigned char* b = m_ucBuf; // [32]; Have a bigger buff instead of 32 bits;
	int nNumDigit = 7;
	CStringA sData;
	do {
		for (int c = 0; c < nTc; c++) {

			//1. check and read data;
			unsigned char* b = m_aCom2sns[c]->ucBuf;
			int nExpect = m_aCom2sns[c]->pCom2Qzfm->getNumBytes4read();
			if ((m_aCom2sns[c]->nBufPos4Read + nExpect + 1) >= READBUFSZ_QUSPIN) {//assumed to have a large buffer, which is much bigger than each read size;
				int residue = m_aCom2sns[c]->nBufPos4Read - m_aCom2sns[c]->nBufPos4Parse; ASSERT(residue <= QUSPINV1_DATAPKGSZ_10BYTES);
				for (int i = 0; i < residue; i++) { //take care of the corner;
					m_aCom2sns[c]->ucBuf[i] = m_aCom2sns[c]->ucBuf[m_aCom2sns[c]->nBufPos4Parse + i];
				}
				m_aCom2sns[c]->nBufPos4Parse = m_aCom2sns[c]->nBufPos4Read = residue;
				TRACE("repeat buffer \n");
			}
			DWORD nRead = m_aCom2sns[c]->pCom2Qzfm->readEegWait(m_aCom2sns[c]->ucBuf, m_aCom2sns[c]->nBufPos4Read, READBUFSZ_QUSPIN, QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);// ReadComPort(comdev, buffer, inpos, COMREADERBUFLEN);

			//2. Processing the data;
			if ((0 == nRead) && (0 == m_aCom2sns[c]->nBufPos4Read)) {
				TRACE("Reached to the buffer ending!!! \n");
			}

			m_aCom2sns[c]->nBufPos4Read += nRead;
			int nWait4ParseSz = m_aCom2sns[c]->nBufPos4Read - m_aCom2sns[c]->nBufPos4Parse;
			b = m_aCom2sns[c]->ucBuf + m_aCom2sns[c]->nBufPos4Parse;

			while (nWait4ParseSz >= QUSPINV1_DATAPKGSZ_10BYTES) { //at least one package size (>= 33);
				if ((QUSPINV1_DATASTRM_BGN == b[0]) &&
					('\r' == b[8]) && ('\n' == b[9])) {//find one
					b += 1;	//move one forward to data;

					__int64 nDp = m_pMDTrial->m_nAcqInputPt;

					//double dSignalA = (quspin24bit_to_int32S(b) - 8388608)*0.001;	 //binary?

					//To convert the raw output to pT, subtract 8388608 and then multiply by 0.01.  
					//For example, !8400953 = (8400953 – 8388608 ) x 0.01 = 123.45 pT.
					sData.Empty();
					memcpy(sData.GetBufferSetLength(nNumDigit), b, nNumDigit); //sTmp.Format(("%s"), pZfm->ucBuf);
					sData.ReleaseBuffer(nNumDigit);
					double dSignal = atof(sData);
					if (_isnanf(dSignal)) {
						dSignal = 0;
						TRACE(sData);
						TRACE(" %f \n", dSignal);
					}
					dSignal = (dSignal - 8388608)*0.01;
					ppChl[c]->addData1(nDp, m_dGain * dSignal);

					//test
					//TRACE("SignalA:%f -> %f  (%f)\n", dSignalA, dSignal, dSignal - dSignalA);


					//one package done;
					m_pMDTrial->m_nAcqInputPt++;
					m_aCom2sns[c]->nParsPkg2Chnl++;

					if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
						//m_uNumPackets = 0;//re-start;
						m_pMDTrial->m_nAcqInputPt = 0;
						m_pMDTrial->m_uAcqRepeat++;
					}

					//move the pointer forward;
					m_aCom2sns[c]->nBufPos4Parse += QUSPINV1_DATAPKGSZ_10BYTES;
					nWait4ParseSz = m_aCom2sns[c]->nBufPos4Read - m_aCom2sns[c]->nBufPos4Parse;
					b = m_aCom2sns[c]->ucBuf + m_aCom2sns[c]->nBufPos4Parse;
				} else { //not a package?
					m_aCom2sns[c]->nBufPos4Parse++;//just increasing one to look through
					nWait4ParseSz = m_aCom2sns[c]->nBufPos4Read - m_aCom2sns[c]->nBufPos4Parse;
					b = m_aCom2sns[c]->ucBuf + m_aCom2sns[c]->nBufPos4Parse;
				}

			}//one loop done;

		}
	} while (!m_bStopRead);

	for (int c = 0; c < nTc; c++) {
	if (!m_aCom2sns[c]->pCom2Qzfm->clearBufWrite()) {
		TRACE("Clean write buffer error:%d \n", GetLastError());
	}

	if (0 == m_aCom2sns[c]->pCom2Qzfm->writeCmdUc1('8', QUSPIN_CMD_TIME_MAX)) {
		m_aCom2sns[c]->pCom2Qzfm->traceComErr();
	}	
	}
	//amPostMessage(WMU_MEACQ_END, 0, 0);

	return true;
}
