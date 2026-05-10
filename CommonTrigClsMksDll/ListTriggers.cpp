// ListTriggers.cpp : implementation file
//

#include "stdafx.h"
#include "ListTriggers.h"
#include "Resource.h"


// CListTriggers

IMPLEMENT_DYNAMIC(CListTriggers, CListCtrl)

CListTriggers::CListTriggers()
{
   this->m_pMarkData = NULL;
   this->m_pImageList16 = NULL;
   this->m_pImageList32 = NULL;
}

CListTriggers::~CListTriggers()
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


BEGIN_MESSAGE_MAP(CListTriggers, CListCtrl)
	ON_COMMAND(ID_TRIGGERM_DELETE, &CListTriggers::OnTriggermDelete)
END_MESSAGE_MAP()



// CListTriggers message handlers



int CListTriggers::initListTrigIcon(void)
{
	CWinApp* pApp = (CWinApp *)::AfxGetApp( ); 
	this->m_pImageList32 = new CImageList();
	ASSERT(m_pImageList32 != NULL);    // serious allocation failure checking
	m_pImageList32->Create(32, 32, ILC_COLOR16, 0, 1);
	m_pImageList32->Add(pApp->LoadIcon(IDI_ICON_TRIG16));
	this->SetImageList(m_pImageList32,LVSIL_NORMAL);

	//for the smaller;
	this->m_pImageList16 = new CImageList();
	ASSERT(this->m_pImageList16);
	this->m_pImageList16->Create(16,16,ILC_COLOR16,0,1);
	this->m_pImageList16->Add(pApp->LoadIcon(IDI_ICON_TRIG16));
	this->SetImageList(this->m_pImageList16,LVSIL_SMALL);

	//fill columns;
	this->initListColumn();
	this->SetExtendedStyle(LVS_EX_TRACKSELECT |LVS_EX_ONECLICKACTIVATE);
	//this->SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_TRACKSELECT |LVS_EX_TWOCLICKACTIVATE);

	return true;
}

int CListTriggers::initListColumn(void)
{
	// Create the columns. 
	LVCOLUMN lvColumn;
    lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
    lvColumn.fmt = LVCFMT_LEFT;  
	lvColumn.cx = 86;
	int i;

	lvColumn.iSubItem =  1;
    lvColumn.pszText = _T("ID");//This will change according to vendor;
	i = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem =  2;
    lvColumn.pszText = _T("Trial");//This will change according to vendor;
	i = this->InsertColumn(1, &lvColumn);

	lvColumn.iSubItem =  3;
    lvColumn.pszText = _T("STime B(ms)");//This will change according to vendor;
	i = this->InsertColumn(2, &lvColumn);

	lvColumn.iSubItem =  4;
    lvColumn.pszText = _T("STime E(ms)");//This will change according to vendor;
	i = this->InsertColumn(3, &lvColumn);

	lvColumn.iSubItem =  5;
    lvColumn.pszText = _T("Point B");//This will change according to vendor;
	i = this->InsertColumn(4, &lvColumn);

	lvColumn.iSubItem =  6;
    lvColumn.pszText = _T("Point E");//This will change according to vendor;
	i = this->InsertColumn(5, &lvColumn);

	return true;
}

int CListTriggers::updateListTrigger(void)
{
	this->DeleteAllItems();
	if(!this->m_pMarkData) return false;

	int nTS = this->m_pMarkData->m_aMk.GetSize();
	for(int i=0; i < nTS; i++){
		MarkTrigClass* pTrig = (MarkTrigClass* )this->m_pMarkData->m_aMk.GetAt(i);
		if(!pTrig) continue;
		if(!this->insertTrigger(i,pTrig)) return false;
	}

	return true;
}

int CListTriggers::insertTrigger(const int i, MarkTrigClass* pTrig)
{
	if(!pTrig) return false;

	CString s;
	s.Format(_T("%d"),1+i);//change 0-based index to number;
	const int itm = this->InsertItem(i,s,0);
	pTrig->nID = itm;

 	s.Format(_T("%d"),pTrig->nTrial);
 	BOOL b = this->SetItem(itm, 1, LVIF_TEXT,  (LPCTSTR)s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

  	//check if current item;
	s.Format(_T("%f"),pTrig->dTime2SyncPntBC);
 	b = this->SetItem(itm, 2, LVIF_TEXT,  (LPCTSTR)s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//display or not;
	s.Format(_T("%f"),pTrig->dTime2SyncPntE);
	b = this->SetItem(itm, 3, LVIF_TEXT, (LPCTSTR)s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
   	//check if current item;
	s.Format(_T("%I64d"),pTrig->uIndexBC);
 	b = this->SetItem(itm, 4, LVIF_TEXT,  (LPCTSTR)s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

   	//check if current item;
	s.Format(_T("%I64d"),pTrig->uIndexE);
 	b = this->SetItem(itm, 5, LVIF_TEXT,  (LPCTSTR)s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	return true;
}

int CListTriggers::setCurrentTrigger(int i)
{
	if(this->m_pMarkData){
		this->m_pMarkData->setCurrentTrig(i);
	}
	return true;
}

void CListTriggers::OnTriggermDelete()
{
	if(this->m_pMarkData){
		this->m_pMarkData->deleteMarker(-1);
		this->updateListTrigger();
	}
}

int CListTriggers::findTrig4ListID(const int itm)
{
	if(!this->m_pMarkData) return -1;

	int nTS = this->m_pMarkData->m_aMk.GetSize();
	for(int i=0; i < nTS; i++){
		MarkTrigClass* pTrig = (MarkTrigClass* )this->m_pMarkData->m_aMk.GetAt(i);
		if(!pTrig) continue;
		if(itm == pTrig->nID){
			this->m_pMarkData->setCurrentTrig(i);
			return i;
		}
	}

	return -1;
}

int CListTriggers::deleteSelectTriggers(void)
{
	if(!this->m_pMarkData) return false;
	UINT is = 0;
	int nTS = this->m_pMarkData->m_aMk.GetSize();
	for(int i=0; i < nTS; i++){
		MarkTrigClass* pTrig = (MarkTrigClass* )this->m_pMarkData->m_aMk.GetAt(i);
		if(!pTrig) continue;
		if(LVIS_SELECTED  == this->GetItemState(pTrig->nID, LVIS_SELECTED)){
			this->m_pMarkData->deleteMarker(i);
			nTS = this->m_pMarkData->m_aMk.GetSize();
			i--;
 		}
	}
 	
	return this->updateListTrigger();
}
