#include "stdafx.h"
#include "megrecordinfo.h"

CMEGRecordInfo::CMEGRecordInfo(void)
	: m_dPowerLineFreq(60.0)
{
	this->m_nSamples = 0;
	this->m_nPreTrigPts= 0;
	this->m_dSampleRate = 0;
	this->m_dEpoch_time = 0;

	this->m_bAntiAliasLpFtMvAv = true;
	this->m_nResampleFactor = 1;

	this->m_nBkSamples = 0;
	this->m_nBkPreTrigPts = 0;
	this->m_dBkSamplRate = 0;

	this->m_nChannels = 0;
	this->m_nTrials = 0;
	this->m_nTrials_done = 0;
	this->m_nTrials_display =0;
	
	this->m_nAvgdTrials= 0;			//moved from the general parts, trials for averaging;
	this->m_nAvgdValue= 0;	        //trigger value for averaging;
	this->m_bSave_trials= 0;
	this->m_nTrigger_mode= 0;
	this->m_dwPrimaryTrigger= 0;
	this->m_dwTrigPolarityMask= 0;
	for(int t=0; t <  MAX_TRIG_BINS; t++){
		this->m_dwSecondaryTrigger[t] = 0;
	}
	this->m_nTotalTrigBins= 0;
	this->m_bAccept_reject_Flag= 0;
	this->m_nRun_time_display= 0;
	this->m_bZero_Head_Flag= 0;
	this->m_bArtifact_mode=0;

	this->m_sAppName= "Non";
	this->m_sDataOrigin=  "Non";
	this->m_sDataDescription=  "Non";
	this->m_sRecordTime=  "Non";   
	this->m_sRecordDate= "Non";

 	this->m_sRun_name=  "Non";
	this->m_sRun_title=  "Non";
	this->m_sInstruments=  "Non";
	this->m_sCollect_descriptor= "Non";
	this->m_sOperator= "Non";
	this->m_sSensorFileName=  "Non";
	this->m_nRunDescriptLength=  0;
	this->m_sRun_descriptor=  "Non";
	this->m_nAcqHwID= ACQ_HARDWARE_NON;

	//this->m_dFrequency= 0;
	//this->m_nClassType= 0;
	//this->m_nFiltType= 0;
	//this->m_nTotalFilter= 0;//parameters;
	//m_pdParam= NULL;
	//for back compatible only;
	this->m_fFilterNotchWidth= 0;
	this->m_fFilterNotchCenter= 0;
	this->m_fFilterHighPass= 0;
	this->m_fFilterLowPass= 0;
}

CMEGRecordInfo::~CMEGRecordInfo(void)
{
	this->clearFilterInfo();
	//if(this->m_pdParam){
	//	delete []this->m_pdParam;
	//	this->m_pdParam = NULL;
	//}
}

__int64 CMEGRecordInfo::getRecordedDataSizeByte(void)
{
	if(m_nTrials <= 0) return 0;
	if(m_nChannels <= 0) return 0;
	if(m_nSamples <= 0) return 0;
	
	return __int64(m_nTrials)*__int64(m_nChannels)*m_nSamples;
}

int CMEGRecordInfo::setFilterParameters(int nTotal, double* pParams)
{
	//if(this->m_pdParam){
	//	delete m_pdParam;
	//	this->m_pdParam =	NULL;
	//}
	//if((nTotal > 0)&& (NULL != pParams)){
	//	double* pParam = new double[nTotal];
	//	if(!pParam) return false;
	//	for(int p =0; p < nTotal; p++){
	//		pParam[p] = pParams[p];
	//	}
	//	this->m_paFilterParam.Add(pParam);
	//	this->m_waFilterParNum.Add(nTotal);
	//	this->m_nTotalFilter = this->m_paFilterParam.GetSize();
	//	return true;
 //	}
	return false;
	//return 0;
}
//
//CCoefficientManagerxj* CMEGRecordInfo::getSensorCoefficientxj(void)
//{
//	return &this->m_SensorCoefficientxj;
//}

int CMEGRecordInfo::clearFilterInfo(void)
{
	const INT_PTR nFS = this->m_OnlineFilter.GetSize();
	for(int f=0; f < nFS; f++){
		OnlineFilter* pF = (OnlineFilter* )m_OnlineFilter.GetAt(f);
		if(pF){
			delete pF;
		}
	}

	this->m_OnlineFilter.RemoveAll();
	return true;
}

int CMEGRecordInfo::getTrials(void)
{
	return this->m_nTrials;
}

int CMEGRecordInfo::setTrial(int nTrial)
{
	this->m_nTrials = nTrial;
	return 0;
}

int CMEGRecordInfo::setTrials4Avrg(int nTrials4Avrg)
{
	this->m_nAvgdTrials = nTrials4Avrg;
	return 0;
}
