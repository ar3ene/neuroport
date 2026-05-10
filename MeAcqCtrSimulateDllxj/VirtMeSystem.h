#pragma once

#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
#include "..\CommonHardwareMesDll\HdwrConfigxj.h"
#include "..\CommonHardwareMesDll\AcqDriverxj.h"
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"
//#include "..\SerialPortxjDll\FaceMegSerialPortxj.h"

#include "DeviceVirtualxj.h"
//#include "AcqProtocolData.h"

#define ACQ_CHANL_MIN4SIMULATE  1
#define SIMUL_SIGNAL_SINE   0
#define SIMUL_SIGNAL_COSINE 1			  
#define SIMUL_SIGNAL_SQURE  2
#define SIMUL_SIGNAL_GAUSN  3	//GAUSSIAN NOISE
#define SIMUL_SIGNAL_NOISE  4	

#define RAMD_AMP_SNS		200


class AFX_EXT_CLASS CDriverVirtual : public CAcqDriverxj {
public:
	CDriverVirtual();
	~CDriverVirtual();

public:
	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;
	CStimTrigxj* m_pStimTrigxj;

	//CFaceMegSerialPortxj* m_pFaceMegSerialPort;
	//CMegSerialPortxj* m_pSerialPort;

	CDeviceVirtualxj* m_pHdwr;

	double m_dSmpRate;
	int m_nSmpRateScale;

	double m_dAmpFactorBsc;
	double m_dAmpFactorMeg;
	double m_dAmpFactorEeg;
	double m_dAmpFactorTrig;

	int m_nSimulationSignalType;
	double m_fWaveFreq;
	double m_dFreqV;
	double m_dPeriod;

	int m_bRandAmpSns;
	int m_bRdmAmpSpatioTemp;
	int m_nRandomAmpSns;
	double* m_pRandomAmpSns;

	int m_bStopMonit;
	CWinThread* m_pThread4Monit;

	int m_bStopRecord;
	CWinThread* m_pThread4Record;
private:
	__int64 m_nAcqWndSz;
	__int64 m_nAcqWndPt;

public:
	int setCombSamplingRate(CComboBox& cmbSr);
	double getSmpRate4scale(int& nScale, CComboBox* pCmb);

public:
	int makeWave4Monit();// );
	int makeWave4Record();// );
	int randomAmpSns(const int nChnl);
	int cleanRdmAmpSns();
};

/*
The default precision of the timeGetTime function can be five milliseconds or more, depending on the machine. 

You can use the timeBeginPeriod and timeEndPeriod functions to increase the precision of timeGetTime.
If you do so, the minimum difference between successive values returned by timeGetTime can be 
as large as the minimum period value set using timeBeginPeriod and timeEndPeriod. 

Use the QueryPerformanceCounter and QueryPerformanceFrequency functions to measure short time intervals at a high resolution.
//CWnd* m_pView;
//CDialog* m_pDlgParent;


int makeCosineWaveMtStartMonit1();// );
	int makeCosineWave(double** ppData, __int64 nChnl, __int64 nSmpMax, __int64& nSmpAcq);
	int makeCosineWaveStart(double dSr, double** ppData, __int64 nChnl, __int64 nSmpMax);
	int makeCosineWaveMtStartStd();// );

	int CDriverVirtual::makeCosineWave(double** ppData, __int64 nChnl, __int64 nSmpMax, __int64& nSmpAcq)
	{
	ASSERT(ppData);
	ASSERT(nChnl > 0);
	ASSERT(nSmpMax > 0);
	nSmpAcq = 0;

	double f = ((double)2 * 3.141592653584*m_fWaveFreq) / m_dSmpRate;

	__int64 nDp = 0;
	double dAngle = 0;
	for (__int64 i = 0; i < (nSmpAcq); i++) {
	if (m_nAcqWndPt >= m_nAcqWndSz) m_nAcqWndPt = 0;

	dAngle = ::cos(m_nAcqWndPt*f)*(double)this->m_dAmpFactorBsc;
	////-32,768 to 32,767
	//if (dAngle < -32768) dAngle = -32768;
	//if (dAngle > 32767) dAngle = 32767;

	for (int c = 0; c < nChnl; c++) {
	ppData[c][nDp] = dAngle; nDp++;
	}
	// TRACE("id:%d  snd %d \n", ii,pDataS[i]);

	//one circla of accquisition;
	m_nAcqWndPt++;
	}

	//nSmpAcq = m_nAcqSmp;


	return true;
	//[c0][c1]....[cn-1]...[
	}

	int CDriverVirtual::makeCosineWaveStart(double dSr, double** ppData, __int64 nChnl, __int64 nSmpMax)
	{
	ASSERT(ppData);
	ASSERT(nChnl > 0);
	ASSERT(nSmpMax > 0);
	LARGE_INTEGER StartingTime, EndingTime, ElapsedMicroseconds;
	LARGE_INTEGER Frequency;


	QueryPerformanceFrequency(&Frequency);
	ASSERT(Frequency.QuadPart != 0);

	double dTus = (1.0 / dSr)*1000000;//number of microsecond  per sample;
	double dPus = 0;
	double f = ((double)2 * 3.141592653584*m_fWaveFreq) / dSr;

	__int64 nDp = 0;
	double dAngle = 0;
	for (__int64 i = 0; i < (nSmpMax); i++) {
	QueryPerformanceCounter(&StartingTime);

	// Activity to be timed


	if (m_nAcqWndPt >= m_nAcqWndSz) m_nAcqWndPt = 0;

	dAngle = ::cos(m_nAcqWndPt*f)*(double)this->m_dAmpFactorBsc;
	////-32,768 to 32,767
	//if (dAngle < -32768) dAngle = -32768;
	//if (dAngle > 32767) dAngle = 32767;

	for (int c = 0; c < nChnl; c++) {
	ppData[c][i] = dAngle; nDp++;
	}
	//TRACE("angle:%d  snd %d \n", ii,pDataS[i]);

	//one circla of accquisition;
	m_nAcqWndPt++;
	amPostMessage(WMU_MEACQ_RECORD_NEWDATA, (WPARAM)ppData, m_nAcqWndPt);//


	do {
	QueryPerformanceCounter(&EndingTime);
	ElapsedMicroseconds.QuadPart = EndingTime.QuadPart - StartingTime.QuadPart;
	dPus = double(ElapsedMicroseconds.QuadPart) / double(Frequency.QuadPart); //microsecond;
	} while (dPus < dTus);//maintain sampling rate?

	}

	//nSmpAcq = m_nAcqSmp;


	return true;
	/*
	kernel-mode access to the performance counter through KeQueryPerformanceCounter

	//StartingTime = KeQueryPerformanceCounter(&Frequency);

	// Activity to be timed

	//EndingTime = KeQueryPerformanceCounter(NULL);
	//ElapsedMicroseconds.QuadPart = EndingTime.QuadPart - StartingTime.QuadPart;


	LARGE_INTEGER StartingTime, EndingTime, ElapsedMicroseconds;
	LARGE_INTEGER Frequency;

	StartingTime = KeQueryPerformanceCounter(&Frequency);

	// Activity to be timed

	EndingTime = KeQueryPerformanceCounter(NULL);
	ElapsedMicroseconds.QuadPart = EndingTime.QuadPart - StartingTime.QuadPart;
	ElapsedMicroseconds.QuadPart *= 1000000;
	ElapsedMicroseconds.QuadPart /= Frequency.QuadPart;

//	*/
//}
//
//int CDriverVirtual::makeCosineWaveMtStartStd() //CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial)
//{
//	ASSERT(m_pMegData);
//	ASSERT(m_pMDTrial);
//	double dSr = m_pMegData->getSampleRate();
//	int nChnl = m_pMDTrial->getTotalChannel();
//	__int64 nSmpMax = m_pMDTrial->getTotalSample();
//	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt();
//	ASSERT(ppChl);
//	ASSERT(nChnl > 0);
//	ASSERT(nSmpMax > 0);
//	ASSERT(dSr > 0);
//	m_bStop = false;
//
//	LARGE_INTEGER StartingTime, EndingTime, ElapsedMicroseconds;
//	LARGE_INTEGER Frequency;
//
//
//	QueryPerformanceFrequency(&Frequency);
//	ASSERT(Frequency.QuadPart != 0);
//	TRACE("frequency.quadpart:%I64d \n", Frequency.QuadPart);
//
//	double dTus = (1.0 / dSr)*1000000.0;//number of microsecond  per sample;;//number of second per sample; 
//	double dPus = 0;
//	double f = ((double)2 * 3.141592653584*m_fWaveFreq) / dSr;
//
//	m_nAcqWndPt = 0;
//	__int64 nDp = 0;
//	double dAngle = 0;
//	for (__int64 i = 0; i < (nSmpMax); i++) {
//		// Activity to be timed
//		QueryPerformanceCounter(&StartingTime);
//
//		////repead the sinosoid wave
//		if (m_nAcqWndPt >= m_nAcqWndSz) m_nAcqWndPt = 0;
//		dAngle = ::cos(m_nAcqWndPt*f)*(double)this->m_dAmpFactorBsc;
//
//		//transfer to each channel in a trial;
//		for (int c = 0; c < nChnl; c++) {
//			ppChl[c]->addData1(nDp, dAngle);
//		}
//		//TRACE("angle:%d  snd %d \n", ii,pDataS[i]);
//
//		//one circla of accquisition;
//		m_nAcqWndPt++;
//		nDp++;
//
//		amPostMessage(WMU_MEACQ_RECORD_NEWDATA, (WPARAM)m_pMDTrial, nDp); //SendMessage();
//
//		TRACE("\n\nwait stard: %I64d \n", StartingTime.QuadPart);
//		do {
//			QueryPerformanceCounter(&EndingTime);
//			ElapsedMicroseconds.QuadPart = EndingTime.QuadPart - StartingTime.QuadPart;
//			//TRACE("StartingTime.QuadPart%I64d -> EndingTime.QuadPart%I64d = ElapsedMicroseconds.QuadPart%f \n", 
//			//	  StartingTime.QuadPart, EndingTime.QuadPart, ElapsedMicroseconds.QuadPart);
//			//TRACE("stard->end = elapse: %I64d -> %I64d = %I64d \n", 
//			//	  StartingTime.QuadPart, EndingTime.QuadPart, ElapsedMicroseconds.QuadPart);
//			//TRACE("End = elapse: %I64d = %I64d \n",   EndingTime.QuadPart, ElapsedMicroseconds.QuadPart);
//
//			ElapsedMicroseconds.QuadPart *= 1000000; //microsecond
//			dPus = double(ElapsedMicroseconds.QuadPart) / double(Frequency.QuadPart); //microsecond;
//			TRACE("%f -> %f = %f \n", dTus, dPus, dTus - dPus);
//
//		} while ((dPus < dTus) && (!m_bStop));//maintain sampling rate?
//
//		if (m_bStop) {
//			break;
//		}
//	}
//
//	//nSmpAcq = m_nAcqSmp;
//
//
//	return true;
//
//}

//*/
//
//int CDriverVirtual::makeCosineWaveMtStartMonit1() //CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial)
//{
//	ASSERT(m_pMegData);
//	ASSERT(m_pMDTrial);
//	double dSr = m_pMegData->getSampleRate();
//	int nChnl = m_pMDTrial->getTotalChannel();
//	__int64 nSmpMax = m_pMDTrial->getTotalSample();
//	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt();
//	m_pMDTrial->m_uAcqRepeat = 0;
//	m_pMDTrial->m_nAcqDrawPt = 0;
//	m_pMDTrial->m_nAcqDrawPt = 0;
//
//	ASSERT(ppChl);
//	ASSERT(nChnl > 0);
//	ASSERT(nSmpMax > 0);
//	ASSERT(dSr > 0);
//	m_bStop = false;
//
//	LARGE_INTEGER StartingTime, EndingTime, ElapsedMicroseconds;
//	LARGE_INTEGER Frequency;
//
//
//	QueryPerformanceFrequency(&Frequency);
//	ASSERT(Frequency.QuadPart != 0);
//	//TRACE("frequency.quadpart:%I64d \n", Frequency.QuadPart);
//
//	double dTus = (1.0 / dSr)*Frequency.QuadPart;//number of microsecond  per sample;;//number of second per sample; *1000000.0
//	double dPus = 0;
//	double f = ((double)2 * 3.141592653584*m_fWaveFreq) / dSr;
//
//	m_nAcqWndPt = 0;
//	__int64 nDp = 0;
//	double dAngle = 0;
//	while (!m_bStop) {//for (__int64 i = 0; i < (nSmpMax); i++) {
//		// Activity to be timed
//		QueryPerformanceCounter(&StartingTime);
//
//		////repead the sinosoid wave
//		if (m_nAcqWndPt >= m_nAcqWndSz) m_nAcqWndPt = 0;
//		dAngle = ::cos(m_nAcqWndPt*f)*(double)this->m_dAmpFactorBsc;
//
//		//transfer to each channel in a trial;
//		for (int c = 0; c < nChnl; c++) {
//			ppChl[c]->addData1(nDp, dAngle);
//			//nDp++;
//		}
//		m_pMDTrial->m_nAcqPrcsPt++;
//
//		//TRACE("angle:%d  snd %d \n", ii,pDataS[i]);
//
//		//one circla of accquisition;
//		m_nAcqWndPt++;
//		nDp++;
//		if (nDp >= nSmpMax) {
//			nDp = 0;//re-start;
//			m_pMDTrial->m_uAcqRepeat++;
//			m_pMDTrial->m_nAcqPrcsPt = 0;
//		}
//
//		amPostMessage(WMU_MEACQ_RECORD_NEWDATA, (WPARAM)m_pMDTrial, nDp); //SendMessage();
//
//		//TRACE("\n\nwait stard: %I64d \n", StartingTime.QuadPart);
//		do {
//			QueryPerformanceCounter(&EndingTime);
//			ElapsedMicroseconds.QuadPart = EndingTime.QuadPart - StartingTime.QuadPart;
//			//TRACE("StartingTime.QuadPart%I64d -> EndingTime.QuadPart%I64d = ElapsedMicroseconds.QuadPart%f \n", 
//			//	  StartingTime.QuadPart, EndingTime.QuadPart, ElapsedMicroseconds.QuadPart);
//			//TRACE("stard->end = elapse: %I64d -> %I64d = %I64d \n", 
//			//	  StartingTime.QuadPart, EndingTime.QuadPart, ElapsedMicroseconds.QuadPart);
//			//TRACE("End = elapse: %I64d = %I64d \n",   EndingTime.QuadPart, ElapsedMicroseconds.QuadPart);
//
//			dPus = double(ElapsedMicroseconds.QuadPart);// / double(Frequency.QuadPart); //microsecond;
//			//TRACE("%f -> %f = %f \n", dTus,dPus,  dTus - dPus);
//
//		} while ((dPus < dTus) && (!m_bStop));//maintain sampling rate?
//
//		if (m_bStop) {
//			break;
//		}
//	}
//
//	//nSmpAcq = m_nAcqSmp;
//
//	amPostMessage(WMU_MEACQ_END, 0, 0); //SendMessage
//
//	return true;
//
//
//	/*
//	ULONGLONG bt = GetTickCount64();
//	time(&start);
//	time(&end);
//	double dif = difftime(end, start);
//	TRACE(_T("Monit time: %d:%d:%d:%d \n"),
//	ct.tm_mday - bt.tm_mday, ct.tm_hour - bt.tm_hour, ct.tm_min - bt.tm_min, ct.tm_sec - bt.tm_sec);
//	m_pDlgParent->PostMessage(WMU_MEACQ_MONIT_NEWDATA, (WPARAM)&bt, (LPARAM)&ct); //SendMessage
//
//
//
//	CTime time(CTime::GetCurrentTime());
//	tm bt,ct;
//	time.GetLocalTm(&bt);
//	if (m_pDlgParent) {
//	time.GetLocalTm(&ct);
//	m_pDlgParent->PostMessage(WMU_MEACQ_MONIT_NEWDATA, (WPARAM)&bt, (LPARAM)&ct); //SendMessage
//	}
//
//	//TRACE("\n\nwait stard: %I64d \n", StartingTime.QuadPart);
//	TRACE(_T("Monit time: %d:%d:%d:%d \n"),
//	ct.tm_mday - bt.tm_mday, ct.tm_hour - bt.tm_hour, ct.tm_min - bt.tm_min, ct.tm_sec - bt.tm_sec);
//
//
//	*/
//
//}
//
