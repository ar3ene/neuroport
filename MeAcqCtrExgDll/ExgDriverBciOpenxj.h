#pragma once
#include "ExgDriverBciOpen09Acq.h"

class   AFX_EXT_CLASS CExgDriverBciOpenxj : public CExgDriverBciOpen09Acq {
public:
	CExgDriverBciOpenxj();
	~CExgDriverBciOpenxj();
public:
	CDialog* m_pDlgSetupOpenBci;

public:
 	int showDlgOpenBciSetting(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData);

	int setCombSamplingRate(CComboBox& cmbSr);
};

