#pragma once
#include "FaceAcqShow.h"
class  AFX_EXT_CLASS CFaceAcqShowxj : public CFaceAcqShow {
public:
	CFaceAcqShowxj();
	~CFaceAcqShowxj();
public:
	CDialog* m_pDlgAcqShowSetting;
	CDialog* m_pDlgImpedanceTopograph;

public:
	int showDlgAcqShowSetting(CMeAcqDataxj* pMegData, CAcqDrawxj* pAcqDraw, CWnd* pView);
	int showDlgImpedanceTopograph(CMeAcqDataxj* pMegData, CMeAcqTrialxj* pTrial,CDialog* pDlgDeve, CWnd* pView);
};

