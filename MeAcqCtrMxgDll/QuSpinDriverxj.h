#pragma once
#include "QuSpinDriver09Acq.h"
class   AFX_EXT_CLASS CQuSpinDriverxj : public CQuSpinDriver09Acq {
public:
	CQuSpinDriverxj();
	~CQuSpinDriverxj();
public:
	CDialog* m_DlgSetupQuSpinMag;
public:
public:
	int showDlgQuspinSetting(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData);

	int setCombSamplingRate(CComboBox& cmbSr);

};

