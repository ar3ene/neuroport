#pragma once
//#include "..\MeAcqDataDllxj\MeAcqDataxj.h"
#include "HardWareInfoxj.h"
#include "resource.h"

class CListHdwrChnlGeom : public CListCtrl
{
	DECLARE_DYNAMIC(CListHdwrChnlGeom)

public:
	CListHdwrChnlGeom();
	virtual ~CListHdwrChnlGeom();

protected:
	DECLARE_MESSAGE_MAP()
public:
	CHardWareInfoxj* m_pHdwrInfo;
	CImageList* m_pImageList32;
	CImageList* m_pImageList16;
	CDialog* m_pDlgAcqChnlManager;

public:
	static void* m_pDigitTrackFace; //passed from AcqManager;
  
public:
	int initListSensorsIcon();
	int initListColumn();
	int insertListSensor(int i, CAcqChnlGeomxj* pChnlGeom);
	int updateListSensor();
public: //edit
	int GetRowFromPoint(CPoint &point, int *col) const;
	CEdit* EditSubLabel(int nItem, int nCol);

	void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	void OnEndLabelEdit(NMHDR* pNMHDR, LRESULT* pResult);
	void OnLButtonDown(UINT nFlags, CPoint point);

};

/*
	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;

*/


