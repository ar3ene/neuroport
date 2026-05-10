#include "stdafx.h"
#include "MeAcgChannel.h"


CMeAcgChannel::CMeAcgChannel()
	:m_pData(NULL)
	, m_dMaxAbsValue(0)
	, m_sPhysicalDimensionUnit(_T(""))
	, m_sInfoExt(_T(""))
	, m_dMegCntMap2Dx(0)
	, m_dMegCntMap2Dy(0)
	//, m_pGeomBsc(NULL)
	, m_dAcqSampleRate(0)
	, m_sUnit(_T(""))
{

	this->m_nBkSize = 0;
	this->m_bkData = NULL;

	this->m_i64CurntSample = 0;
	this->m_i64TotalSamples = 0;
	this->m_pData = NULL;

	this->m_sChnlTypeName = _T("None");
	this->m_nChannelType = CHNL_TYPE_INVALID;
	this->m_Geom.pEetd = NULL;
	this->m_nBalOrder = 0;
	this->m_nNumBal = 0;
	this->m_pBalance = NULL;

	this->m_bGood1TC = true;
	this->m_bShow1TC = true;
	this->m_bSelect = false;
	this->m_nApplySnsGain2Data = 0;

	this->m_nMegListID = -1;
	this->m_nEegListID = -1;

	this->m_nLogicChnNo = -1;

	this->m_dMinPhysical = 0;
	this->m_dMaxPhysical = 0;
	this->m_dNotchFilter = 0;

	m_dEegCntMap2Dx = 0;
	m_dEegCntMap2Dy = 0;
	m_dMegCntMap2Dx = 0;
	m_dMegCntMap2Dy = 0;

}


CMeAcgChannel::~CMeAcgChannel()
{
	this->_cleanTimeDataC(true);
	this->_cleanGeomHw();
}

int CMeAcgChannel::_cleanTimeDataC(bool bBk)
{
	if (this->m_pData) {
		delete[]this->m_pData;
		this->m_pData = NULL;
	}
	this->m_i64CurntSample = 0;
	this->m_i64TotalSamples = 0;

	if (bBk) {
		if (this->m_bkData) {
			delete[]this->m_bkData;
			this->m_bkData = NULL;
		}
		this->m_nBkSize = 0;
	}

	return true;
}

int CMeAcgChannel::_cleanGeomHw(void)
{
	//if (m_pGeomBsc) {
		switch (m_nGeomType) {
			case GEOM_MEG_SNSR:
				{
					CMEGSensorxj* pMsns = (CMEGSensorxj*)m_Geom.pMsns;
					if (pMsns) {
						delete pMsns;
					}
				}
				m_Geom.pMsns = NULL;
				break;
			case GEOM_EEG_ELTD:
				{
					CEEGelectrodexj* pMsns = (CEEGelectrodexj*)m_Geom.pEetd;
					if (pMsns) {
						delete pMsns;
					}
				}
				m_Geom.pEetd = NULL;
				break;
			case GEOM_STIM_TRIG:
				{
					CStimTrigxj* pMsns = (CStimTrigxj*)m_Geom.pStimTrig;
					if (pMsns) {
						delete pMsns;
					}
				}
				m_Geom.pStimTrig = NULL;
				break;
			case GEOM_MSC_INFO:
				{
					CMisceSnsrxj* pMsns = (CMisceSnsrxj*)m_Geom.pMisc;
					if (pMsns) {
						delete pMsns;
					}
				}
				m_Geom.pMisc = NULL;
				break;
			default:
 				m_Geom.pMsns = NULL;
		}
 
	this->m_sChnlTypeName.Empty();
	this->m_nChannelType = CHNL_TYPE_INVALID;	// TYPE_MEG, TYPE_EEG, etc.
 

	if (m_pBalance) {
		if (this->m_pBalance) {
			//for(int i=0; i < m_nNumBal; i++){
			//	delete this->m_pBalance[i];
			//	this->m_pBalance[i] = NULL;
			//}
			//::free(this->m_pBalance);
			delete[]this->m_pBalance;
			this->m_pBalance = NULL;
		}
	}
	this->m_nBalOrder = 0;
	this->m_nNumBal = 0;

	return true;
}

__int64 CMeAcgChannel::addV(double dData)
{
	if (m_i64CurntSample < 0) m_i64CurntSample = 0;
	if (m_i64CurntSample >= m_i64TotalSamples) return -1;

	ASSERT((m_i64CurntSample >= 0) && (m_i64CurntSample < this->m_i64TotalSamples) && (m_i64CurntSample < this->m_nBkSize));
	ASSERT(this->m_pData); ASSERT(this->m_bkData);

	//set up;
	m_pData[m_i64CurntSample] = dData;
	m_bkData[m_i64CurntSample] = dData;

	m_i64CurntSample++;

	return m_i64CurntSample;
}

__int64 CMeAcgChannel::addData1(__int64 nID, double dData)
{
	if (nID < 0) {
		nID = m_i64CurntSample;
	}
	ASSERT((nID >= 0) && (nID < this->m_i64TotalSamples) && (nID < this->m_nBkSize));
	ASSERT(this->m_pData); ASSERT(this->m_bkData);

	//set up;
	m_pData[nID] = dData;
	m_bkData[nID] = dData;

	return m_i64TotalSamples;
}

__int64 CMeAcgChannel::addData(__int64 dwSample, double *pData)
{
	if (dwSample <= 0) return false;
	if (NULL == pData) return false;

	if ((this->m_i64TotalSamples != dwSample) || (this->m_nBkSize != dwSample)) {
		this->_cleanTimeDataC(true);//clean old;
	}
	if (NULL == this->m_pData) {
		m_pData = new double[dwSample];
		if (!m_pData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}
	if (NULL == this->m_bkData) {
		m_bkData = new double[dwSample];
		if (!m_bkData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}

	//set up;
	for (__int64 s = 0; s < dwSample; s++) {
		m_pData[s] = pData[s];
		m_bkData[s] = pData[s];
	}
	this->m_i64CurntSample = 0;
	this->m_i64TotalSamples = dwSample;
	this->m_nBkSize = dwSample;

	return m_i64TotalSamples;
}

__int64 CMeAcgChannel::addDataF(__int64 dwSample, float *pData)
{
	if (dwSample <= 0) return false;
	if (NULL == pData) return false;

	if ((this->m_i64TotalSamples != dwSample) || (this->m_nBkSize != dwSample)) {
		this->_cleanTimeDataC(true);//clean old;
	}

	if (NULL == this->m_pData) {
		m_pData = new double[dwSample];
		if (!m_pData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}
	if (NULL == this->m_bkData) {
		m_bkData = new double[dwSample];
		if (!m_bkData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}

	//set up;
	for (__int64 s = 0; s < dwSample; s++) {
		m_pData[s] = pData[s];
		m_bkData[s] = pData[s];
	}
	this->m_i64CurntSample = 0;
	this->m_i64TotalSamples = dwSample;
	this->m_nBkSize = dwSample;

	return m_i64TotalSamples;
}

__int64 CMeAcgChannel::addDataL(__int64 dwSample, long *pData)
{
	//1. check condition;
	if (dwSample <= 0) return false;
	if (NULL == pData) return false;

	//allocate space if it is necessary;
	if (dwSample != m_i64TotalSamples) {
		this->_cleanTimeDataC(true);
	}
	if (!this->m_pData) {
		m_pData = new double[dwSample];
		if (!m_pData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}
	if (!this->m_bkData) {
		m_bkData = new double[dwSample];
		if (!m_bkData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}

	//2.  transfer the data;
	for (__int64 s = 0; s < dwSample; s++) {
		m_pData[s] = (double)pData[s];
		m_bkData[s] = (double)pData[s];
	}
	this->m_i64CurntSample = 0;
	this->m_i64TotalSamples = dwSample;
	this->m_nBkSize = dwSample;

	return m_i64TotalSamples;
}

__int64 CMeAcgChannel::addDataInt(__int64 dwSample, int *pData)
{
	//1. check condition;
	if (dwSample <= 0) return false;
	if (NULL == pData) return false;

	//allocate space if it is necessary;
	if (dwSample != m_i64TotalSamples) {
		this->_cleanTimeDataC(true);
	}
	if (!this->m_pData) {
		m_pData = new double[dwSample];
		if (!m_pData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}
	if (!this->m_bkData) {
		m_bkData = new double[dwSample];
		if (!m_bkData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}

	//2.  transfer the data;
	for (__int64 s = 0; s < dwSample; s++) {
		m_pData[s] = (double)pData[s];
		m_bkData[s] = (double)pData[s];
	}
	this->m_i64CurntSample = 0;
	this->m_i64TotalSamples = dwSample;
	this->m_nBkSize = dwSample;

	return m_i64TotalSamples;
}

__int64 CMeAcgChannel::addDataInt4ID(__int64 nID, __int64 dwSample, int *pData)
{
	//1. check condition;
	if (NULL == pData) return false;
	if (dwSample <= 0) return false;
	if (nID < 0) return false;

	__int64 nSz = nID + dwSample;	//minimal new size;
	if (nID >= nSz)  return false;

	if (nSz > m_i64TotalSamples) return false;
	if (!m_pData) return false;

	if (nSz > m_nBkSize) return false;
	if (!this->m_bkData) return false;

	//2.  transfer the data;
	for (__int64 s = nID, a = 0; (s < m_i64TotalSamples) && (a < dwSample); s++, a++) {
		m_pData[s] = (double)pData[a];
		m_bkData[s] = (double)pData[a];
	}


	return m_i64TotalSamples;
}

__int64 CMeAcgChannel::addDataFscaleD(__int64 dwSample, float *pData, double dScale)
{
	if (dwSample <= 0) return false;
	if (NULL == pData) return false;

	if ((this->m_i64TotalSamples != dwSample) || (this->m_nBkSize != dwSample)) {
		this->_cleanTimeDataC(true);//clean old;
	}

	if (NULL == this->m_pData) {
		m_pData = new double[dwSample];
		if (!m_pData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}
	if (NULL == this->m_bkData) {
		m_bkData = new double[dwSample];
		if (!m_bkData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
	}

	//set up;
	for (__int64 s = 0; s < dwSample; s++) {
		m_pData[s] = pData[s] * dScale;
		m_bkData[s] = m_pData[s];
	}
	this->m_i64CurntSample = 0;
	this->m_i64TotalSamples = dwSample;
	this->m_nBkSize = dwSample;

	return m_i64TotalSamples;
}

int CMeAcgChannel::initData(__int64 dwSample, bool bZero)
{
	if (dwSample <= 0) return true;

	if ((this->m_i64TotalSamples != dwSample) || (this->m_nBkSize != dwSample)) {//make the same size;
		this->_cleanTimeDataC(true);
	}

	if (!this->m_pData) {
		m_pData = new double[dwSample];
		if (!m_pData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
		this->m_i64TotalSamples = dwSample;
	}

	if (!m_bkData) {
		m_bkData = new double[dwSample];
		if (!m_bkData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
		this->m_nBkSize = dwSample;
	}

	if (bZero) {
		for (__int64 s = 0; s < dwSample; s++) {
			m_pData[s] = 0;
			m_bkData[s] = 0;
		}
	}
	//
	this->m_i64CurntSample = 0;
	this->m_i64TotalSamples = dwSample;
	this->m_nBkSize = dwSample;

	return true;
}

int CMeAcgChannel::initDataBk(__int64 dwSample, __int64 nSampleBk, bool bZero)
{
	if (dwSample <= 0) return true;

	if ((this->m_i64TotalSamples != dwSample) || (this->m_nBkSize != nSampleBk)) {//make the same size;
		this->_cleanTimeDataC(true);
	}

	if ((!this->m_pData) && (dwSample > 0)) {
		m_pData = new double[dwSample];
		if (!m_pData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
		this->m_i64TotalSamples = dwSample;
	}

	if ((!m_bkData) && (nSampleBk > 0)) {
		m_bkData = new double[nSampleBk];
		if (!m_bkData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
		this->m_nBkSize = nSampleBk;
	}

	if (bZero) {
		for (__int64 s = 0; s < dwSample; s++) {
			m_pData[s] = 0;
		}
		for (__int64 s = 0; s < nSampleBk; s++) {
			m_bkData[s] = 0;
		}
	}
	//
	this->m_i64CurntSample = 0;
	this->m_i64TotalSamples = dwSample;
	this->m_nBkSize = nSampleBk;

	return true;
}

double CMeAcgChannel::getCurrentV(__int64 nSelectB, __int64 nSelectE)
{
	if (nSelectB == -1) {
		nSelectB = m_i64CurntSample;
	}
	if (nSelectB >= this->m_i64TotalSamples) {
		nSelectB = this->m_i64TotalSamples - 1;
	}
	if (nSelectE == -1) {
		nSelectE = m_i64CurntSample;
	}
	if (nSelectE >= this->m_i64TotalSamples) {
		nSelectE = this->m_i64TotalSamples - 1;
	}

	if (!m_pData) return 0.0;

	double v = 0;
	__int64 n = 0;
	for (__int64 i = nSelectB; i <= nSelectE; i++) {
		v += m_pData[i];
		n++;
	}
	if (n > 1) {
		v = v / double(n);
	}

	return v;
}

__int64  CMeAcgChannel::getSelectMinMeaMaxV(__int64 nSelectB, __int64 nSelectE, double* pdMin, double* pdMean, double* pdMax, double* pdRms)
{
	if (nSelectB == -1) {
		nSelectB = m_i64CurntSample;
	}
	if (nSelectB >= this->m_i64TotalSamples) {
		nSelectB = this->m_i64TotalSamples - 1;
	}
	if (nSelectE == -1) {
		nSelectE = m_i64CurntSample;
	}
	if (nSelectE >= this->m_i64TotalSamples) {
		nSelectE = this->m_i64TotalSamples - 1;
	}

	if (!m_pData) return 0.0;

	__int64 n = 1;
	double v = 0, rms = 0, dmin = 0, dmax = 0;
	v = dmin = dmax = m_pData[nSelectB];
	rms = v*v;
	for (__int64 i = nSelectB + 1; i <= nSelectE; i++) {
		v += m_pData[i];
		rms += (m_pData[i] * m_pData[i]);

		if (m_pData[i] < dmin) dmin = m_pData[i];
		if (m_pData[i] > dmax) dmax = m_pData[i];
		n++;
	}
	if (n > 1) {
		v = v / double(n);
		rms = rms / double(n);
	}
	if (pdMin) (*pdMin) = dmin;
	if (pdMean) (*pdMean) = v;
	if (pdMax) (*pdMax) = dmax;
	if (pdRms) (*pdRms) = rms;

	return n;
}

__int64  CMeAcgChannel::getSelectMinMeaMaxSdV(__int64 nSelectB, __int64 nSelectE, double* pdMin, double* pdMean, double* pdMax, double* pdRms, double* pdSd, double* pdMean2Sd)
{
	if (nSelectB == -1) {
		nSelectB = m_i64CurntSample;
	}
	if (nSelectB >= this->m_i64TotalSamples) {
		nSelectB = this->m_i64TotalSamples - 1;
	}
	if (nSelectE == -1) {
		nSelectE = m_i64CurntSample;
	}
	if (nSelectE >= this->m_i64TotalSamples) {
		nSelectE = this->m_i64TotalSamples - 1;
	}

	if (!m_pData) return 0.0;

	__int64 n = 1;
	double v = 0, rms = 0, dmin = 0, dmax = 0;
	v = dmin = dmax = m_pData[nSelectB];
	rms = v*v;
	for (__int64 i = nSelectB + 1; i <= nSelectE; i++) {
		v += m_pData[i];
		rms += (m_pData[i] * m_pData[i]);

		if (m_pData[i] < dmin) dmin = m_pData[i];
		if (m_pData[i] > dmax) dmax = m_pData[i];
		n++;
	}

	//
	double dSd = 0;
	if (n > 1) {
		v = v / double(n);
		rms = rms / double(n);

		//sd
		for (__int64 i = nSelectB + 1; i <= nSelectE; i++) {
			dSd += pow(m_pData[i] - v, 2);
		}

		dSd = sqrt(dSd / n);
	}


	if (pdMin) (*pdMin) = dmin;
	if (pdMean) (*pdMean) = v;
	if (pdMax) (*pdMax) = dmax;
	if (pdRms) (*pdRms) = rms;
	if (pdSd) (*pdSd) = dSd;
	if (pdMean2Sd) (*pdMean2Sd) = v + 2 * dSd;

	return n;
}

__int64 CMeAcgChannel::setSizeData(__int64 dwSample, double* pData)
{
	this->_cleanTimeDataC(true);
	if (dwSample <= 0) return false;
	if (!pData) return false;

	this->m_pData = pData;
	this->m_i64TotalSamples = dwSample;
	this->m_i64CurntSample = 0;

	this->m_bkData = new double[dwSample];
	if (!m_bkData) {
		::AfxMessageBox(_T("There is not enough memory for backup data!"));
		return false;
	}
	for (__int64 s = 0; s < dwSample; s++) {
		this->m_bkData[s] = pData[s];
	}
	this->m_nBkSize = dwSample;

	return dwSample;
}

int CMeAcgChannel::reverseRawData(void)
{
	if ((this->m_nBkSize <= 0) || (!this->m_bkData)) return false;

	//if there is data but not match in size.
	if (this->m_i64TotalSamples != m_nBkSize) {
		this->_cleanTimeDataC(false);//clean old work data, but not back up one;
	}
	if (NULL == this->m_pData) {
		m_pData = new double[m_nBkSize];
		if (!m_pData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
		this->m_i64TotalSamples = m_nBkSize;
	}

	//read the data;
	for (__int64 i = 0; i < m_nBkSize; i++) {
		this->m_pData[i] = this->m_bkData[i];
	}
	this->m_i64TotalSamples = m_nBkSize;
	//check current selection;
	if (this->m_i64CurntSample >= m_i64TotalSamples) {
		this->m_i64CurntSample = m_i64TotalSamples - 1;
	}
	if (this->m_i64CurntSample < 0) {
		this->m_i64CurntSample = 0;
	}

	return true;
}

int CMeAcgChannel::backup2RawData(void)
{
	if ((this->m_i64TotalSamples <= 0) || (!this->m_pData)) return false;

	//if there is data but not match in size.
	if (this->m_i64TotalSamples != m_nBkSize) {
		if (this->m_bkData) {
			delete[]this->m_bkData;
			this->m_bkData = NULL;
		}
		this->m_nBkSize = 0;
	}

	if (NULL == this->m_bkData) {
		m_bkData = new double[m_i64TotalSamples];
		if (!m_bkData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
		m_nBkSize = this->m_i64TotalSamples;
	}

	//read the data;
	for (__int64 i = 0; i < m_nBkSize; i++) {
		this->m_bkData[i] = this->m_pData[i];
	}
	m_nBkSize = this->m_i64TotalSamples;

	return true;
}

double* CMeAcgChannel::getDataWave(void)
{
	return this->m_pData;
}

__int64 CMeAcgChannel::getTotalSample(void)
{
	return this->m_i64TotalSamples;
}

double* CMeAcgChannel::getBkData(void)
{
	return this->m_bkData;
}

__int64 CMeAcgChannel::getBkDataSample(void)
{
	return this->m_nBkSize;
}



int CMeAcgChannel::updateHDTrialDataL(const __int64 dwSample, long* pData)
{
	if (dwSample <= 0) return false;
	if (this->m_i64TotalSamples != dwSample) {
		TRACE(_T("UpdateHDTrialDATAL error!\n"));
		return false;
	}
	//two method to transfer the data;
	for (__int64 s = 0; s < dwSample; s++) {
		m_pData[s] = (double)pData[s];
	}

	return true;
}

int CMeAcgChannel::applyMEGSnsrGainDir2Data(bool bOnce)
{
	if (bOnce) {
		if (m_nApplySnsGain2Data > 0) {
			return true;
		}
	}

	if (!this->m_pData) return false;
	if (m_i64TotalSamples <= 0) return false;
	//if (!m_pGeomBsc) return false;

	if (m_nGeomType != GEOM_MEG_SNSR) return false;
	CMEGSensorxj* pMsns = (CMEGSensorxj*)m_Geom.pMsns;
	if (!pMsns) return false;
	pMsns->getSensorGain();
	double signM = pMsns->getSnsGainCtf();// fabs(pMsns->m_dProperGain) / pMsns->m_dProperGain;
	ASSERT((fabs(signM) > 0.01));

	//working data
	if (this->m_bkData) {
		for (__int64 s = 0; s < m_i64TotalSamples; s++) {
			this->m_pData[s] *= signM;
			this->m_bkData[s] *= signM;
		}
	} else {
		for (__int64 s = 0; s < m_i64TotalSamples; s++) {
			this->m_pData[s] *= signM;
		}
	}
	//backup data;


	this->m_nApplySnsGain2Data++;

	return true;
}


__int64 CMeAcgChannel::getSelectData(double*& pSelectData, __int64 nSelectB, __int64 nSelectE)
{
	if (!pSelectData) return false;

	if (nSelectB == -1) {
		nSelectB = m_i64CurntSample;
	}
	if (nSelectB >= this->m_i64TotalSamples) {
		nSelectB = this->m_i64TotalSamples - 1;
	}
	if (nSelectE == -1) {
		nSelectE = m_i64CurntSample;
	}
	if (nSelectE >= this->m_i64TotalSamples) {
		nSelectE = this->m_i64TotalSamples - 1;
	}

	if (!m_pData) return 0.0;

	__int64 n = 0;
	for (__int64 i = nSelectB, ii = 0; i <= nSelectE; i++, ii++) {
		pSelectData[ii] = m_pData[i];
		n++;
	}

	return n;
}


CString CMeAcgChannel::traceDataInfo(void)
{
	CString sInfo("None");

	sInfo.Format(_T("Data points:%I64d (Min %.9f; Mean %.9f;  Max %.9f; MaxAbsValue %.9f \n)"), this->m_i64TotalSamples, m_dMin, m_dMean, m_dMax, m_dMaxAbsValue);

	TRACE(sInfo);

	return sInfo;
}


int CMeAcgChannel::chopSize4Select(__int64 nSize, int nDragDropMode, __int64 nSelectB, __int64 nSelectE)
{

	if (nSize <= 0) return true;
	ASSERT(nSelectE > nSelectB);
	ASSERT((nSelectB >= 0) && (nSelectB < m_i64TotalSamples));
	ASSERT((nSelectE >= 0) && (nSelectE < m_i64TotalSamples));

	double* pData = new double[nSize];
	if (!pData) {
		::AfxMessageBox(_T("Not enough memory!?"));
		return false;
	}
	double* pbkData = new double[nSize];
	if (!pbkData) {
		::AfxMessageBox(_T("Not enough memory!?"));
		return false;
	}


	switch (nDragDropMode) {
		case DRAG_DROP_SELECT_MATCH_BEGIN:
			{
				for (__int64 n = 0, s = nSelectB; n < nSize; n++, s++) {
					if (s <= nSelectE) {
						pbkData[n] = pData[n] = this->m_pData[s];
					} else {
						pbkData[n] = pData[n] = 0;
					}
				}
			}
			break;
		case DRAG_DROP_SELECT_MATCH_CENTER:
			{
				__int64 m = nSize / 2;
				__int64 ms = (nSelectE - nSelectB) / 2;

				for (__int64 n = m, s = ms; n < nSize; n++, s++) {
					if (s <= nSelectE) {
						pbkData[n] = pData[n] = this->m_pData[s];
					} else {
						pbkData[n] = pData[n] = 0;
					}
				}

				for (__int64 n = m - 1, s = ms - 1; n >= 0; n--, s--) {
					if (s >= nSelectB) {
						pbkData[n] = pData[n] = this->m_pData[s];
					} else {
						pbkData[n] = pData[n] = 0;
					}
				}
			}
			break;
		case DRAG_DROP_SELECT_MATCH_END:
			{
				for (__int64 n = nSize - 1, s = nSelectE; n < nSize; n--, s--) {
					if (s >= nSelectB) {
						pbkData[n] = pData[n] = this->m_pData[s];
					} else {
						pbkData[n] = pData[n] = 0;
					}
				}
			}
			break;
		default:
			ASSERT(false);
	}

	//clean old;

	this->_cleanTimeDataC(true);

	m_pData = pData;
	this->m_i64TotalSamples = nSize;

	m_bkData = pbkData;
	this->m_nBkSize = nSize;

	this->m_i64CurntSample = 0;

	return true;

}


__int64 CMeAcgChannel::checkInitData4MontageIr()
{
	if ((this->m_nBkSize <= 0) || (!this->m_bkData)) return -1;

	//if there is data but not match in size.
	if (this->m_i64TotalSamples < m_nBkSize) {
		this->_cleanTimeDataC(false);//clean old work data, but not back up one;
	}
	if (NULL == this->m_pData) {
		m_pData = new double[m_nBkSize];
		if (!m_pData) {
			::AfxMessageBox(_T("Not enough memory!"));
			return false;
		}
		this->m_i64TotalSamples = m_nBkSize;
	}

	this->m_i64TotalSamples = m_nBkSize;
	ZeroMemory(m_pData, m_i64TotalSamples*sizeof(double));
	//check current selection;
	if (this->m_i64CurntSample >= m_i64TotalSamples) {
		this->m_i64CurntSample = m_i64TotalSamples - 1;
	}
	if (this->m_i64CurntSample < 0) {
		this->m_i64CurntSample = 0;
	}

	return m_i64TotalSamples;
}


int CMeAcgChannel::_initGeomHw(int nGoemType)
{
	this->_cleanGeomHw();

	switch (nGoemType) {
		case GEOM_MEG_SNSR:
			if (!m_Geom.pMsns) {
				this->m_Geom.pMsns = new CMEGSensorxj();
				if (!this->m_Geom.pMsns) {
					AfxMessageBox(_T("Make magentic Sensor failed"));
				}
				m_nGeomType = nGoemType;
			}
			break;
		case GEOM_EEG_ELTD:
			if (!m_Geom.pEetd) {
				this->m_Geom.pEetd = new CEEGelectrodexj();
				if (!m_Geom.pEetd) {
					AfxMessageBox(_T("Make electrode failed"));
				}
				m_nGeomType = nGoemType;
			}
			break;
		case GEOM_STIM_TRIG:
			if (!m_Geom.pStimTrig) {
				this->m_Geom.pStimTrig = new CStimTrigxj();
				if (!m_Geom.pStimTrig) {
					AfxMessageBox(_T("Make stim-trig failed"));
				}
				m_nGeomType = nGoemType;
			}
			break;
		case GEOM_MSC_INFO:
			if (!m_Geom.pMisc) {
				this->m_Geom.pMisc = new CMisceSnsrxj();
				if (!m_Geom.pMisc) {
					AfxMessageBox(_T("Make stim-trig failed"));
				}
				m_nGeomType = nGoemType;
			}
			break;
		default:
			//m_pGeomBsc = new CGeomxj();
			m_nGeomType = GEOM_NONE;
	}
	return true;

}


int CMeAcgChannel::getMegChnlNumBal()
{
	if (!m_pBalance) {
		m_nNumBal = 0;
	}
	return m_nNumBal;
}


MEG_BalInfo* CMeAcgChannel::getMegBalInf()
{
	return m_pBalance;
}
