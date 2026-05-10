#pragma once
#include "StimTrig09File.h"
#include "resource.h"

class CListTrigMark : public CListCtrl
{
	DECLARE_DYNAMIC(CListTrigMark)

public:
	CListTrigMark();
	virtual ~CListTrigMark();

protected:
	DECLARE_MESSAGE_MAP()
public:
	CStimTrig09File* m_pStimTrig;

	CImageList* m_pImageList32;
	CImageList* m_pImageList16;
	CDialog* m_pDlgTrigMark;

public:
	int insertListTrig(int i, ACQ_TRIG_MARK* pChnlGeom);
	int updateListTrig();
	int initListColumn();
	int initListTrigIcon();
};


