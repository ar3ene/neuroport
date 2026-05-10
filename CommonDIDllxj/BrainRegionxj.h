#pragma once
#include "BrainRegion09File.h"
class AFX_EXT_CLASS  CBrainRegionxj : public CBrainRegion09File {
public:
	CBrainRegionxj();
	~CBrainRegionxj();
public:
	CDialog *m_pDlgBrainPointLabel;


public:
	int showDlgBrainAreaPointManager(CWnd* pView, double* pMsiX, double* pMsiY,double* pMsiZ);
};

