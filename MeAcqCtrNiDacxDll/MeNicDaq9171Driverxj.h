#pragma once
#include "MeNicDaq9171Driver09Acq.h"
#include "..\CommonHardwareMesDll\AcqDriverxj.h"
#include "..\CommonHardwareMesDll\HardWareInfoxj.h"
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"

class  AFX_EXT_CLASS CMeNicDaq9171Driverxj : public CMeNicDaq9171Driver09Acq
{
public:
	CMeNicDaq9171Driverxj();
	~CMeNicDaq9171Driverxj();
public:
	CDialog* m_pDlgSetupNiDaq;

public:

	int setupAcg(CWnd* pView, CDialog* pDlgParent);

	int setCombSamplingRate(CComboBox& cmbSr);
	int showDlgNiDaqSetting(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData);
};

