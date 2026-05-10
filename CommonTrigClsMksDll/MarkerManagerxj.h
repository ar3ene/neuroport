
#pragma once
#include "MarkerManager09File.h"

class AFX_EXT_CLASS CMarkerManagerxj  : public CMarkerManager09File
{
public:
	CMarkerManagerxj();
	virtual ~CMarkerManagerxj();
public:
	CDialog*	m_pDlgTrigManager;

public:
	CMarkerManagerxj& operator=(const CMarkerManagerxj& tm);
	int showTrigManager(CWnd* pView);
	static int setupTrgClsMks(CMarkerDataxj& trigB, TrigScanParam* pTrgSP);
	static int setupTrgClsMks1(CMarkerDataxj* pNewTrgclsMks);
};
