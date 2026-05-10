#include "stdafx.h"
#include "FilterDcLtSetAcqxj.h"


CFilterDcLtSetAcqxj::CFilterDcLtSetAcqxj()
{
	initFilterStd();
}


CFilterDcLtSetAcqxj::~CFilterDcLtSetAcqxj()
{
}

CFilterDcLtSetAcqxj& CFilterDcLtSetAcqxj::operator =(const CFilterDcLtSetAcqxj& fltDcLtSt)
{
	this->m_nFilterAlgorithm = fltDcLtSt.m_nFilterAlgorithm;
	this->m_nOrderLPHP = fltDcLtSt.m_nOrderLPHP;
 	this->m_nFilterTap = fltDcLtSt.m_nFilterTap;

	this->m_bLowPassFilter = fltDcLtSt.m_bLowPassFilter;
	this->m_dLowPassFilter = fltDcLtSt.m_dLowPassFilter;

	this->m_bHighPassFilter = fltDcLtSt.m_bHighPassFilter;
	this->m_dHighPassFilter = fltDcLtSt.m_dHighPassFilter;

	for (int i = 0; i < NOTCH_FILTER_MAX; i++) {
		this->m_bNotchFilter[i] = fltDcLtSt.m_bNotchFilter[i];
		this->m_dNotchFilterEdgeLow[i] = fltDcLtSt.m_dNotchFilterEdgeLow[i];
		this->m_dNotchFilterEdgeHigh[i] = fltDcLtSt.m_dNotchFilterEdgeHigh[i];
	}

	this->m_bPowerLineNoise = fltDcLtSt.m_bPowerLineNoise;
 	this->m_dPowerLineNoiseCenter = fltDcLtSt.m_dPowerLineNoiseCenter;
	this->m_dPowerLineNoiseWidth = fltDcLtSt.m_dPowerLineNoiseWidth;
	this->m_nPowerLineNoiseType = fltDcLtSt.m_nPowerLineNoiseType;
	this->m_nPowerNoiseHarmonic = fltDcLtSt.m_nPowerNoiseHarmonic;

	//biquad;
	m_bBandpassFA = fltDcLtSt.m_bBandpassFA;
	m_dBandpassFaEdgeLow = fltDcLtSt.m_dBandpassFaEdgeLow;
	m_dBandpassFaEdgeHigh = fltDcLtSt.m_dBandpassFaEdgeHigh;

	m_bBandpassB = fltDcLtSt.m_bBandpassB;
	m_dBandpassBedgeLow = fltDcLtSt.m_dBandpassBedgeLow;
	m_dBandpassBedgeHigh = fltDcLtSt.m_dBandpassBedgeHigh;

	m_bPeakQ = fltDcLtSt.m_bPeakQ;
	m_bAllpass = fltDcLtSt.m_bAllpass;
	m_dAllpassPeakQ = fltDcLtSt.m_dAllpassPeakQ;

	m_bLowshelf = fltDcLtSt.m_bLowshelf;
	m_dLowshelf = fltDcLtSt.m_dLowshelf;
	m_bHighshelf = fltDcLtSt.m_bHighshelf;
	m_dHighshelf = fltDcLtSt.m_dHighshelf;
					   
	m_dBiquadQ = fltDcLtSt.m_dBiquadQ;
	m_dBiquadGain = fltDcLtSt.m_dBiquadGain;
	m_dBiquadSlop = fltDcLtSt.m_dBiquadSlop;

 
	this->m_bDcOffSetAftFlt = fltDcLtSt.m_bDcOffSetAftFlt;
 	this->m_bLinearTrendAftFlt = fltDcLtSt.m_bLinearTrendAftFlt;
	this->m_nDcTrendDataSelectMode = fltDcLtSt.m_nDcTrendDataSelectMode;
	this->m_nDcLtDataSelectB = fltDcLtSt.m_nDcLtDataSelectB;
	this->m_nDcLtDataSelectE = fltDcLtSt.m_nDcLtDataSelectE;

 	this->m_dSR4data = fltDcLtSt.m_dSR4data;//not use now = fltDcLtSt.;
	this->m_nSz4data = fltDcLtSt.m_nSz4data;

	this->m_bLoadRawData = fltDcLtSt.m_bLoadRawData;
	this->m_nOthers = fltDcLtSt.m_nOthers;//not use now = fltDcLtSt.;

	return *this;
}

int CFilterDcLtSetAcqxj::serializexj(CArchive& ar)
{

	DWORD   version = 20200409;
	CString magcod = _T("FILTERDCSETACQXJ");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (!this->serializexj20200409(ar)) return false;
		ar.Flush();
 
 
	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("There is an error in opening filter settings!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 20200409:
				return this->serializexj20200409(ar);
				break;
	 
			default:
				::AfxMessageBox(_T("There is an error in opening filter settings for ACQ!"));
				return false;
		}
	}
	return false;
}

double CFilterDcLtSetAcqxj::getFilterBandWideHz(void)
{
	if ((this->m_bHighPassFilter) && (this->m_bLowPassFilter)) {
		return (this->m_dLowPassFilter - this->m_dHighPassFilter);
	} else if (this->m_bHighPassFilter) {
		return (this->m_dSR4data - this->m_dHighPassFilter);
	} else if (this->m_bLowPassFilter) {
		return this->m_dLowPassFilter;
	} else {
		this->m_dSR4data;
	}
	return 0;
}

int CFilterDcLtSetAcqxj::serializexj20200409(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {

		ar << m_nFilterAlgorithm;
		ar << m_nFilterTap;
 		ar << m_nOrderLPHP;

		ar << m_bLowPassFilter;
		ar << m_dLowPassFilter;

		ar << m_bHighPassFilter;
		ar << m_dHighPassFilter;

		for (int i = 0; i < NOTCH_FILTER_MAX; i++) {
			ar << m_bNotchFilter[i];
			ar << m_dNotchFilterEdgeLow[i];
			ar << m_dNotchFilterEdgeHigh[i];
		}

		ar << m_bPowerLineNoise;
 		ar << m_dPowerLineNoiseCenter;
		ar << m_dPowerLineNoiseWidth;
		ar << m_nPowerLineNoiseType;
		ar << m_nPowerNoiseHarmonic;

		int nF = m_pAryFltSpc.GetSize();
		ar << nF;
		for (int f = 0; f < nF; f++) {
			FilterIirSpecX* pK = (FilterIirSpecX*)m_pAryFltSpc.GetAt(f);
			if (pK) {
				bHasData = true;
				ar << bHasData;
				ar << pK->bEnable;		/* 1=enable filter, 0=disable filter */
				ar << pK->nAlgrm;		/* filter algorithms or class */
				ar << pK->nType;		/* filter type, kind */
				ar << pK->dFrqHi;		/* high edge filter frequency (Hz) */
				ar << pK->dFrqLw;		/* low edge filter frequency (Hz) */
				ar << pK->dFrqBw;	/*  or bwn, noise bandwidth, band reject  width (Hz) or notch filter width */
				ar << pK->dSr;		/* sample rate (Hz) */

				ar << pK->nOrder;	/* filter order */
				ar << pK->nNCoef;		/* number of coefficient pairs */
				if ((pK->nNCoef > 0) && (pK->pNum)) {
					bHasData = true;
					ar << bHasData;
					ar.Write(pK->pNum, pK->nNCoef*sizeof(double));
				} else {
					bHasData = false;
					ar << bHasData;
				}

				if ((pK->nNCoef > 0) && (pK->pDen)) {
					ar << bHasData;
					ar.Write(pK->pDen, pK->nNCoef*sizeof(double));
				} else {
					bHasData = false;
					ar << bHasData;
				}
			} else {
				bHasData = false;
				ar << bHasData;
			}  
		} 
  
 		ar << m_bDcOffSetAftFlt;
 		ar << m_bLinearTrendAftFlt;
		ar << m_nDcTrendDataSelectMode;
		ar << m_nDcLtDataSelectB;
		ar << m_nDcLtDataSelectE;
 
		ar << m_dSR4data;
		ar << m_nSz4data;

		ar << m_bLoadRawData;
		ar << m_nOthers;//not use now;

		//this is for checking if the settings has been set;
	} else {
		cleanFilterSpec();

		ar >> m_nFilterAlgorithm;
		ar >> m_nFilterTap;
		ar >> m_nOrderLPHP;

		ar >> m_bLowPassFilter;
		ar >> m_dLowPassFilter;

		ar >> m_bHighPassFilter;
		ar >> m_dHighPassFilter;

		for (int i = 0; i < NOTCH_FILTER_MAX; i++) {
			ar >> m_bNotchFilter[i];
			ar >> m_dNotchFilterEdgeLow[i];
			ar >> m_dNotchFilterEdgeHigh[i];
		}

		ar >> m_bPowerLineNoise;
		ar >> m_dPowerLineNoiseCenter;
		ar >> m_dPowerLineNoiseWidth;
		ar >> m_nPowerLineNoiseType;
		ar >> m_nPowerNoiseHarmonic;

		int nF = 0;
		ar >> nF;
		for (int f = 0; f < nF; f++) {
			ar >> bHasData;
			if (!bHasData) continue;

			FilterIirSpecX* pK = new FilterIirSpecX();// *)m_pAryFltSpc.GetAt(i);
			if (!pK) return false;

			ar >> pK->bEnable;		/* 1=enable filter, 0=disable filter */
			ar >> pK->nAlgrm;		/* filter algorithms or class */
			ar >> pK->nType;		/* filter type, kind */
			ar >> pK->dFrqHi;		/* high edge filter frequency (Hz) */
			ar >> pK->dFrqLw;		/* low edge filter frequency (Hz) */
			ar >> pK->dFrqBw;	/*  or bwn, noise bandwidth, band reject  width (Hz) or notch filter width */
			ar >> pK->dSr;		/* sample rate (Hz) */

			ar >> pK->nOrder;	/* filter order */
			ar >> pK->nNCoef;		/* number of coefficient pairs */
			ar >> bHasData;
			if (bHasData) {
				ASSERT(pK->nNCoef > 0);
				pK->pNum = new double[pK->nNCoef];
				if (!pK->pNum) return false;
				ar.Read(pK->pNum, pK->nNCoef*sizeof(double));
			}

			ar >> bHasData;
			if (bHasData) {
				ASSERT(pK->nNCoef > 0);
				pK->pDen = new double[pK->nNCoef];
				if (!pK->pDen) return false;
				ar.Read(pK->pDen, pK->nNCoef*sizeof(double));
			}
		}
 
		ar >> m_bDcOffSetAftFlt;
		ar >> m_bLinearTrendAftFlt;
		ar >> m_nDcTrendDataSelectMode;
		ar >> m_nDcLtDataSelectB;
		ar >> m_nDcLtDataSelectE;

		ar >> m_dSR4data;
		ar >> m_nSz4data;

		ar >> m_bLoadRawData;
		ar >> m_nOthers;//not use now;
	}

	return true;
}


int CFilterDcLtSetAcqxj::cleanFilterSpec()
{
	int nF = m_pAryFltSpc.GetSize();
	for (int f = 0; f < nF; f++) {
		FilterIirSpecX* pK = (FilterIirSpecX*)m_pAryFltSpc.GetAt(f);
		if (pK) {
			delete pK;
		}
	}
	m_pAryFltSpc.RemoveAll();

	return nF;
}


int CFilterDcLtSetAcqxj::initFilterStd()
{
	this->m_nFilterAlgorithm = 1;//KA_BUTTERWORTH;
	this->m_nOrderLPHP = 4;
	this->m_nFilterTap = 42;

	this->m_bLowPassFilter = true;
	this->m_dLowPassFilter = 80;

	this->m_bHighPassFilter = true;
	this->m_dHighPassFilter = 4.0;

	for (int i = 0; i < NOTCH_FILTER_MAX; i++) {
		this->m_bNotchFilter[i] = false;
		this->m_dNotchFilterEdgeLow[i] = 55 * (i + 1);
		this->m_dNotchFilterEdgeHigh[i] = 65 * (i + 1);
	}

	this->m_bPowerLineNoise = true;
	this->m_dPowerLineNoiseCenter = 60;
	this->m_dPowerLineNoiseWidth = 5;
	this->m_nPowerLineNoiseType = 0; //60 Hz;
	this->m_nPowerNoiseHarmonic = 1; //60 Hz;


	this->m_bBandpassFA=false;
	this->m_dBandpassFaEdgeLow = 4;
	this->m_dBandpassFaEdgeHigh=80;

	this->m_bBandpassB = false;
	this->m_dBandpassBedgeLow = 4;
	this->m_dBandpassBedgeHigh=80;

	this->m_bPeakQ=false;
	this->m_bAllpass=false;
	this->m_dAllpassPeakQ = 30;

	this->m_bLowshelf=false;
	this->m_dLowshelf = 4;
	this->m_bHighshelf = false;
	this->m_dHighshelf=80;

	this->m_dBiquadQ=6;
	this->m_dBiquadGain = 0.709;
	this->m_dBiquadSlop=2;



	//DC   and trend  and mean remove;
	this->m_bDcOffSetAftFlt = true;
	this->m_bLinearTrendAftFlt = false;
	this->m_nDcTrendDataSelectMode = 1;//DC_LT_DATARANG_WHLTRIL;
	this->m_nDcLtDataSelectB = 0;
	this->m_nDcLtDataSelectE = 1;


	this->m_dSR4data = 0;
	this->m_nSz4data = 0;

	this->m_bLoadRawData = true;
	this->m_nOthers = 0;
	return true;
}


int CFilterDcLtSetAcqxj::initFilterBsc()
{
	this->m_nFilterAlgorithm = 1;//KA_BUTTERWORTH;
	this->m_nOrderLPHP = 4;
	this->m_nFilterTap = 42;

	this->m_bLowPassFilter = true;
	this->m_dLowPassFilter = 80;

	this->m_bHighPassFilter = true;
	this->m_dHighPassFilter = 1.0;

	for (int i = 0; i < NOTCH_FILTER_MAX; i++) {
		this->m_bNotchFilter[i] = false;
		this->m_dNotchFilterEdgeLow[i] = 55 * (i + 1);
		this->m_dNotchFilterEdgeHigh[i] = 65 * (i + 1);
	}

	this->m_bPowerLineNoise = false;
	this->m_dPowerLineNoiseCenter = 60;
	this->m_dPowerLineNoiseWidth = 5;
	this->m_nPowerLineNoiseType = 0; //60 Hz;
	this->m_nPowerNoiseHarmonic = 3; //60 Hz;


	this->m_bBandpassFA = false;
	this->m_dBandpassFaEdgeLow = 4;
	this->m_dBandpassFaEdgeHigh = 80;

	this->m_bBandpassB = false;
	this->m_dBandpassBedgeLow = 4;
	this->m_dBandpassBedgeHigh = 80;

	this->m_bPeakQ = false;
	this->m_bAllpass = false;
	this->m_dAllpassPeakQ = 30;

	this->m_bLowshelf = false;
	this->m_dLowshelf = 4;
	this->m_bHighshelf = false;
	this->m_dHighshelf = 80;

	this->m_dBiquadQ = 6;
	this->m_dBiquadGain = 0.709;
	this->m_dBiquadSlop = 2;


	//DC   and trend  and mean remove;
	this->m_bDcOffSetAftFlt = true;
	this->m_bLinearTrendAftFlt = false;
	this->m_nDcTrendDataSelectMode = 1;//DC_LT_DATARANG_WHLTRIL;
	this->m_nDcLtDataSelectB = 0;
	this->m_nDcLtDataSelectE = 1;


	this->m_dSR4data = 0;
	this->m_nSz4data = 0;

	this->m_bLoadRawData = true;
	this->m_nOthers = 0;

	return true;
}


int CFilterDcLtSetAcqxj::getTotalFltBanks()
{
	return m_pAryFltSpc.GetSize();
}


int CFilterDcLtSetAcqxj::getDesinFlt()
{
	int nFlt = 0;
	if (m_bLowPassFilter) nFlt++;
	if (m_bHighPassFilter) nFlt++;
	for (int i = 0; i < NOTCH_FILTER_MAX; i++) {
		if (this->m_bNotchFilter[i]) nFlt++;
 	}

	if (m_bPowerLineNoise) {
		nFlt += m_nPowerNoiseHarmonic;
	}

	return nFlt;
}
