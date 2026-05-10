// ListDigitTrack00.cpp : implementation file
//

#include "stdafx.h"
#include "ListDigitTrack00.h"
#include "DigitDataxj.h"

IMPLEMENT_DYNAMIC(CListDigitTrack00, CListCtrl)
CListDigitTrack00::CListDigitTrack00()
: m_pPtrArray(NULL)
, m_pDigitTrackFace9File(NULL)
, m_pbShowSelectRecord(NULL)
{
	this->m_cbfUpdateViewers = NULL;
	this->m_pImageList16 = NULL;
	this->m_pImageList32 = NULL;
}

CListDigitTrack00::~CListDigitTrack00()
{

}


BEGIN_MESSAGE_MAP(CListDigitTrack00, CListCtrl)
END_MESSAGE_MAP()



// CListDigitTrack00 message handlers


int CListDigitTrack00::initListIcons(void)
{
	CWinApp* pApp = (CWinApp *)::AfxGetApp( ); 
	this->m_pImageList32 = new CImageList();
	ASSERT(m_pImageList32 != NULL);    // serious allocation failure checking
	m_pImageList32->Create(32, 32, ILC_COLOR16, 0, 1);
	m_pImageList32->Add(pApp->LoadIcon(IDI_DIGITRACK_RECORD_HIDE));
	m_pImageList32->Add(pApp->LoadIcon(IDI_DIGITRACK_RECORD_SHOW));
	m_pImageList32->Add(pApp->LoadIcon(IDI_DIGITRACK_RECORD_READING_DATA));
	this->SetImageList(m_pImageList32,LVSIL_NORMAL);

	//for the smaller;
	this->m_pImageList16 = new CImageList();
	ASSERT(this->m_pImageList16);
	this->m_pImageList16->Create(16,16,ILC_COLOR16,0,1);
	m_pImageList16->Add(pApp->LoadIcon(IDI_DIGITRACK_RECORD_HIDE));
	m_pImageList16->Add(pApp->LoadIcon(IDI_DIGITRACK_RECORD_SHOW));
	m_pImageList16->Add(pApp->LoadIcon(IDI_DIGITRACK_RECORD_READING_DATA));
	this->SetImageList(this->m_pImageList16,LVSIL_SMALL);

	//fill columns;
	this->fillColumnItem();
	this->SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_TRACKSELECT |LVS_EX_TWOCLICKACTIVATE);

	return true;
}

int CListDigitTrack00::fillColumnItem(void)
{
	// Create the columns. 
	LVCOLUMN lvColumn;
    lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
    lvColumn.fmt = LVCFMT_LEFT;  
	lvColumn.cx = 80;
	int i;

	lvColumn.iSubItem =  6;
    lvColumn.pszText = _T("Notes");//
	i = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem =  5;
    lvColumn.pszText = _T("Operator");//
	i = this->InsertColumn(0, &lvColumn);

	//	TRACE("column index:%d\n"), i);
	lvColumn.iSubItem =  4;
    lvColumn.pszText = _T("Date");//
	i = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem =  3;
    lvColumn.pszText = _T("Type");//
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

int CListDigitTrack00::insertListDigitTrackItem(const int i)
{
	if(!this->m_pPtrArray) return false;
	if(this->m_pPtrArray->IsEmpty()) return false;
	if(this->m_pPtrArray->GetSize() <= i) return false;
	if(i < 0) return false;

	CDigitDataxj* pDD = (CDigitDataxj* )this->m_pPtrArray->GetAt(i);
	if(!pDD) return false;

	BOOL b = false;
	int id = 0,itm;
	CString s;
	s.Format(_T("%d"),i);
	if(pDD->m_bReadingData){
		itm = this->InsertItem(i,s,2);
	}else{
		if(pDD->m_bShowAllDigitizedData){
			itm = this->InsertItem(i, s,1);
		}else{
			itm = this->InsertItem(i, s,0);
		}
	}


	//TRACE("index: %d  Insert Item: %d\n"), i, itm);
	if(itm == -1) return false;
	pDD->m_nListID = itm;

	//******** status;
	s.Format(_T("%d"),pDD->m_bReadingData);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//********Type
	s.Format(_T("%d"),pDD->m_uDigitTrackType);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Date
	s.Format(_T("%s"),pDD->m_sDate);id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************Operator
	s = pDD->m_sOperator;id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************Notes;
	s = pDD->m_sNotes;id++;
	b = this->SetItem(itm, id, LVIF_TEXT, s,0, 0,0,0);
	if(!b){
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
	return true;
}

int CListDigitTrack00::updateAllDigitTracks(void)
{
	if(!this->m_pDigitTrackFace9File) return false;
	this->m_pPtrArray = &this->m_pDigitTrackFace9File->m_ptrADigitDataxj;
	if(!this->m_pPtrArray) return false;
	if(this->m_pPtrArray->IsEmpty()) return false;
	if(!this->DeleteAllItems()) return false;
	int n = this->m_pPtrArray->GetSize();
	for( int i=0; i < n; i++){
		this->insertListDigitTrackItem(i);
	}
	return false;
}
