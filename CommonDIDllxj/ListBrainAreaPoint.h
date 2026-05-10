#pragma once
#include "BrainRegion09File.h"
#include "resourceCommonDIDllxj.h"

class CListBrainAreaPoint : public CListCtrl
{
	DECLARE_DYNAMIC(CListBrainAreaPoint)

public:
	CListBrainAreaPoint();
	virtual ~CListBrainAreaPoint();

protected:
	DECLARE_MESSAGE_MAP()
public:
	CBrainRegion09File* m_pBrainRegionFile;
	CWnd*	m_pView;
	CImageList *m_pImageList32;
	CImageList *m_pImageList16;
	CDialog* m_pDlgParent;

public:
	int initBalFileListCtlIcon();
	int findCtfBalFile(const int itm);
	int fillColumnCtfBalFile();
	int setCurrentBalFileIndex(const int i);
	int insertBalFile(const int i);


};


