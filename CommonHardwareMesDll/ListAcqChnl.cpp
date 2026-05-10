// ListAcqChnl.cpp : implementation file
//

#include "stdafx.h"
#include "ListAcqChnl.h"
#include "InPlaceEditOpm.h"

void* CListHdwrChnlGeom::m_pDigitTrackFace = NULL;

IMPLEMENT_DYNAMIC(CListHdwrChnlGeom, CListCtrl)

CListHdwrChnlGeom::CListHdwrChnlGeom()
: m_pHdwrInfo(NULL)
, m_pImageList32(NULL)
, m_pImageList16(NULL)
, m_pDlgAcqChnlManager(NULL)
{

}

CListHdwrChnlGeom::~CListHdwrChnlGeom()
{

	if (this->m_pImageList16) {
		delete this->m_pImageList16;
		this->m_pImageList16 = NULL;
	}
	if (this->m_pImageList32) {
		delete this->m_pImageList32;
		this->m_pImageList32 = NULL;
	}

	//m_pDigitTrackFace = NULL; //passed from the AcqManager;
}


BEGIN_MESSAGE_MAP(CListHdwrChnlGeom, CListCtrl)
END_MESSAGE_MAP()



// CListHdwrChnlGeom message handlers

int CListHdwrChnlGeom::initListSensorsIcon()
{
	CWinApp* pApp = (CWinApp *)::AfxGetApp();
	this->m_pImageList32 = new CImageList();
	ASSERT(m_pImageList32 != NULL);    // serious allocation failure checking
	m_pImageList32->Create(32, 32, ILC_COLOR16, 0, 1);
	m_pImageList32->Add(pApp->LoadIcon(IDI_ICON_SENSOR16));
	this->SetImageList(m_pImageList32, LVSIL_NORMAL);

	//for the smaller;
	this->m_pImageList16 = new CImageList();
	ASSERT(this->m_pImageList16);
	this->m_pImageList16->Create(16, 16, ILC_COLOR16, 0, 1);
	this->m_pImageList16->Add(pApp->LoadIcon(IDI_ICON_SENSOR16));
	this->SetImageList(this->m_pImageList16, LVSIL_SMALL);

	////fill columns;
	//this->initListColumn();
	//this->SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT | LVS_EX_TWOCLICKACTIVATE);

	return true;
	//this->SetExtendedStyle(LVS_EX_TRACKSELECT |LVS_EX_ONECLICKACTIVATE);

}

int CListHdwrChnlGeom::initListColumn()
{
	// Create the columns. 
	LVCOLUMN lvColumn;
	int nCol;
	lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	lvColumn.fmt = LVCFMT_LEFT;


	lvColumn.cx = 60;
	lvColumn.iSubItem = 1;
	lvColumn.pszText = _T("Index");//
	nCol = this->InsertColumn(0, &lvColumn);

	lvColumn.cx = 120;
	lvColumn.iSubItem = 2;
	lvColumn.pszText = _T("Geom Type");//
	nCol = this->InsertColumn(1, &lvColumn);

 	lvColumn.cx = 60;
	lvColumn.iSubItem = 3;
	lvColumn.pszText = _T("Enable");//
	nCol = this->InsertColumn(2, &lvColumn);
 
 	lvColumn.cx = 60;
	lvColumn.iSubItem = 4;
	lvColumn.pszText = _T("Bad");//This will change according to vendor;
	nCol = this->InsertColumn(3, &lvColumn);

 	lvColumn.cx = 60;
	lvColumn.iSubItem = 5;
	lvColumn.pszText = _T("Show");//This will change according to vendor;
	nCol = this->InsertColumn(4, &lvColumn);

	//grade, position, orientation
 	lvColumn.cx = 60;
 	lvColumn.iSubItem = 6;
	lvColumn.pszText = _T("Grad");//This will change according to vendor;
	nCol = this->InsertColumn(5, &lvColumn);

	lvColumn.cx = 166;
  	lvColumn.iSubItem = 7;
	lvColumn.pszText = _T("Position");//This will change according to vendor;
	nCol = this->InsertColumn(6, &lvColumn);

	lvColumn.cx = 166;
   	lvColumn.iSubItem = 8;
	lvColumn.pszText = _T("Orientation");//This will change according to vendor;
	nCol = this->InsertColumn(7, &lvColumn);

	return true;
}

int CListHdwrChnlGeom::updateListSensor()
{
	if (!this->DeleteAllItems()) {
		::AfxMessageBox(_T("Remove list item error"));
		return false;
	}

	 if (!this->m_pHdwrInfo) return false;
	 int nGeom = m_pHdwrInfo->m_chnlGeomAry.Size();// m_pChnlGeom.GetSize();
	int nFindGeom = 0;
	for (int i = 0; i < nGeom; i++) {
		//CAcqChnlGeomxj* pGeom = (CAcqChnlGeomxj* )m_pHdwrInfo->m_chnlGeomAry.m_pChnlGeom.GetAt(i);
		if (!m_pHdwrInfo->m_chnlGeomAry[i]) continue;
		if (!this->insertListSensor(i, m_pHdwrInfo->m_chnlGeomAry[i])) continue;
		nFindGeom++;
   	}

	if (nFindGeom <= 0) return false;

	//correct select;
	if (m_pHdwrInfo->m_nChnlCrnt < 0) {
		m_pHdwrInfo->m_nChnlCrnt = 0;
	}
	if (m_pHdwrInfo->m_nChnlCrnt >= nGeom){
		m_pHdwrInfo->m_nChnlCrnt = nGeom - 1;
	}

	return true;
	//__int64 nSample;
	//CMeAcqTrialxj *pMDTrial;
	//nCurntT = this->m_pMegData->getCurntTrialCSD(&nChannel, &nSample, &pMDTrial);
	//if ((nSample <= 0) || (nChannel <= 0) || (NULL == pMDTrial) || (nCurntT < 0)) {
	//	CString s;
	//	s.Format(_T("Data error: sample%I64d channel:%d!"), nSample, nChannel);
	//	::AfxMessageBox(s);
	//}
	//ASSERT(pMDTrial);
	//this->m_pMDTrial = pMDTrial;
	//CMeAcgChannelxj **chdt = this->m_pMDTrial->m_ppMDChannelxj; ASSERT(chdt);

}

int CListHdwrChnlGeom::insertListSensor(int i, CAcqChnlGeomxj* pChnlGeom)
{

	//
	//CMeAcgChannelxj* pChnl = m_pMDTrial->getChannel(i);
	if (!pChnlGeom) return false;

	//this->m_nTotalChnl++;
	int id = 0;
	bool b = true;
	CString s;
	s.Format(_T("%d"), i + 1);// s.Format(_T("%d(%d)"), m_nTotalChnl, i + 1);//zero based index
	int itm = this->InsertItem(i, s, 0);
	if (itm == -1) return false;

	//keep itm;
	pChnlGeom->nListID = itm;
 

	//******** name;  
	id++;
	s = pChnlGeom->getGeomName();//  this->m_pMDTrial->getChannelName(i); 
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	//*************
	id++;
	if (pChnlGeom->bEnable) {
		s = _T("Enable");
	} else {
		s = _T("Disable");
	}
	//s = pChnl->chnlType2Name(-1);
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
 

	//**********************//
	id++;
	if (pChnlGeom->bBad){//m_pMegData->isGoodChnl4Alltrials(i)) {
		s = "Bad";
	} else {
		s = "Good";
	}

	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
	//
	id++;
	if (pChnlGeom->bShow){//m_pMegData->isShowChnl4Alltrials(i)) {//m_pMDTrial->m_ppMDChannelxj[i]->m_bShow){
		s = "Show";
	} else {
		s = "Hide";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//sensor gradient,  position and orientation (MEG has gradient;
 	id++;
	if (pChnlGeom->getGradient() < 0) {//no gradient
		s = "N/A";
	} else {
		s.Format(_T("Grad:%d"), pChnlGeom->getGradient());
	}
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	double dLxyzOxyz[6] = { 0 };
	int r = pChnlGeom->getPosOrn(dLxyzOxyz);
	id++;
	if (!r) {//no gradient
		s = "N/A";
	} else {
		s.Format(_T("%0.3f  %0.3f  %0.3f"), dLxyzOxyz[0], dLxyzOxyz[1], dLxyzOxyz[2]);
	}
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	id++;
	if (!r) {//no gradient
		s = "N/A";
	} else {
		s.Format(_T("%0.3f  %0.3f  %0.3f"), dLxyzOxyz[3], dLxyzOxyz[4], dLxyzOxyz[5]);
	}
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	return true;
}

int CListHdwrChnlGeom::GetRowFromPoint(CPoint &point, int *col) const
{
	int column = 0;
	int row = HitTest(point, NULL);

	if (col) *col = 0;

	// Make sure that the ListView is in LVS_REPORT 
	if ((GetWindowLong(m_hWnd, GWL_STYLE) & LVS_TYPEMASK) != LVS_REPORT) {
		return row;
	}

	// Get the top and bottom row visible   
	row = GetTopIndex();
	int bottom = row + GetCountPerPage();

	if (bottom > GetItemCount()) {
		bottom = GetItemCount();
	}

	// Get the number of columns    
	CHeaderCtrl* pHeader = (CHeaderCtrl*)GetDlgItem(0);
	int nColumnCount = pHeader->GetItemCount();

	// Loop through the visible rows    
	for (; row <= bottom; row++) {
		// Get bounding rectangle of item and check whether point falls in it.
		CRect rect;
		GetItemRect(row, &rect, LVIR_BOUNDS);

		if (rect.PtInRect(point)) {
			// Find the column      
			for (column = 0; column < nColumnCount; column++) {
				int colwidth = GetColumnWidth(column);

				if (point.x >= rect.left && point.x <= (rect.left + colwidth)) {
					if (col) *col = column;
					return row;
				}

				rect.left += colwidth;
			}
		}
	}

	return -1;
}

CEdit* CListHdwrChnlGeom::EditSubLabel(int nItem, int nCol)
{
	// The returned pointer should not be saved, make sure item visible
	if (!EnsureVisible(nItem, TRUE)) return NULL;

	// Make sure that column number is valid    
	CHeaderCtrl* pHeader = (CHeaderCtrl*)GetDlgItem(0);
	int nColumnCount = pHeader->GetItemCount();
	if (nCol >= nColumnCount || GetColumnWidth(nCol) < 5) return NULL;

	// Get the column offset        
	int offset = 0;
	for (int i = 0; i < nCol; i++) {
		offset += GetColumnWidth(i);
	}

	CRect rect;
	GetItemRect(nItem, &rect, LVIR_BOUNDS);

	// Scroll horizontally if we need to expose the column  
	CRect rcClient;
	GetClientRect(&rcClient);

	if (offset + rect.left < 0 || offset + rect.left > rcClient.right) {
		CSize size;
		size.cx = offset + rect.left;
		size.cy = 0;
		Scroll(size);
		rect.left -= size.cx;
	}

	// Get Column alignment 
	LV_COLUMN lvcol;
	lvcol.mask = LVCF_FMT;
	GetColumn(nCol, &lvcol);
	DWORD dwStyle;

	if ((lvcol.fmt&LVCFMT_JUSTIFYMASK) == LVCFMT_LEFT) {
		dwStyle = ES_LEFT;
	} else if ((lvcol.fmt&LVCFMT_JUSTIFYMASK) == LVCFMT_RIGHT) {
		dwStyle = ES_RIGHT;
	} else {
		dwStyle = ES_CENTER;
	}

	rect.left += offset + 4;
	rect.right = rect.left + GetColumnWidth(nCol) - 3;

	if (rect.right > rcClient.right) {
		rect.right = rcClient.right;
	}

	dwStyle |= WS_BORDER | WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL;

	CEdit *pEdit = new CInPlaceEditChnl(nItem, nCol, GetItemText(nItem, nCol));
	pEdit->Create(dwStyle, rect, this, IDC_LIST_CHANNELS);

	return pEdit;
}

// Handle the horizontal scroll messages
void CListHdwrChnlGeom::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	if (GetFocus() != this) SetFocus();
	CListCtrl::OnHScroll(nSBCode, nPos, pScrollBar);
}

// Handle the vertical scroll messages
void CListHdwrChnlGeom::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	if (GetFocus() != this) SetFocus();
	CListCtrl::OnVScroll(nSBCode, nPos, pScrollBar);
}

// Handle the end of the label edit
void CListHdwrChnlGeom::OnEndLabelEdit(NMHDR* pNMHDR, LRESULT* pResult)
{
	LV_DISPINFO *plvDispInfo = (LV_DISPINFO *)pNMHDR;

	LV_ITEM	*plvItem = &plvDispInfo->item;

	if (plvItem->pszText != NULL) {
		SetItemText(plvItem->iItem, plvItem->iSubItem, plvItem->pszText);
	}

	*pResult = FALSE;
}

void CListHdwrChnlGeom::OnLButtonDown(UINT nFlags, CPoint point)
{
	int index;
	CListCtrl::OnLButtonDown(nFlags, point);

	ModifyStyle(0, LVS_EDITLABELS);

	int colnum;

	if ((index = GetRowFromPoint(point, &colnum)) != -1) {
		UINT flag = LVIS_FOCUSED;

		if ((GetItemState(index, flag) & flag) == flag /*&& colnum == 2*/) {
			// Add check for LVS_EDITLABELS         
			if (GetWindowLong(m_hWnd, GWL_STYLE) & LVS_EDITLABELS) {
				EditSubLabel(index, colnum);
			}
		} else {
			SetItemState(index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
		}
	}
}