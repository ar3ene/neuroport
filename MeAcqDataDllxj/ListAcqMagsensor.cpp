// ListAcqMagsensor.cpp : implementation file
//

#include "stdafx.h"
#include "ListAcqMagsensor.h"


// CListAcqMagsensor

IMPLEMENT_DYNAMIC(CListAcqMagsensor, CListCtrl)

CListAcqMagsensor::CListAcqMagsensor()
: m_pBShowGood(NULL)
, m_pBShowMEGSnsr(NULL)
, m_nTotalListSns(0)
, m_pBShowShowedInWaveform(NULL)
, m_nSelectMegSnsChnlID(0)
{
	this->m_pImageList16 = NULL;
	this->m_pImageList32 = NULL;
	this->m_pMegData = NULL;
	this->m_pMDTrial = NULL;
	this->m_bShowMeasuredSensors = true;

}

CListAcqMagsensor::~CListAcqMagsensor()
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


BEGIN_MESSAGE_MAP(CListAcqMagsensor, CListCtrl)
END_MESSAGE_MAP()



// CListAcqMagsensor message handlers


int CListAcqMagsensor::initListSensorsIcon()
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

int CListAcqMagsensor::initListColumn()
{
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
	//TRACE(_T("column index:%d\n"), i);

	//	TRACE(_T("column index:%d\n"), i);
	lvColumn.iSubItem = 4;
	lvColumn.pszText = _T("Y(mm)");//
	i = this->InsertColumn(3, &lvColumn);

	lvColumn.iSubItem = 5;
	lvColumn.pszText = _T("Z(mm)");//
	i = this->InsertColumn(4, &lvColumn);

	lvColumn.iSubItem = 6;
	lvColumn.pszText = _T("Gain");//
	i = this->InsertColumn(5, &lvColumn);

	lvColumn.iSubItem = 7;
	lvColumn.pszText = _T("Impedance");//
	i = this->InsertColumn(6, &lvColumn);

	lvColumn.iSubItem = 8;
	lvColumn.pszText = _T("Filter");//This will change according to vendor;
	i = this->InsertColumn(7, &lvColumn);


	lvColumn.iSubItem = 9;
	lvColumn.pszText = _T("State");//This will change according to vendor;
	i = this->InsertColumn(8, &lvColumn);

	lvColumn.iSubItem = 10;
	lvColumn.pszText = _T("Show");//This will change according to vendor;
	i = this->InsertColumn(9, &lvColumn);


	return true;
}

int CListAcqMagsensor::updateListSensor()
{
	if (!this->DeleteAllItems()) {
		::AfxMessageBox(_T("Remove list item error"));
		return false;
	}

	if (!this->m_pMegData) return false;
	ASSERT(this->m_pBShowGood);
	ASSERT(this->m_pBShowMEGSnsr);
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
	CMeAcgChannelxj **chdt = this->m_pMDTrial->m_ppMDChannelxj; ASSERT(chdt);


	this->m_nTotalListSns = 0;
	int bfirst = true, nCurrentID = -1;
	for (int i = 0; i < nChannel; i++) {
		if (!chdt[i]) continue;

		//show MEG only
		if (!chdt[i]->isMEGChannel()) {
			continue;
		}
		if (*this->m_pBShowMEGSnsr) { //show only MEG sensor, it also decide if
			if (!chdt[i]->isMEGMeasureChannel()) {
				continue;
			}
		}

		//show only the displayed in waveform sensor ;
		if (*this->m_pBShowShowedInWaveform) {
			if (!m_pMegData->isShowChnl4Alltrials(i)) {//chdt[i]->m_bShow){
				if (!this->m_pMDTrial->setSensorListID(i, -1)) {
					return false;
				}
				continue;
			}
		}

		if (*this->m_pBShowGood) {  //show only good sensor;
			if (!m_pMegData->isGoodChnl4Alltrials(i)) {// chdt[i]->m_bGoodChannel){
				if (!this->m_pMDTrial->setSensorListID(i, -1)) {
					return false;
				}
				continue;
			}
		}


		if (!this->insertListSensor(i)) return false;

		if (bfirst) {
			if ((m_nSelectMegSnsChnlID < i) || (m_nSelectMegSnsChnlID >= nChannel)) {
				m_nSelectMegSnsChnlID = i;
				m_pMDTrial->setCurrentChannel(i);
			}
			bfirst = false;
		}
		nCurrentID = i;

	}


	if (m_nTotalListSns > 0) {
		if (m_nSelectMegSnsChnlID > nCurrentID) {
			m_nSelectMegSnsChnlID = nCurrentID;
			m_pMDTrial->setCurrentChannel(nCurrentID);
		}
	}

	return true;

}

int CListAcqMagsensor::insertListSensor(int i)
{
	/*
	if(!this->m_pMDTrial) return false;
	if(m_bShowMeasuredSensors){
	if(CHNL_TYPE_MEG_SNSR != this->m_pMDTrial->getChannType(i)){
	//keep THIS ONE AS UNSHOWED;
	this->m_pMDTrial->setSensorListID(i,-1);
	return true;
	}
	}
	*/
	//
	this->m_nTotalListSns++;
	int id = 0;
	bool b = true;
	CString s;
	s.Format(_T("%d(%d)"), m_nTotalListSns, i + 1);//zero based index
	int itm = this->InsertItem(i, s, 0);
	if (itm == -1) return false;

	//keep itm;
	if (!this->m_pMDTrial->setSensorListID(i, itm)) {
		return false;
	}

	//******** name;
	s = this->m_pMDTrial->getChannelName(i); id++;
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//************* position x,y and z;
	double x, y, z;
	this->m_pMDTrial->getChannelPos(i, x, y, z);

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
	s.Format(_T("%.4f"), 1.0); id++;
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************
	s.Format(_T("%.4f"), 1.0); id++;
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//*************
	s.Format(_T("%.4f"), 1.0); id++;
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//**********************//
	id++;
	if (m_pMegData->isGoodChnl4Alltrials(i)) {
		s = "Good";
	} else {
		s = "Bad";
	}

	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
	//
	id++;
	if (m_pMegData->isShowChnl4Alltrials(i)) {//m_pMDTrial->m_ppMDChannelxj[i]->m_bShow){
		s = "Show";
	} else {
		s = "Hide";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, (LPCTSTR)s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	return true;
}

