// ListBrainAreaPoint.cpp : implementation file
//

#include "stdafx.h"
#include "ListBrainAreaPoint.h"


// CListBrainAreaPoint

IMPLEMENT_DYNAMIC(CListBrainAreaPoint, CListCtrl)

CListBrainAreaPoint::CListBrainAreaPoint()
: m_pDlgParent(NULL)
{
	this->m_pBrainRegionFile = NULL;
	this->m_pImageList16 = NULL;
	this->m_pImageList32 = NULL;
	this->m_pView = NULL;
}

CListBrainAreaPoint::~CListBrainAreaPoint()
{
}


BEGIN_MESSAGE_MAP(CListBrainAreaPoint, CListCtrl)
END_MESSAGE_MAP()



// CListBrainAreaPoint message handlers


int CListBrainAreaPoint::fillColumnCtfBalFile()
{
	// Create the columns. 
	LVCOLUMN lvColumn;
	lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	lvColumn.fmt = LVCFMT_LEFT;
	lvColumn.cx = 90;

	lvColumn.iSubItem = 1;
	lvColumn.pszText = _T("ID");//
	int i = this->InsertColumn(0, &lvColumn);
	//	TRACE(_T("column index:%d\n"), i);

	lvColumn.iSubItem = 2;
	lvColumn.pszText = _T("Region");//
	i = this->InsertColumn(1, &lvColumn);

	lvColumn.iSubItem = 3;
	lvColumn.pszText = _T("Area");//
	i = this->InsertColumn(2, &lvColumn);

	lvColumn.iSubItem = 4;
	lvColumn.pszText = _T("X");//
	i = this->InsertColumn(3, &lvColumn);

	lvColumn.iSubItem = 5;
	lvColumn.pszText = _T("Y");//
	i = this->InsertColumn(4, &lvColumn);

	lvColumn.iSubItem = 6;
	lvColumn.pszText = _T("Z");//
	i = this->InsertColumn(5, &lvColumn);

	lvColumn.iSubItem = 7;
	lvColumn.pszText = _T("Range");//
	i = this->InsertColumn(6, &lvColumn);

	lvColumn.iSubItem = 8;
	lvColumn.pszText = _T("Label");//
	i = this->InsertColumn(7, &lvColumn);

	return true;
}

int CListBrainAreaPoint::findCtfBalFile(const int itm)
{
	if (!this->m_pBrainRegionFile) return -1;

	INT_PTR nTotal = this->m_pBrainRegionFile->m_paBrnPtLb.GetSize();
	for (INT_PTR i = 0; i< nTotal; i++) {
		ME_BRAIN_POINT_LABEL* pPl = (ME_BRAIN_POINT_LABEL*)m_pBrainRegionFile->m_paBrnPtLb.GetAt(i);
		if (!pPl) continue;

		if (itm == pPl->nList) {
			//	TRACE(_T("find Image:%s\n"), m_bmpShowInfo[i].m_sName);
			this->m_pBrainRegionFile->m_nPtSelect = i;
			return i;
		}
	}
	//	this->SetExtendedStyle(LVS_EX_TRACKSELECT |LVS_EX_ONECLICKACTIVATE);
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return -1;

}

int CListBrainAreaPoint::initBalFileListCtlIcon()
{
	CWinApp* pApp = (CWinApp *)::AfxGetApp();
	this->m_pImageList32 = new CImageList();
	ASSERT(m_pImageList32 != NULL);    // serious allocation failure checking
	m_pImageList32->Create(32, 32, ILC_COLOR16, 0, 1);
	m_pImageList32->Add(pApp->LoadIcon(IDICN_BRAIN_POINT_LABEL_HIDE));
	m_pImageList32->Add(pApp->LoadIcon(IDICN_BRAIN_AREA_LABEL_SHOW));
	this->SetImageList(m_pImageList32, LVSIL_NORMAL);

	//for the smaller;
	this->m_pImageList16 = new CImageList();
	ASSERT(this->m_pImageList16);
	this->m_pImageList16->Create(16, 16, ILC_COLOR16, 0, 1);
	this->m_pImageList16->Add(pApp->LoadIcon(IDICN_BRAIN_POINT_LABEL_HIDE));
	this->m_pImageList16->Add(pApp->LoadIcon(IDICN_BRAIN_AREA_LABEL_SHOW));
	this->SetImageList(this->m_pImageList16, LVSIL_SMALL);

	//fill columns;
	this->fillColumnCtfBalFile();
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);
	//this->SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_TRACKSELECT |LVS_EX_ONECLICKACTIVATE);

	return true;

}

int CListBrainAreaPoint::insertBalFile(const int i)
{
	if (!this->m_pBrainRegionFile) return false;
	if (i < 0) return false;
	if (i >= this->m_pBrainRegionFile->m_paBrnPtLb.GetSize()) return false;
	ME_BRAIN_POINT_LABEL* pBal = (ME_BRAIN_POINT_LABEL* )m_pBrainRegionFile->m_paBrnPtLb.GetAt(i);

	if (!pBal) {
		TRACE(_T("No Source Imaging data \n"), i);
		return false;
	}


	CString s;
	s.Format(_T("%d"),pBal->nIndex);
	int itm = this->InsertItem(i, s, 1);
	
	//TRACE(_T("index: %d  Insert Item: %d\n"), i, itm);
	if (itm == -1) return false;
	pBal->nList = itm;

	////check if current item;
	s = this->m_pBrainRegionFile->getLabel4BrainRegion(pBal->nBrainRegion);
	BOOL b = this->SetItem(itm, 1, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//display or not;
	s = this->m_pBrainRegionFile->getLabel4BrainArea(pBal->nBrainArea);
 	b = this->SetItem(itm, 2, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	s.Format(_T("%.3f"), pBal->dPoint[0]);
	b = this->SetItem(itm, 3, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	s.Format(_T("%.3f"), pBal->dPoint[1]);
	b = this->SetItem(itm, 4, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	s.Format(_T("%.3f"), pBal->dPoint[2]);
	b = this->SetItem(itm, 5, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	s.Format(_T("%.3f"), pBal->dPoint[3]);
	b = this->SetItem(itm, 6, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	s = pBal->sName;
	b = this->SetItem(itm, 7, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	return true;
}

int CListBrainAreaPoint::setCurrentBalFileIndex(const int i)
{
	if (!this->m_pBrainRegionFile) return false;
	//make sure it is displayed;

	 this->m_pBrainRegionFile->m_nPtSelect = i;

	 return true;

}




