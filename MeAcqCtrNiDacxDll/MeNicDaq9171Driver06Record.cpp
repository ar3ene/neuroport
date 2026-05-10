#include "stdafx.h"
#include "MeNicDaq9171Driver06Record.h"
#include "NI\NIDAQmx.h"

CMeNicDaq9171Driver06Record::CMeNicDaq9171Driver06Record()
{
}


CMeNicDaq9171Driver06Record::~CMeNicDaq9171Driver06Record()
{
}


int CMeNicDaq9171Driver06Record::s0ReadNi32SC1()
{
	// one sample per reading
	ASSERT(1 == m_nSamplePerChnl);
	m_nSamplePerChnl = 1;
	ASSERT(m_pTaskhdl);

	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	m_pMDTrial = m_pMegData->m_pTrialAcq;// ->getTotalChannel();
	int nChnl = m_pMDTrial->getTotalChannel();	ASSERT(nChnl > 0);
	__int64 nSmpMax = m_pMDTrial->getTotalSample();ASSERT(nSmpMax > 1);
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;

	m_pMDTrial->m_uAcqRepeat = 0;
	m_pMDTrial->m_nAcqInputPt = 0;

	//check 
	ASSERT(m_nTotalChl4CardPin > 0);
	ASSERT(nChnl >= m_nTotalChl4CardPin);
	ASSERT(m_nSamplePerChnl > 0);
	ASSERT(nSmpMax > m_nSamplePerChnl);


	//to start a task in C, use the DAQmxStartTask function:
	int nRes = DAQmxStartTask(m_pTaskhdl);
	if (0 != nRes) {
		daqMxErrChk(nRes);
		if (IDNO == AfxMessageBox(_T("Start NI Reading error!, Continue?"), MB_YESNO)) {
			return false;
		}
	}

	m_dTimeOut = 1.0 / m_dSampleRate;
	//To read data in C, (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, float64 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved);
 	m_bStopReadData = false;
	int32 readPerChnl = 0, nAllChnlSample = m_nSamplePerChnl * m_nTotalChl4CardPin;	ASSERT(nAllChnlSample > 0);
	float64 *data = new float64[nAllChnlSample]; ASSERT(data);// [3000] = { 0 };	 //= numSampsPerChan*nChnl;
	ZeroMemory(data, nAllChnlSample*sizeof(float64));
	while (!m_bStopReadData) {
		ZeroMemory(data, nAllChnlSample * sizeof(float64));
		readPerChnl = 0;
		nRes = DAQmxReadAnalogF64(m_pTaskhdl, m_nSamplePerChnl, m_dTimeOut, DAQmx_Val_GroupByChannel, data, nAllChnlSample, &readPerChnl, NULL);
		//daqMxErrChk(nRes);
		if (readPerChnl < m_nSamplePerChnl) {
			TRACE("Read sample error:%d %d \n", m_nSamplePerChnl, readPerChnl);
			continue; //one sample per read, give up!
		}

		__int64 nDp = m_pMDTrial->m_nAcqInputPt;
		for (int c = 0; c < m_nTotalChl4CardPin; c++) {//
			ppChl[c]->addData1(nDp, data[c]);
		}

		//updata input pointer for trial (all channels should be the same);
 		m_pMDTrial->m_nAcqInputPt++;
		if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) {  
 			m_pMDTrial->m_nAcqInputPt = 0;
			m_pMDTrial->m_uAcqRepeat++;
		}
 
	}

	delete data;

	//To stop and clear a task 
	stopCheckCleanTask();
 
	return true;
 
}

int CMeNicDaq9171Driver06Record::s0ReadNi32SCn()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel(); ASSERT(nChnl > 0);
	__int64 nSmpMax = m_pMDTrial->getTotalSample();	  ASSERT(nSmpMax > 1);
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;

	m_pMDTrial->m_uAcqRepeat = 0;
	m_pMDTrial->m_nAcqInputPt = 0;

	//check 
	ASSERT(m_nTotalChl4CardPin > 0);
	ASSERT(nChnl >= m_nTotalChl4CardPin);
	ASSERT(m_nSamplePerChnl > 0);
	ASSERT(nSmpMax > m_nSamplePerChnl);


	//to start a task in C, use the DAQmxStartTask function:
	int nRes = DAQmxStartTask(m_pTaskhdl);
	if (0 != nRes) {
		daqMxErrChk(nRes);
		if (IDNO == AfxMessageBox(_T("Start NI Reading error!, Continue?"), MB_YESNO)) {
			return false;
		}
	}
	//To read data in C, (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, float64 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved);
 	m_bStopReadData = false;
	int32 readPerChnl = 0, nAllChnlSample = m_nSamplePerChnl*m_nTotalChl4CardPin;	ASSERT(nAllChnlSample > 0);
	float64 *data = new float64[nAllChnlSample]; ASSERT(data);// [3000] = { 0 };	 //= numSampsPerChan*nChnl;
	ZeroMemory(data, nAllChnlSample*sizeof(float64));
	while (!m_bStopReadData) {

		ZeroMemory(data, nAllChnlSample * sizeof(float64));
		readPerChnl = 0;
		nRes = DAQmxReadAnalogF64(m_pTaskhdl, m_nSamplePerChnl, m_dTimeOut, DAQmx_Val_GroupByChannel, data, nAllChnlSample, &readPerChnl, NULL);
		if (0 != nRes) {
			daqMxErrChk(nRes);
		}
		if (readPerChnl < m_nSamplePerChnl) {
			TRACE("Read sample error:%d %d \n", m_nSamplePerChnl, readPerChnl);
			continue; //one sample per read, give up!
		}

		for (int c = 0; c < m_nTotalChl4CardPin; c++) {	//m_nTotalChl4CardPin should be <= channels in trial;

			__int64 nDp = m_pMDTrial->m_nAcqInputPt;
			for (int currSample = 0; currSample < readPerChnl; currSample++) {
				ppChl[c]->addData1(nDp, data[c*readPerChnl + currSample]);

				//check and turn around;
				nDp++;
				if (nDp >= nSmpMax)nDp = 0;
 			}
		}

		//updata input pointer for trial (all channels should be the same);
		__int64 nPtOld = m_pMDTrial->m_nAcqInputPt;
		m_pMDTrial->m_nAcqInputPt += readPerChnl;
		if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
			//m_uNumPackets = 0;//re-start;
			m_pMDTrial->m_nAcqInputPt = (nPtOld + readPerChnl) - nSmpMax;
			m_pMDTrial->m_uAcqRepeat++;
		}

	}

	delete data;

	//To stop and clear a task 
	stopCheckCleanTask();


	return true;
 
}
