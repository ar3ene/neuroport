#include "stdafx.h"
#include "FilterDcLtSettingxj.h"

CFilterDcLtSettingxj::CFilterDcLtSettingxj(void)
{
	this->m_nFilterAlgorithm= 1;//KA_BUTTERWORTH;

	this->m_bLowPassFilter = true;
	this->m_bHighPassFilter = true;
	this->m_bBandPassFilter = false;
	this->m_bNotchFilter = false;
	this->m_bPowerLineNoise = false;

	this->m_dLowPassFilter = 100;
	this->m_dHighPassFilter = 2.5;
	this->m_dBandPassEdgeLow = 2.5;
	this->m_dBandPassEdgeHigh = 100;
	this->m_dNotchFilterEdgeLow = 55;
	this->m_dNotchFilterEdgeHigh = 65;
	this->m_dPowerLineNoiseCenter = 60;
	this->m_dPowerLineNoiseWidth = 5;
	this->m_nPowerLineNoiseType = 0; //60 Hz;
	this->m_nPowerNoiseHarmonic = 3; //60 Hz;

	this->m_nFilterOrder = 12;
	this->m_nFilterTap = 42;
	this->m_nFilterRepetition = 1;
	this->m_dBandTransition = 10;
	this->m_dPassBandWeight = 1;
	this->m_dStopBandWeight= 80;

	//
	this->m_nOrderLP = 12;
	this->m_dLPtran = 10;
	this->m_dLPWtPass = 1;
	this->m_dLPWtStop = 1;

	this->m_nOrderHP = 12;
	this->m_dHPtran = 10;
	this->m_dHPWtPass = 1.0;
	this->m_dHPWtStop = 1.0;

	this->m_nOrderBP = 12;
	this->m_dBPtran = 10;
	this->m_dBPWtPass = 1;
	this->m_dBPWtStop = 1;

	this->m_nOrderNF = 12;
	this->m_dNFtran = 10;
	this->m_dNFWtPass = 1;
	this->m_dNFWtStop = 1;

	this->m_nOrderPN = 12;
	this->m_dPNtran = 10;
	this->m_dPNWtPass =1;
	this->m_dPNWtStop = 1;

	this->m_nGDensity = 16;
	this->m_dPassRipple = 1;
	this->m_dStopAtten = 40;
	this->m_dAGainPass = 1;
	this->m_dAGainStop = 0;


	//DC   and trend  and mean remove;
	this->m_bDcOffSetBfFlt = false;
	this->m_bDcOffSetAftFlt = true;
	this->m_bLinearTrendBfFlt = false;
	this->m_bLinearTrendAftFlt = false;
	this->m_nDcTrendDataSelectMode = 1;//DC_LT_DATARANG_WHLTRIL;
	this->m_nDcLtDataSelectB =0;
	this->m_nDcLtDataSelectE = 1;

	this->m_bFilter2Vc = FALSE;
	this->m_bDcLt2Vc = false;
	this->m_bLoadRawData = true;

	this->m_dSR4data = 0;
	this->m_nSz4data = 0;
	this->m_nOthers = 0;
}

CFilterDcLtSettingxj::~CFilterDcLtSettingxj(void)
{
}

CFilterDcLtSettingxj& CFilterDcLtSettingxj::operator =(const CFilterDcLtSettingxj& fltDcLtSt)
{
	this->m_nFilterAlgorithm = fltDcLtSt.m_nFilterAlgorithm;

	this->m_bLowPassFilter = fltDcLtSt.m_bLowPassFilter;
	this->m_bHighPassFilter = fltDcLtSt.m_bHighPassFilter;
	this->m_bBandPassFilter = fltDcLtSt.m_bBandPassFilter;
	this->m_bNotchFilter = fltDcLtSt.m_bNotchFilter;
	this->m_bPowerLineNoise = fltDcLtSt.m_bPowerLineNoise;
	this->m_dLowPassFilter = fltDcLtSt.m_dLowPassFilter;
	this->m_dHighPassFilter = fltDcLtSt.m_dHighPassFilter;
	this->m_dBandPassEdgeLow = fltDcLtSt.m_dBandPassEdgeLow;
	this->m_dBandPassEdgeHigh = fltDcLtSt.m_dBandPassEdgeHigh;
	this->m_dNotchFilterEdgeLow = fltDcLtSt.m_dNotchFilterEdgeLow;
	this->m_dNotchFilterEdgeHigh = fltDcLtSt.m_dNotchFilterEdgeHigh;
	this->m_dPowerLineNoiseCenter = fltDcLtSt.m_dPowerLineNoiseCenter;
	this->m_dPowerLineNoiseWidth = fltDcLtSt.m_dPowerLineNoiseWidth;
	this->m_nPowerLineNoiseType = fltDcLtSt.m_nPowerLineNoiseType;
	this->m_nPowerNoiseHarmonic = fltDcLtSt.m_nPowerNoiseHarmonic;

	//this is depending on the algorithsm = fltDcLtSt.;
	this->m_nFilterOrder = fltDcLtSt.m_nFilterOrder;
	this->m_nFilterTap = fltDcLtSt.m_nFilterTap;
	this->m_nFilterRepetition = fltDcLtSt.m_nFilterRepetition;
	this->m_dBandTransition = fltDcLtSt.m_dBandTransition;
	this->m_dPassBandWeight = fltDcLtSt.m_dPassBandWeight;
	this->m_dStopBandWeight = fltDcLtSt.m_dStopBandWeight;

	//
	this->m_nOrderLP = fltDcLtSt.m_nOrderLP;
	this->m_dLPtran = fltDcLtSt.m_dLPtran;
	this->m_dLPWtPass = fltDcLtSt.m_dLPWtPass;
	this->m_dLPWtStop = fltDcLtSt.m_dLPWtStop;

	this->m_nOrderHP = fltDcLtSt.m_nOrderHP;
	this->m_dHPtran = fltDcLtSt.m_dHPtran;
	this->m_dHPWtPass = fltDcLtSt.m_dHPWtPass;
	this->m_dHPWtStop = fltDcLtSt.m_dHPWtStop;

	this->m_nOrderBP = fltDcLtSt.m_nOrderBP;
	this->m_dBPtran = fltDcLtSt.m_dBPtran;
	this->m_dBPWtPass = fltDcLtSt.m_dBPWtPass;
	this->m_dBPWtStop = fltDcLtSt.m_dBPWtStop;

	this->m_nOrderNF = fltDcLtSt.m_nOrderNF;
	this->m_dNFtran = fltDcLtSt.m_dNFtran;
	this->m_dNFWtPass = fltDcLtSt.m_dNFWtPass;
	this->m_dNFWtStop = fltDcLtSt.m_dNFWtStop;

	this->m_nOrderPN = fltDcLtSt.m_nOrderPN;
	this->m_dPNtran = fltDcLtSt.m_dPNtran;
	this->m_dPNWtPass = fltDcLtSt.m_dPNWtPass;
	this->m_dPNWtStop = fltDcLtSt.m_dPNWtStop;


	this->m_nGDensity = fltDcLtSt.m_nGDensity;
	this->m_dPassRipple = fltDcLtSt.m_dPassRipple;
	this->m_dStopAtten = fltDcLtSt.m_dStopAtten;
	this->m_dAGainPass = fltDcLtSt.m_dAGainPass;
	this->m_dAGainStop = fltDcLtSt.m_dAGainStop;

	this->m_bDcOffSetBfFlt = fltDcLtSt.m_bDcOffSetBfFlt;//dc offset before filter = fltDcLtSt.;
	this->m_bDcOffSetAftFlt = fltDcLtSt.m_bDcOffSetAftFlt;
	this->m_bLinearTrendBfFlt = fltDcLtSt.m_bLinearTrendBfFlt;
	this->m_bLinearTrendAftFlt = fltDcLtSt.m_bLinearTrendAftFlt;
	this->m_nDcTrendDataSelectMode = fltDcLtSt.m_nDcTrendDataSelectMode;
	this->m_nDcLtDataSelectB = fltDcLtSt.m_nDcLtDataSelectB;
	this->m_nDcLtDataSelectE = fltDcLtSt.m_nDcLtDataSelectE;

	this->m_bFilter2Vc = fltDcLtSt.m_bFilter2Vc;// filter apply to virtual channel
	this->m_bDcLt2Vc = fltDcLtSt.m_bDcLt2Vc;// filter apply to virtual channel
	this->m_bLoadRawData = fltDcLtSt.m_bLoadRawData;// filter apply to virtual channel

	this->m_dSR4data = fltDcLtSt.m_dSR4data;//not use now = fltDcLtSt.;
	this->m_nSz4data = fltDcLtSt.m_nSz4data;
	this->m_nOthers = fltDcLtSt.m_nOthers;//not use now = fltDcLtSt.;

	return *this;
}

int CFilterDcLtSettingxj::serializexj(CArchive& ar)
{
	//DWORD   version = 20090728;
	//DWORD   version = 20091007;
	DWORD   version = 20110116;
	CString magcod = _T("FILTERDCSETXJ");
	if (ar.IsStoring()){
		ar << magcod;
		ar << version;
		this->serializexj20110116(ar); ar.Flush();
		//if(!this->serializexj20091007(ar)){
		//	return false;
		//}
		//ar.Flush();	
	}else{
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if(0 != code.Compare(magcod)){
			::AfxMessageBox(_T("There is an error in opening filter settings!"));
			return false;
		}
		ar >> version;
		switch(version){
			case 20110116:
				return this->serializexj20110116(ar);
				break;
			case 20091007:
				return this->serializexj20091007(ar);
				break;
			case 20090728:
				return this->serializexj20090728(ar);
				break;
			default:
				::AfxMessageBox(_T("There is an error in opening filter settings!"));
				return false;
		}
	}
	return true;
}

int CFilterDcLtSettingxj::serializexj20090728(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << m_nFilterAlgorithm;

		ar << m_bLowPassFilter;
		ar << m_bHighPassFilter;
		ar << m_bBandPassFilter;
		ar << m_bNotchFilter;
		ar << m_bPowerLineNoise;
		ar << m_dLowPassFilter;
		ar << m_dHighPassFilter;
		ar << m_dBandPassEdgeLow;
		ar << m_dBandPassEdgeHigh;
		ar << m_dNotchFilterEdgeLow;
		ar << m_dNotchFilterEdgeHigh;
		ar << m_dPowerLineNoiseCenter;
		ar << m_dPowerLineNoiseWidth;
		ar << m_nPowerLineNoiseType;

		//this is depending on the algorithsm;
		ar << m_nFilterOrder;
		ar << m_nFilterRepetition;
		ar << m_dBandTransition;
		ar << m_dPassBandWeight;
		ar << m_dStopBandWeight;


		ar << m_bDcOffSetBfFlt;//dc offset before filter;
		ar << m_bDcOffSetAftFlt;
		ar << m_bLinearTrendBfFlt;
		ar << m_bLinearTrendAftFlt;
		ar << m_nDcTrendDataSelectMode;
		ar << m_nDcLtDataSelectB;
		ar << m_nDcLtDataSelectE;

		ar << m_bFilter2Vc;// filter apply to virtual channel
		ar << m_bDcLt2Vc;// filter apply to virtual channel
		ar << m_bLoadRawData;

		//this is for checking if the settings has been set;
		ar << m_dSR4data;
		ar << m_nSz4data;
		ar << m_nOthers;//not use now;
	}else{
		ar >> m_nFilterAlgorithm;

		ar >> m_bLowPassFilter;
		ar >> m_bHighPassFilter;
		ar >> m_bBandPassFilter;
		ar >> m_bNotchFilter;
		ar >> m_bPowerLineNoise;
		ar >> m_dLowPassFilter;
		ar >> m_dHighPassFilter;
		ar >> m_dBandPassEdgeLow;
		ar >> m_dBandPassEdgeHigh;
		ar >> m_dNotchFilterEdgeLow;
		ar >> m_dNotchFilterEdgeHigh;
		ar >> m_dPowerLineNoiseCenter;
		ar >> m_dPowerLineNoiseWidth;
		ar >> m_nPowerLineNoiseType;

		//this is depending on the algorithsm;
		ar >> m_nFilterOrder;
		ar >> m_nFilterRepetition;
		ar >> m_dBandTransition;
		ar >> m_dPassBandWeight;
		ar >> m_dStopBandWeight;


		ar >> m_bDcOffSetBfFlt;//dc offset before filter;
		ar >> m_bDcOffSetAftFlt;
		ar >> m_bLinearTrendBfFlt;
		ar >> m_bLinearTrendAftFlt;
		ar >> m_nDcTrendDataSelectMode;
		//for old compatible;
		DWORD	m_dwDcLtDataSelectB;
		DWORD	m_dwDcLtDataSelectE;
		ar >> m_dwDcLtDataSelectB;
		ar >> m_dwDcLtDataSelectE;
		this->m_nDcLtDataSelectB = m_dwDcLtDataSelectB;
		this->m_nDcLtDataSelectE = m_dwDcLtDataSelectE;

		ar >> m_bFilter2Vc;// filter apply to virtual channel
		ar >> m_bDcLt2Vc;// filter apply to virtual channel
		ar >> m_bLoadRawData;

		//this is for checking if the settings has been set;
		ar >> m_dSR4data;
		ar >> m_nSz4data;
		ar >> m_nOthers;//not use now;
	}
	return true;
}

int CFilterDcLtSettingxj::serializexj20091007(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << m_nFilterAlgorithm;

		ar << m_bLowPassFilter;
		ar << m_bHighPassFilter;
		ar << m_bBandPassFilter;
		ar << m_bNotchFilter;
		ar << m_bPowerLineNoise;
		ar << m_dLowPassFilter;
		ar << m_dHighPassFilter;
		ar << m_dBandPassEdgeLow;
		ar << m_dBandPassEdgeHigh;
		ar << m_dNotchFilterEdgeLow;
		ar << m_dNotchFilterEdgeHigh;
		ar << m_dPowerLineNoiseCenter;
		ar << m_dPowerLineNoiseWidth;
		ar << m_nPowerLineNoiseType;

		//this is depending on the algorithsm;
		ar << m_nFilterOrder;
		ar << m_nFilterRepetition;
		ar << m_dBandTransition;
		ar << m_dPassBandWeight;
		ar << m_dStopBandWeight;


		ar << m_bDcOffSetBfFlt;//dc offset before filter;
		ar << m_bDcOffSetAftFlt;
		ar << m_bLinearTrendBfFlt;
		ar << m_bLinearTrendAftFlt;
		ar << m_nDcTrendDataSelectMode;
		ar << m_nDcLtDataSelectB;
		ar << m_nDcLtDataSelectE;

		ar << m_bFilter2Vc;// filter apply to virtual channel
		ar << m_bDcLt2Vc;// filter apply to virtual channel
		ar << m_bLoadRawData;

		//this is for checking if the settings has been set;
		ar << m_dSR4data;
		ar << m_nSz4data;
		ar << m_nOthers;//not use now;
	}else{
		ar >> m_nFilterAlgorithm;

		ar >> m_bLowPassFilter;
		ar >> m_bHighPassFilter;
		ar >> m_bBandPassFilter;
		ar >> m_bNotchFilter;
		ar >> m_bPowerLineNoise;
		ar >> m_dLowPassFilter;
		ar >> m_dHighPassFilter;
		ar >> m_dBandPassEdgeLow;
		ar >> m_dBandPassEdgeHigh;
		ar >> m_dNotchFilterEdgeLow;
		ar >> m_dNotchFilterEdgeHigh;
		ar >> m_dPowerLineNoiseCenter;
		ar >> m_dPowerLineNoiseWidth;
		ar >> m_nPowerLineNoiseType;

		//this is depending on the algorithsm;
		ar >> m_nFilterOrder;
		ar >> m_nFilterRepetition;
		ar >> m_dBandTransition;
		ar >> m_dPassBandWeight;
		ar >> m_dStopBandWeight;


		ar >> m_bDcOffSetBfFlt;//dc offset before filter;
		ar >> m_bDcOffSetAftFlt;
		ar >> m_bLinearTrendBfFlt;
		ar >> m_bLinearTrendAftFlt;
		ar >> m_nDcTrendDataSelectMode;
		ar >> m_nDcLtDataSelectB;
		ar >> m_nDcLtDataSelectE;

		ar >> m_bFilter2Vc;// filter apply to virtual channel
		ar >> m_bDcLt2Vc;// filter apply to virtual channel
		ar >> m_bLoadRawData;

		//this is for checking if the settings has been set;
		ar >> m_dSR4data;
		ar >> m_nSz4data;
		ar >> m_nOthers;//not use now;
	}
	return true;
}

double CFilterDcLtSettingxj::getFilterBandWideHz(void)
{
	if((this->m_bHighPassFilter) && (this->m_bLowPassFilter)){
		return (this->m_dLowPassFilter-this->m_dHighPassFilter);
	}else if(this->m_bHighPassFilter){
		return (this->m_dSR4data-this->m_dHighPassFilter);
	}else if(this->m_bLowPassFilter){
		return this->m_dLowPassFilter;
	}else{
		this->m_dSR4data;
	}
	return 0;
}

int CFilterDcLtSettingxj::serializexj20110116(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << m_nFilterAlgorithm;

		ar << m_bLowPassFilter;
		ar << m_bHighPassFilter;
		ar << m_bBandPassFilter;
		ar << m_bNotchFilter;
		ar << m_bPowerLineNoise;
		ar << m_dLowPassFilter;
		ar << m_dHighPassFilter;
		ar << m_dBandPassEdgeLow;
		ar << m_dBandPassEdgeHigh;
		ar << m_dNotchFilterEdgeLow;
		ar << m_dNotchFilterEdgeHigh;
		ar << m_dPowerLineNoiseCenter;
		ar << m_dPowerLineNoiseWidth;
		ar << m_nPowerLineNoiseType;
		ar << m_nPowerNoiseHarmonic;

		//this is depending on the algorithsm;
		ar << m_nFilterOrder;
		ar << m_nFilterTap;
		ar << m_nFilterRepetition;
		ar << m_dBandTransition;
		ar << m_dPassBandWeight;
		ar << m_dStopBandWeight;

		///2011_01_16
		ar << m_nOrderLP;
		ar << 	m_dLPtran;
		ar << 	m_dLPWtPass;
		ar << 	m_dLPWtStop;

		ar << m_nOrderHP;
		ar << 	m_dHPtran;
		ar << 	m_dHPWtPass;
		ar << 	m_dHPWtStop;

		ar << m_nOrderBP;
		ar << 	m_dBPtran;
		ar << 	m_dBPWtPass;
		ar << 	m_dBPWtStop;

		ar << m_nOrderNF;
		ar << 	m_dNFtran;
		ar << 	m_dNFWtPass;
		ar << 	m_dNFWtStop;

		ar << m_nOrderPN;
		ar << 	m_dPNtran;
		ar << 	m_dPNWtPass;
		ar << 	m_dPNWtStop;

		ar << m_nGDensity;
		ar << m_dPassRipple;
		ar <<  m_dStopAtten;
		ar << m_dAGainPass;
		ar << m_dAGainStop;
		///2011_01_16


		ar << m_bDcOffSetBfFlt;//dc offset before filter;
		ar << m_bDcOffSetAftFlt;
		ar << m_bLinearTrendBfFlt;
		ar << m_bLinearTrendAftFlt;
		ar << m_nDcTrendDataSelectMode;
		ar << m_nDcLtDataSelectB;
		ar << m_nDcLtDataSelectE;

		ar << m_bFilter2Vc;// filter apply to virtual channel
		ar << m_bDcLt2Vc;// filter apply to virtual channel
		ar << m_bLoadRawData;

		//this is for checking if the settings has been set;
		ar << m_dSR4data;
		ar << m_nSz4data;
		ar << m_nOthers;//not use now;
	}else{
		ar >> m_nFilterAlgorithm;

		ar >> m_bLowPassFilter;
		ar >> m_bHighPassFilter;
		ar >> m_bBandPassFilter;
		ar >> m_bNotchFilter;
		ar >> m_bPowerLineNoise;
		ar >> m_dLowPassFilter;
		ar >> m_dHighPassFilter;
		ar >> m_dBandPassEdgeLow;
		ar >> m_dBandPassEdgeHigh;
		ar >> m_dNotchFilterEdgeLow;
		ar >> m_dNotchFilterEdgeHigh;
		ar >> m_dPowerLineNoiseCenter;
		ar >> m_dPowerLineNoiseWidth;
		ar >> m_nPowerLineNoiseType;
		ar >> m_nPowerNoiseHarmonic;

		//this is depending on the algorithsm;
		ar >> m_nFilterOrder;
		ar >> m_nFilterTap;
		ar >> m_nFilterRepetition;
		ar >> m_dBandTransition;
		ar >> m_dPassBandWeight;
		ar >> m_dStopBandWeight;

		///2011_01_16
		ar >> m_nOrderLP;
		ar >> 	m_dLPtran;
		ar >> 	m_dLPWtPass;
		ar >> 	m_dLPWtStop;

		ar >> m_nOrderHP;
		ar >> 	m_dHPtran;
		ar >> 	m_dHPWtPass;
		ar >> 	m_dHPWtStop;

		ar >> m_nOrderBP;
		ar >> 	m_dBPtran;
		ar >> 	m_dBPWtPass;
		ar >> 	m_dBPWtStop;

		ar >> m_nOrderNF;
		ar >> 	m_dNFtran;
		ar >> 	m_dNFWtPass;
		ar >> 	m_dNFWtStop;

		ar >> m_nOrderPN;
		ar >> 	m_dPNtran;
		ar >> 	m_dPNWtPass;
		ar >> 	m_dPNWtStop;

		ar >> m_nGDensity;
		ar >> m_dPassRipple;
		ar >>  m_dStopAtten;
		ar >> m_dAGainPass;
		ar >> m_dAGainStop;
		///2011_01_16


		ar >> m_bDcOffSetBfFlt;//dc offset before filter;
		ar >> m_bDcOffSetAftFlt;
		ar >> m_bLinearTrendBfFlt;
		ar >> m_bLinearTrendAftFlt;
		ar >> m_nDcTrendDataSelectMode;
		ar >> m_nDcLtDataSelectB;
		ar >> m_nDcLtDataSelectE;

		ar >> m_bFilter2Vc;// filter apply to virtual channel
		ar >> m_bDcLt2Vc;// filter apply to virtual channel
		ar >> m_bLoadRawData;

		//this is for checking if the settings has been set;
		ar >> m_dSR4data;
		ar >> m_nSz4data;
		ar >> m_nOthers;//not use now;
	}
	return true;
}
