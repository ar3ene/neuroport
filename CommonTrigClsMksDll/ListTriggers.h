#pragma once

#include "MarkerDataxj.h"

class CListTriggers : public CListCtrl
{
	DECLARE_DYNAMIC(CListTriggers)

public:
	CListTriggers();
	virtual ~CListTriggers();

protected:
	DECLARE_MESSAGE_MAP()

public:
	CMarkerData* m_pMarkData;
	CImageList *m_pImageList32;
	CImageList *m_pImageList16;

public:
	int initListTrigIcon(void);
	int initListColumn(void);
	int updateListTrigger(void);
	int insertTrigger(const int i, MarkTrigClass* pTrig);
	int setCurrentTrigger(int i);
	int findTrig4ListID(const int itm);
	int deleteSelectTriggers(void);

	afx_msg void OnTriggermDelete();
};


