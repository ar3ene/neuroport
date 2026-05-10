// ListDigitalData01.cpp : implementation file
//

#include "stdafx.h"
//#include "PhDigitalDataDll.h"
#include "ListDigitalData01.h"
#include "resourcePhDigitalDataDll.h"


// CListDigitalData01

IMPLEMENT_DYNAMIC(CListDigitalData01, CListCtrl)
CListDigitalData01::CListDigitalData01()
: m_pnTotalPts(NULL)
, m_pDigitPtxj(NULL)
, m_sListPtName(_T("Digital Point"))
, m_nSelectPt(0)
, m_pDlgDigitDataManager(NULL)
, m_pDlgDigitPointEditor(NULL)
{
	this->m_pImageList16 = NULL;
	this->m_pImageList32 = NULL;
}

CListDigitalData01::~CListDigitalData01()
{
	if(this->m_pImageList16){
		delete this->m_pImageList16;
		this->m_pImageList16 = NULL;
	}
	if(this->m_pImageList32){
		delete this->m_pImageList32;
		this->m_pImageList32 = NULL;
	}


}


BEGIN_MESSAGE_MAP(CListDigitalData01, CListCtrl)
	ON_WM_CONTEXTMENU()
END_MESSAGE_MAP()



// CListDigitalData01 message handlers


int CListDigitalData01::initListIcons(unsigned int uIconShow, unsigned int uIconHide)
{
	CWinApp* pApp = (CWinApp *)::AfxGetApp( ); 
	this->m_pImageList32 = new CImageList();
	ASSERT(m_pImageList32 != NULL);    // serious allocation failure checking
	m_pImageList32->Create(32, 32, ILC_COLOR16, 0, 1);
	m_pImageList32->Add(pApp->LoadIcon(uIconShow));
	m_pImageList32->Add(pApp->LoadIcon(uIconHide));
	this->SetImageList(m_pImageList32,LVSIL_NORMAL);

	//for the smaller;
	this->m_pImageList16 = new CImageList();
	ASSERT(this->m_pImageList16);
	this->m_pImageList16->Create(16,16,ILC_COLOR16,0,1);
	m_pImageList16->Add(pApp->LoadIcon(uIconShow));
	m_pImageList16->Add(pApp->LoadIcon(uIconHide));
	this->SetImageList(this->m_pImageList16,LVSIL_SMALL);

	//fill columns;
	this->fillColumnVolumeItem();
	//this->SetExtendedStyle(LVS_EX_TRACKSELECT |LVS_EX_ONECLICKACTIVATE);
	this->SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_TRACKSELECT |LVS_EX_TWOCLICKACTIVATE);

	return true;
}

int CListDigitalData01::fillColumnVolumeItem(void)
{
	// Create the columns. 
	LVCOLUMN lvColumn;
    lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
    lvColumn.fmt = LVCFMT_LEFT;  
	lvColumn.cx = 80;
	int i;

	lvColumn.iSubItem =  9;
    lvColumn.pszText = _T("Label");//
	i = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem =  8;
    lvColumn.pszText = _T("Orientation Z");//
	i = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem =  7;
    lvColumn.pszText = _T("Orientation Y");//
	i = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem =  6;
    lvColumn.pszText = _T("Orientation X");//
	i = this->InsertColumn(0, &lvColumn);


	
	lvColumn.iSubItem =  5;
    lvColumn.pszText = _T("Position Z(mm)");//
	i = this->InsertColumn(0, &lvColumn);

	//	TRACE("column index:%d\n"), i);
	lvColumn.iSubItem =  4;
    lvColumn.pszText = _T("Position Y(mm)");//
	i = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem =  3;
    lvColumn.pszText = _T("Position X(mm)");//
	i = this->InsertColumn(0, &lvColumn);
	//TRACE("column index:%d\n"), i);

	lvColumn.iSubItem = 2;
    lvColumn.pszText = _T("Status");//
	i = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem = 1;
    lvColumn.pszText = _T("Index");//
	i = this->InsertColumn(0, &lvColumn);
	
	return true;
}

int CListDigitalData01::insertListDigitDataItem(const int i)
{
	if(!this->m_pDigitPtxj) return false;

	BOOL b = false;
	int id = 0,itm;
	CString s;
	s.Format(_T("%d"),i);
	itm = this->InsertItem(i, s,1);

	//TRACE(_T("index: %d  Insert Item: %d\n"), i, itm);
	if(itm == -1) return false;
	this->m_pDigitPtxj[i].m_nListID = itm;

	//******** latency;
	s.Format(_T("%d"),this->m_pDigitPtxj[i].m_bShow);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************
	s.Format(_T("%.4f"),this->m_pDigitPtxj[i].m_ptA.m_fLX);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************
	s.Format(_T("%.4f"),m_pDigitPtxj[i].m_ptA.m_fLY);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************
	s.Format(_T("%.4f"),m_pDigitPtxj[i].m_ptA.m_fLZ);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************
	s.Format(_T("%.4f"),m_pDigitPtxj[i].m_ptA.m_fRX);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************
	s.Format(_T("%.4f"),m_pDigitPtxj[i].m_ptA.m_fRY);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************
	s.Format(_T("%.4f"),m_pDigitPtxj[i].m_ptA.m_fRZ);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
	//*************
	if(this->m_pDigitPtxj[i].m_sLabel.IsEmpty()){
		s.Format(_T("%s %d"), this->m_sListPtName,i);
		this->m_pDigitPtxj[i].m_sLabel = s;
	}else{
		s = m_pDigitPtxj[i].m_sLabel;
	}
	id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
	return true;
}

int CListDigitalData01::upDateAllDigitPts(void)
{
	if((!this->m_pnTotalPts) || (!this->m_pDigitPtxj)) return false;
	//ASSERT(*this->m_pnTotalPts <= this->m_nMaxPts);
	if(!this->DeleteAllItems()){
		::AfxMessageBox(_T("Clean all items error"));
		return false;
	}
	for(int i=0; i < *this->m_pnTotalPts; i++){
		if(!this->insertListDigitDataItem(i)) return false;
	}

	return true;
}

void CListDigitalData01::OnContextMenu(CWnd* pWnd, CPoint point)
{
	//Show popup menu;
	CMenu menu;
	VERIFY(menu.LoadMenu(IDR_DIGIT_POINT_EDITOR));
	CMenu* pPopup = menu.GetSubMenu(0);//must call this;//The number is popup menu index;
	ASSERT(pPopup != NULL);
	/*
	if(this->m_bHideAllShowCurrent){
		pPopup->CheckMenuItem(IDRM_SHOW_DIPOLE_HIDE_ALL_SHOWCURRENT,MF_CHECKED);
	}else{
		pPopup->CheckMenuItem(IDRM_SHOW_DIPOLE_HIDE_ALL_SHOWCURRENT,MF_UNCHECKED);
	}
	*/
	pPopup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this);
	pPopup->DestroyMenu();
}
