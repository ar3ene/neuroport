#include "stdafx.h"
#include "MeAcgChannel07Process.h"


CMeAcgChannel07Process::CMeAcgChannel07Process()
{
}


CMeAcgChannel07Process::~CMeAcgChannel07Process()
{
}

int CMeAcgChannel07Process::isAxialGrad(void)
{
	if (!this->isMEGChannel()) return false;
	if (!m_Geom.pMsns) return false;

	return m_Geom.pMsns->isAxialGrad();

}


int CMeAcgChannel07Process::hasSyntheticGradiometer(void)
{
	if (!this->isMEGChannel()) return false;
	if (!m_Geom.pMsns) return false;
	if (GEOM_MEG_SNSR != this->m_nGeomType) return false;
	CMEGSensorxj* pMsns = (CMEGSensorxj*)m_Geom.pMsns;
	if (!pMsns) return false;
	if (this->m_Geom.pMsns->getGradOrderNo() > 1) {
		return true;
	}
	return false;
	//if (pMsns->m_nGradOrderNo > 1) {
	//	return true;
	//}
 
}


double CMeAcgChannel07Process::getCoilBaseLine(void)
{
	if (!this->isMEGChannel()) return 0.0;
	if (!m_Geom.pMsns) return false;
	if (GEOM_MEG_SNSR != this->m_nGeomType) return false;
	CMEGSensorxj* pMsns = (CMEGSensorxj*)m_Geom.pMsns;
	if (!pMsns) return false;
	if (pMsns->getTotalCoils() != 2) {
		return 0.0;
	}

	return m_Geom.pMsns->getCoilBaseLine();

}


int CMeAcgChannel07Process::computeDataRange(void)
{
	if (NULL == this->m_pData) return false;
	if (this->m_i64TotalSamples <= 0) return false;

	double acum = this->m_dMin = this->m_dMax = this->m_pData[0];
	this->m_dMaxAbsValue = fabs(acum);

	for (__int64 i = 0; i < this->m_i64TotalSamples; i++) {
		if (this->m_dMin > this->m_pData[i]) this->m_dMin = this->m_pData[i];
		if (this->m_dMax < this->m_pData[i]) this->m_dMax = this->m_pData[i];
		acum += this->m_pData[i];
		if (this->m_dMaxAbsValue  < fabs(this->m_pData[i])) this->m_dMaxAbsValue = fabs(this->m_pData[i]);
	}

	this->m_dMean = acum / this->m_i64TotalSamples;

	return true;
}

int CMeAcgChannel07Process::stimTrgChnl_Dc(int bIncludeBk)
{
	if (NULL == this->m_pData) return false;
	if (this->m_i64TotalSamples <= 0) return false;

	//compute range
	double acum = this->m_dMin = this->m_dMax = this->m_pData[0];
	this->m_dMaxAbsValue = fabs(acum);
	for (__int64 i = 0; i < this->m_i64TotalSamples; i++) {
		if (this->m_dMin > this->m_pData[i]) this->m_dMin = this->m_pData[i];
		if (this->m_dMax < this->m_pData[i]) this->m_dMax = this->m_pData[i];
		acum += this->m_pData[i];
		if (this->m_dMaxAbsValue  < fabs(this->m_pData[i])) this->m_dMaxAbsValue = fabs(this->m_pData[i]);
	}
	this->m_dMean = acum / this->m_i64TotalSamples;

	//do DC offset
	for (__int64 i = 0; i < this->m_i64TotalSamples; i++) {
		this->m_pData[i] -= m_dMean;
	}


	//do the backup data;
	if (bIncludeBk) {
		if (NULL == this->m_bkData) return false;
		if (this->m_nBkSize <= 0) return false;

		//compute mean;
		double dMean = this->m_bkData[0];
		for (__int64 i = 1; i < this->m_nBkSize; i++) {
			dMean += (this->m_bkData[i]);
		}
		dMean /= m_nBkSize;

		//remove mean;
		for (__int64 i = 0; i < this->m_nBkSize; i++) {
			this->m_bkData[i] -= dMean;
		}

	}

	return true;
}

int CMeAcgChannel07Process::stimTrigChnl_AbsDc(int bDc, int bIncludeBk)
{
	if (!this->isTriggerChannel()) return false;
	if (NULL == this->m_pData) return false;
	if (this->m_i64TotalSamples <= 0) return false;

	double dMinAbs = this->m_dMaxAbsValue = fabs(this->m_pData[0]);

	for (__int64 i = 0; i < this->m_i64TotalSamples; i++) {
		this->m_pData[i] = fabs(this->m_pData[i]);
		if (dMinAbs > this->m_pData[i]) dMinAbs = this->m_pData[i];
		if (this->m_dMaxAbsValue  < fabs(this->m_pData[i])) this->m_dMaxAbsValue = fabs(this->m_pData[i]);
	}

	if (bDc) {
		for (__int64 i = 0; i < this->m_i64TotalSamples; i++) {
			this->m_pData[i] -= dMinAbs;
			if (this->m_pData[i] < 0) this->m_pData[i] = 0;
		}
	}
	this->computeDataRange();

	//work on back up data;
	if (bIncludeBk) {
		if (NULL == this->m_bkData) return false;
		if (this->m_nBkSize <= 0) return false;

		dMinAbs = fabs(this->m_bkData[0]);

		for (__int64 i = 0; i < this->m_nBkSize; i++) {
			this->m_bkData[i] = fabs(this->m_bkData[i]);
			if (dMinAbs > this->m_bkData[i]) dMinAbs = this->m_bkData[i];
		}

		if (bDc) {
			for (__int64 i = 0; i < this->m_nBkSize; i++) {
				this->m_bkData[i] -= dMinAbs;
				if (this->m_bkData[i] < 0) this->m_bkData[i] = 0;
			}
		}
	}

	return true;
}

int CMeAcgChannel07Process::stimTrigChnl_AbsDcM(int bDc, int bIncludeBk)
{
	if (!this->isTriggerChannel()) return false;
	if (NULL == this->m_pData) return false;
	if (this->m_i64TotalSamples <= 0) return false;

	this->m_dMaxAbsValue = fabs(this->m_pData[0]);
	double dMean = m_dMaxAbsValue / this->m_i64TotalSamples;

	for (__int64 i = 0; i < this->m_i64TotalSamples; i++) {
		this->m_pData[i] = fabs(this->m_pData[i]);
		dMean += (this->m_pData[i] / this->m_i64TotalSamples);
		if (this->m_dMaxAbsValue  < fabs(this->m_pData[i])) this->m_dMaxAbsValue = fabs(this->m_pData[i]);
	}

	if (bDc) {
		for (__int64 i = 0; i < this->m_i64TotalSamples; i++) {
			this->m_pData[i] -= dMean;
			if (this->m_pData[i] < 0) this->m_pData[i] = 0;
		}
	}
	this->computeDataRange();

	//work on back up data;
	if (bIncludeBk) {
		if (NULL == this->m_bkData) return false;
		if (this->m_nBkSize <= 0) return false;

		dMean = fabs(this->m_bkData[0]) / m_nBkSize;

		for (__int64 i = 0; i < this->m_nBkSize; i++) {
			this->m_bkData[i] = fabs(this->m_bkData[i]);
			dMean += (this->m_bkData[i] / this->m_nBkSize);
		}

		if (bDc) {
			for (__int64 i = 0; i < this->m_nBkSize; i++) {
				this->m_bkData[i] -= dMean;
				if (this->m_bkData[i] < 0) this->m_bkData[i] = 0;
			}
		}
	}

	return true;
}


int CMeAcgChannel07Process::scaleWaveData(double dScale, int bIncludeBkdata)
{
	if (NULL == this->m_pData) return false;
	if (this->m_i64TotalSamples <= 0) return false;

	for (__int64 i = 0; i < this->m_i64TotalSamples; i++) {
		this->m_pData[i] *= dScale;
	}

	//work on back up data;
	if (bIncludeBkdata) {
		if (NULL == this->m_bkData) return false;
		if (this->m_nBkSize <= 0) return false;

		for (__int64 i = 0; i < this->m_nBkSize; i++) {
			this->m_bkData[i] *= dScale;
		}
	}

	return true;
}


double CMeAcgChannel07Process::getBitValue()
{
	double dRangdigit = m_dMax - m_dMin;
	if (dRangdigit > 0) {
		double bitvalue = (m_dMaxPhysical - m_dMinPhysical) / dRangdigit;// (edfhdr->edfparam[i].dig_max - edfhdr->edfparam[i].dig_min);
		return bitvalue;
	}

	return 0;
}


double CMeAcgChannel07Process::getOffset()
{
	double dRangdigit = m_dMax - m_dMin;
	if (dRangdigit > 0) {
		double bitvalue = (m_dMaxPhysical - m_dMinPhysical) / dRangdigit;
		if (bitvalue > 0) {
			double offset = m_dMaxPhysical / bitvalue - m_dMax;
			return offset;
		}
	}

	return 0;
}


int CMeAcgChannel07Process::expandDataPoints(__int64 nOrigin, int* pnOrigin, __int64 nExpand, int* pnExpand)
{
	if (nOrigin >= nExpand) return false;
	if ((nOrigin <= 0) || (nExpand <= 0)) return false;
	if (NULL == pnOrigin) return false;
	if (NULL == pnExpand) return false;

	double dExpandR = double(nOrigin) / double(nExpand);

	int last = pnOrigin[0], next = pnOrigin[1];
	for (__int64 e = 0; e < nExpand; e++) {

		double o = e*dExpandR;
		__int64 nfloor = floor(o); 	if (nfloor < 0) nfloor = 0;
		__int64 nceil = ceil(o);   	if (nceil >= nExpand) nceil = nExpand - 1;

		double dfloorR = o - double(nfloor);
		double dceilR = double(nceil) - o;

		pnExpand[e] = pnOrigin[nfloor] * dfloorR + pnOrigin[nceil] * dceilR;

	}

	return true;
}


int CMeAcgChannel07Process::eegType2ChnlType(int nE)
{
	int nChannelType = 0;
	switch (nE) {
		case ELECTROD_TYPE_EEG_REF:
			nChannelType = CHNL_TYPE_EEG_REF;	 // EEG unipolar sensors that are not on the scalp 
			break;

		case ELECTROD_TYPE_EEG_GRND:      // EEG ground channel;
			nChannelType = CHNL_TYPE_EEG_GRND;	 // EEG unipolar sensors that are not on the scalp 

			break;
		case ELECTROD_TYPE_EEG_SNSR:        // EEG unipolar sensors that are on the scalp 
			nChannelType = CHNL_TYPE_EEG_SNSR;	 // EEG unipolar sensors that are not on the scalp 

			break;
		case ELECTROD_TYPE_EEG_BIPOLAR:   // recorded EEG bipolar sensor (such as EMG, etc)  that will not be on the scalp
			nChannelType = CHNL_TYPE_EEG_BIPOLAR;	 // EEG unipolar sensors that are not on the scalp 

			break;
		case ELECTROD_TYPE_EOG_CH:
			nChannelType = CHNL_TYPE_EOG_CH;	 // EEG unipolar sensors that are not on the scalp 

			break; // Digital  channels
		case ELECTROD_TYPE_EMG_CH:
			nChannelType = CHNL_TYPE_EMG_CH;	 // EEG unipolar sensors that are not on the scalp 

			break;// Digital  channels
		case ELECTROD_TYPE_ECG_CH:
			nChannelType = CHNL_TYPE_ECG_CH;	 // EEG unipolar sensors that are not on the scalp 

			break;// Digital  channels
		case ELECTROD_TYPE_IEEG_CH:
			nChannelType = CHNL_TYPE_EEG_INTRACRANIAL;	 // EEG unipolar sensors that are not on the scalp 
			break;// Digital  channels
		case ELECTROD_TYPE_SEEG_CH:
			nChannelType = CHNL_TYPE_EEG_STEREO;	 // EEG unipolar sensors that are not on the scalp 

			break;// Digital  channels
		case ELECTROD_EEG_OVER_RANGE_FLAG:
			nChannelType = CHNL_TYPE_EEG_OVER_RANGE_FLAG;	 // EEG unipolar sensors that are not on the scalp 
			break;
		default:// EEG ADC Over range flags
			nChannelType = CHNL_TYPE_EEG_OVER_RANGE_FLAG;	 // EEG unipolar sensors that are not on the scalp 
	}

	return nChannelType;
}


int CMeAcgChannel07Process::chnlType2eegType(int nC)
{
	int nEegType = 0;
	switch (nC) {
		case CHNL_TYPE_EEG_REF:
			nEegType = ELECTROD_TYPE_EEG_REF;	 // EEG unipolar sensors that are not on the scalp 
			break;

		case CHNL_TYPE_EEG_GRND:      // EEG ground channel;
			nEegType = ELECTROD_TYPE_EEG_GRND;	 // EEG unipolar sensors that are not on the scalp 

			break;
		case CHNL_TYPE_EEG_SNSR:        // EEG unipolar sensors that are on the scalp 
			nEegType = ELECTROD_TYPE_EEG_SNSR;	 // EEG unipolar sensors that are not on the scalp 

			break;
		case CHNL_TYPE_EEG_BIPOLAR:   // recorded EEG bipolar sensor (such as EMG, etc)  that will not be on the scalp
			nEegType = ELECTROD_TYPE_EEG_BIPOLAR;	 // EEG unipolar sensors that are not on the scalp 

			break;
		case CHNL_TYPE_EOG_CH:
			nEegType = ELECTROD_TYPE_EOG_CH;	 // EEG unipolar sensors that are not on the scalp 

			break; // Digital  channels
		case CHNL_TYPE_EMG_CH:
			nEegType = ELECTROD_TYPE_EMG_CH;	 // EEG unipolar sensors that are not on the scalp 

			break;// Digital  channels
		case CHNL_TYPE_ECG_CH:
			nEegType = ELECTROD_TYPE_ECG_CH;	 // EEG unipolar sensors that are not on the scalp 

			break;// Digital  channels
		case  CHNL_TYPE_EEG_INTRACRANIAL:
			nEegType = ELECTROD_TYPE_IEEG_CH;	 // EEG unipolar sensors that are not on the scalp 
			break;// Digital  channels
		case CHNL_TYPE_EEG_STEREO:
			nEegType = ELECTROD_TYPE_SEEG_CH;	 // EEG unipolar sensors that are not on the scalp 

			break;// Digital  channels
		case CHNL_TYPE_EEG_OVER_RANGE_FLAG:
			nEegType = ELECTROD_EEG_OVER_RANGE_FLAG;	 // EEG unipolar sensors that are not on the scalp 
			break;
		default:// EEG ADC Over range flags
			nEegType = ELECTROD_EEG_OVER_RANGE_FLAG;	 // EEG unipolar sensors that are not on the scalp 
	}

	return nEegType;
}


int CMeAcgChannel07Process::stdDeviat(__int64 nB, __int64 nE)
{
	if (nB >= nE) return false;
	if (nB < 0) nB = 0;
	if (nE >= m_i64TotalSamples) nE = m_i64TotalSamples - 1;
	__int64 nSz = nE - nB + 1; if (nSz <= 1) return false;
 	if (!m_pData) return false;

	double sum = 0.0, mean=0.0, variance = 0.0;
	for (__int64 i = nB; i <= nE; ++i) {
 		sum += m_pData[i];
 	}
	mean = sum / nSz;
	for (__int64 i = nB; i <= nE; ++i) {
		variance += pow(m_pData[i] - mean, 2);
	}

	variance = variance / nSz;
	m_dStd[0] = sqrt(variance);
	m_dStd[1] = nB;
	m_dStd[2] = nE;

	return true;
}


int CMeAcgChannel07Process::checkValidity4StdDeviat()
{

	if ((m_dStd[0] < 0) ||
		(m_dStd[1] < 0) || 
		(m_dStd[2] < 0) || 
		((m_dStd[2] - m_dStd[1]) < 1)) {
		return false;
	}

	return true;
}
