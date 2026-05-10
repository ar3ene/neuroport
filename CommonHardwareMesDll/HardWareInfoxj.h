#pragma once
#include "HardWareInfo09File.h"

class  AFX_EXT_CLASS  CHardWareInfoxj : public CHardWareInfo09File
{
public:
	CHardWareInfoxj();
	~CHardWareInfoxj();
public:

	CDialog* m_pDlgAcqChnlManager;
public:
	static int setDigitizer(void* pDigitTrackFace);

public:
	int setup(CWnd* pView, CDialog* pDlgParent);
	int showDlgSnsManager(CWnd* pView, CDialog* pDlgParent);
};

