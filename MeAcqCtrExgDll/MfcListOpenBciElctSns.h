#pragma once

#include "ExgDriverBciOpen09Acq.h"
#include "resource.h"

class CMfcListOpenBciElctSns : public CMFCListCtrl
{
	DECLARE_DYNAMIC(CMfcListOpenBciElctSns)

public:
	CMfcListOpenBciElctSns();
	virtual ~CMfcListOpenBciElctSns();

protected:
	DECLARE_MESSAGE_MAP()
public:
	CExgDriverBciOpen09Acq* m_pDrvOpbci;
	CImageList *m_pImageList32;
	CImageList *m_pImageList16;
public:
	int initSrPortListCtlIcon();
	int fillColumnSrPortItem();
	int findSrPortItem(const int itm);
	int insertSrPortItem(const int i);
	int updateItemData(const int i);

public:
	virtual COLORREF OnGetCellBkColor(int nRow, int nColumn);
	virtual COLORREF OnGetCellTextColor(int nRow, int nColumn);

};


