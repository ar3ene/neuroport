// ListTrigMark.cpp : implementation file
//

#include "stdafx.h"
#include "ListTrigMark.h"


// CListTrigMark

IMPLEMENT_DYNAMIC(CListTrigMark, CListCtrl)

CListTrigMark::CListTrigMark()
: m_pStimTrig(NULL)
, m_pImageList32(NULL)
, m_pImageList16(NULL)
, m_pDlgTrigMark(NULL)
{

}

CListTrigMark::~CListTrigMark()
{
	if (this->m_pImageList16) {
		delete this->m_pImageList16;
		this->m_pImageList16 = NULL;
	}
	if (this->m_pImageList32) {
		delete this->m_pImageList32;
		this->m_pImageList32 = NULL;
	}
}


BEGIN_MESSAGE_MAP(CListTrigMark, CListCtrl)
END_MESSAGE_MAP()




int CListTrigMark::initListTrigIcon()
{
	CWinApp* pApp = (CWinApp *)::AfxGetApp();
	this->m_pImageList32 = new CImageList();
	ASSERT(m_pImageList32 != NULL);    // serious allocation failure checking
	m_pImageList32->Create(32, 32, ILC_COLOR16, 0, 1);
	m_pImageList32->Add(pApp->LoadIcon(IDI_ICON_ACQ_TRIG));
	this->SetImageList(m_pImageList32, LVSIL_NORMAL);

	//for the smaller;
	this->m_pImageList16 = new CImageList();
	ASSERT(this->m_pImageList16);
	this->m_pImageList16->Create(16, 16, ILC_COLOR16, 0, 1);
	this->m_pImageList16->Add(pApp->LoadIcon(IDI_ICON_ACQ_TRIG));
	this->SetImageList(this->m_pImageList16, LVSIL_SMALL);

	////fill columns;
	//this->initListColumn();
	//this->SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT | LVS_EX_TWOCLICKACTIVATE);

	return true;
	//this->SetExtendedStyle(LVS_EX_TRACKSELECT |LVS_EX_ONECLICKACTIVATE);

}

int CListTrigMark::initListColumn()
{
	// Create the columns. 
	LVCOLUMN lvColumn;
	int nCol;
	lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	lvColumn.fmt = LVCFMT_LEFT;
	lvColumn.cx = 86;


	lvColumn.iSubItem = 1;
	lvColumn.pszText = _T("Index");//
	nCol = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem = 2;
	lvColumn.pszText = _T("Name");//
	nCol = this->InsertColumn(1, &lvColumn);

	lvColumn.iSubItem = 3;
	lvColumn.pszText = _T("Source Type");//
	nCol = this->InsertColumn(2, &lvColumn);

	lvColumn.iSubItem = 4;
	lvColumn.pszText = _T("Pattern");//This will change according to vendor;
	nCol = this->InsertColumn(3, &lvColumn);

	lvColumn.iSubItem = 5;
	lvColumn.pszText = _T("Mask");//This will change according to vendor;
	nCol = this->InsertColumn(4, &lvColumn);

	lvColumn.iSubItem = 6;
	lvColumn.pszText = _T("Offset");//This will change according to vendor;
	nCol = this->InsertColumn(5, &lvColumn);

	lvColumn.iSubItem = 7;
	lvColumn.pszText = _T("Synchronize");//This will change according to vendor;
	nCol = this->InsertColumn(6, &lvColumn);

	lvColumn.iSubItem = 8;
	lvColumn.pszText = _T("Average");//This will change according to vendor;
	nCol = this->InsertColumn(7, &lvColumn);

	lvColumn.iSubItem = 9;
	lvColumn.pszText = _T("Avg Name");//This will change according to vendor;
	nCol = this->InsertColumn(8, &lvColumn);

	return true;
}

int CListTrigMark::updateListTrig()
{
	if (!this->DeleteAllItems()) {
		::AfxMessageBox(_T("Remove list item error"));
		return false;
	}

	if (!this->m_pStimTrig) return false;
	int nTrig = m_pStimTrig->m_pAryAcqTrgMk.GetSize();
	int nFindGeom = 0;
	for (int i = 0; i < nTrig; i++) {
		ACQ_TRIG_MARK* pTrig = (ACQ_TRIG_MARK*)m_pStimTrig->m_pAryAcqTrgMk.GetAt(i);
		if (!pTrig) continue;

		if (!this->insertListTrig(i, pTrig)) continue;
		nFindGeom++;
	}

	if (nFindGeom <= 0) return false;

	//correct select;
	if (m_pStimTrig->m_nCurrent < 0) {
		m_pStimTrig->m_nCurrent = 0;
	}
	if (m_pStimTrig->m_nCurrent >= nTrig) {
		m_pStimTrig->m_nCurrent = nTrig - 1;
	}
   

}

int CListTrigMark::insertListTrig(int i, ACQ_TRIG_MARK* pChnlGeom)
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
	pChnlGeom->nListId = itm;


	//******** name;  
	id++;
	s = pChnlGeom->sName;//  this->m_pMDTrial->getChannelName(i); 
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	id++;
	s = pChnlGeom->getTrigSrcType();//  this->m_pMDTrial->getChannelName(i); 
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************
	id++;
	s.Format(_T("%d"), pChnlGeom->uPattern);
 	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

 	id++;
	s.Format(_T("%d"), pChnlGeom->uMask);
 	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

 	id++;
	s.Format(_T("%d"), pChnlGeom->uOffset);
 	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
	//**********************//
	id++;
	if (pChnlGeom->bSynchronize) {//m_pMegData->isGoodChnl4Alltrials(i)) {
		s = "Enable Syn";
	} else {
		s = "Diable Sync";
	}
 	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
	//
	id++;
	if (pChnlGeom->bAverage) {//m_pMegData->isShowChnl4Alltrials(i)) {//m_pMDTrial->m_ppMDChannelxj[i]->m_bShow){
		s = "Enable Avr";
	} else {
		s = "Diable Avr";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	id++;
	s = pChnlGeom->sAvrgName;//  this->m_pMDTrial->getChannelName(i); 
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	return true;
}


