// ListAcqElectrode.cpp : implementation file
//

#include "stdafx.h"
#include "ListAcqElectrode.h"


// CListAcqElectrode

IMPLEMENT_DYNAMIC(CListAcqElectrode, CListCtrl)

CListAcqElectrode::CListAcqElectrode()
: m_nTotalListElectrode(0)
, m_nSelectElectrodeChnlID(-1)
, m_bShowEEGonly(false)
, m_bEegSnsor(0)
, m_pDlgEegManager(NULL)
, m_bVisible(0)
, m_bIeeg(0)
, m_bSeeg(0)
{

	this->m_pImageList16 = NULL;
	this->m_pImageList32 = NULL;
	this->m_pMegData = NULL;
	this->m_pMDTrial = NULL;

}

CListAcqElectrode::~CListAcqElectrode()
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


BEGIN_MESSAGE_MAP(CListAcqElectrode, CListCtrl)
END_MESSAGE_MAP()





int CListAcqElectrode::initListElectrodeIcon()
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

	//fill columns;
	this->initListColumn();
	this->SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT | LVS_EX_TWOCLICKACTIVATE);

	return true;
	//this->SetExtendedStyle(LVS_EX_TRACKSELECT |LVS_EX_ONECLICKACTIVATE);

}

int CListAcqElectrode::initListColumn()
{
	// delete old   columns. 
	if (this->GetHeaderCtrl()) {
		int nColumn = this->GetHeaderCtrl()->GetItemCount();
		for (int c = 0; c < nColumn; c++) {
			this->DeleteColumn(0);//be careful, it is 0, not c;
		}
	}

	// Create the columns. 
	LVCOLUMN lvColumn;
	lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	lvColumn.fmt = LVCFMT_LEFT;
	lvColumn.cx = 86;
	int i;

	lvColumn.iSubItem = 1;
	lvColumn.pszText = _T("Index");//
	i = this->InsertColumn(0, &lvColumn);

	lvColumn.iSubItem = 2;
	lvColumn.pszText = _T("Name");//
	i = this->InsertColumn(1, &lvColumn);


	lvColumn.iSubItem = 3;
	lvColumn.pszText = _T("X(mm)");//
	i = this->InsertColumn(2, &lvColumn);

	lvColumn.iSubItem = 4;
	lvColumn.pszText = _T("Y(mm)");//
	i = this->InsertColumn(3, &lvColumn);


	lvColumn.iSubItem = 5;
	lvColumn.pszText = _T("Z(mm)");//
	i = this->InsertColumn(4, &lvColumn);



	lvColumn.iSubItem = 6;
	lvColumn.pszText = _T("Impedance");//
	i = this->InsertColumn(5, &lvColumn);

	lvColumn.iSubItem = 7;
	lvColumn.pszText = _T("Type");//
	i = this->InsertColumn(6, &lvColumn);

	//lvColumn.iSubItem = 9;
	//lvColumn.pszText = _T("State");//This will change according to vendor;
	//i = this->InsertColumn(0, &lvColumn);

	//
	//lvColumn.iSubItem = 10;
	//lvColumn.pszText = _T("Show");//This will change according to vendor;
	//i = this->InsertColumn(0, &lvColumn);

	//	TRACE(_T("column index:%d\n"), i);
	//TRACE(_T("column index:%d\n"), i);


	return true;
}

int CListAcqElectrode::updateListElectrode()
{

	if (!this->DeleteAllItems()) {
		::AfxMessageBox(_T("Remove list item error"));
		return false;
	}

	if (!this->m_pMegData) return false;
	int nChannel, nCurntT;
	__int64 nSample;
	CMeAcqTrialxj *pMDTrial;
	nCurntT = this->m_pMegData->getCurntTrialCSD(&nChannel, &nSample, &pMDTrial);
	if ((nSample <= 0) || (nChannel <= 0) || (NULL == pMDTrial) || (nCurntT < 0)) {
		CString s;
		s.Format(_T("Data error: sample%I64d channel:%d!"), nSample, nChannel);
		::AfxMessageBox(s);
	}
	ASSERT(pMDTrial);
	this->m_pMDTrial = pMDTrial;
	CMeAcgChannelxj **ppChnl = this->m_pMDTrial->m_ppMDChannelxj;
	if (!ppChnl) return false;

	this->m_nTotalListElectrode = 0;
	int bfirst = true, nCurrentID = -1;
	for (int i = 0; i < nChannel; i++) {
		if (!ppChnl[i])	return false;
		ppChnl[i]->m_nEegListID = -1;  //reset;

		if (m_bShowEEGonly) {
			if (!ppChnl[i]->isEEGChannel()) continue;
		}
		if (m_bEegSnsor) {
			if (!ppChnl[i]->isEEGMeasureChannel()) continue;
		}
		if (m_bVisible) {
			if (!m_pMegData->isShowChnl4Alltrials(i)) continue;
		}
		if (m_bIeeg) {
			if (!ppChnl[i]->isIeegChannel()) continue;
		}
		if (m_bSeeg) {
			if (!ppChnl[i]->isSeegChannel()) continue;
		}


		if (!this->insertListElectrode(ppChnl[i], i)) return false;

		if (bfirst) {
			if ((m_nSelectElectrodeChnlID < i) || (m_nSelectElectrodeChnlID >= nChannel)) {
				m_nSelectElectrodeChnlID = i;
				m_pMDTrial->setCurrentChannel(i);
			}
			bfirst = false;
		}
		nCurrentID = i;
	}

	if (m_nTotalListElectrode > 0) {
		if (m_nSelectElectrodeChnlID > nCurrentID) {
			m_nSelectElectrodeChnlID = nCurrentID;
			m_pMDTrial->setCurrentChannel(nCurrentID);
		}
	} else {
		AfxMessageBox(_T("No EEG channel/electrode!?"));
		return false;
	}

	return true;

}

int CListAcqElectrode::insertListElectrode(CMeAcgChannelxj* pChnl, int i)
{
	CEEGelectrodexj* pElectrode = pChnl->getEegElectrode(false);
	if (pElectrode) {

		this->m_nTotalListElectrode++;
		CString s;

		s.Format(_T("%d(%d)"), m_nTotalListElectrode, i);// +1);//zero based index
		int itm = this->InsertItem(i, s, 0);
		if (itm == -1) return false;

		//keep itm;
		pChnl->m_nEegListID = itm;
		//if (!this->m_pMDTrial->setSensorListID(i, itm)){
		//	return false;
		//}

		int id = 0;
		bool b = true;
		//******** name;
		s = pChnl->m_sNameShow; id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		//************* position x,y and z;
		double x, y, z;
		pElectrode->getElectrodePositionD(x, y, z);

		s.Format(_T("%.4f"), x); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		//*************
		s.Format(_T("%.4f"), y); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		//*************
		s.Format(_T("%.4f"), z); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		//*************
		s.Format(_T("%.4f"), pElectrode->m_dEEGImpedance); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		s = pChnl->getChannelTypeName(); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}
		return true;

	} else {

		this->m_nTotalListElectrode++;
		CString s;

		s.Format(_T("%d(%d)"), m_nTotalListElectrode, i + 1);//zero based index
		int itm = this->InsertItem(i, s, 0);
		if (itm == -1) return false;

		//keep itm;
		pChnl->m_nEegListID = itm;
		//if (!this->m_pMDTrial->setSensorListID(i, itm)){
		//	return false;
		//}

		int id = 0;
		bool b = true;
		//******** name;
		s = pChnl->m_sNameShow; id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		//************* position x,y and z;
		double x = 0, y = 0, z = 0;

		s.Format(_T("%.4f"), x); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		//*************
		s.Format(_T("%.4f"), y); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		//*************
		s.Format(_T("%.4f"), z); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		//*************
		s.Format(_T("%.4f"), 0); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}

		s = pChnl->getChannelTypeName(); id++;
		b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
		if (!b) {
			TRACE(_T("Set sub item 1 failed \n"));
			return false;
		}
		return true;

	}

}



