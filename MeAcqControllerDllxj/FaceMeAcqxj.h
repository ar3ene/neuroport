#pragma once
#include "FaceMeAcq09File.h"

class AFX_EXT_CLASS CFaceMeAcqxj : public CFaceMeAcq09File {
public:
	CFaceMeAcqxj();
	~CFaceMeAcqxj();
public:
	int setCombSamplingRate(CComboBox& cmbSr);
	double getSmpRate4scale(int& nScale, CComboBox* pCmb);

	int setupDevices(CHdwrConfigxj* pHdwrCnfg,CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData);
};

//	int sampleRate2scale();

//int CDlgSetupAcq::sampleRate2scale()
//{
//	//float sr;
//	//if(1 == _tscanf( (this->m_sSampleRate),_T("%f"), &sr)){
//	//	this->m_fSampleRate = sr;
//	float sr = m_fSampleRate;
//	//scale to soft sampling rate;
//	if (sr < 100) {
//		sr = 1;
//		this->m_nSoftSampleRate = sr;
//	} else if (sr < 200) {
//		sr = 2;
//		this->m_nSoftSampleRate = sr;
//	} else if (sr < 300) {
//		sr = 3;
//		this->m_nSoftSampleRate = sr;
//	} else if (sr < 400) {
//		sr = 4;
//		this->m_nSoftSampleRate = sr;
//	} else if (sr < 500) {
//		sr = 5;
//		this->m_nSoftSampleRate = sr;
//	} else if (sr < 600) {
//		sr = 6;
//		this->m_nSoftSampleRate = sr;
//	} else if (sr < 700) {
//		sr = 7;
//		this->m_nSoftSampleRate = sr;
//	} else if (sr < 800) {
//		sr = 8;
//		this->m_nSoftSampleRate = sr;
//	} else if (sr < 900) {
//		sr = 9;
//		this->m_nSoftSampleRate = sr;
//	} else {
//		sr = 10;
//		this->m_nSoftSampleRate = sr;
//	}
//	//}
//
//	return true;
//}
//
