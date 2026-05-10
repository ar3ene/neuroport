// ListSerialPort4Me.cpp : implementation file
//

#include "stdafx.h"
#include "ListSerialPort4Me.h"
#include "resource.h"

// CListSerialPort4Me

IMPLEMENT_DYNAMIC(CListSerialPort4Me, CListCtrl)

CListSerialPort4Me::CListSerialPort4Me()
: m_pFaceMegSerialPort(NULL)
{
	this->m_pFaceMegSerialPort = NULL;
	this->m_pImageList16 = NULL;
	this->m_pImageList32 = NULL;
}

CListSerialPort4Me::~CListSerialPort4Me()
{
	if (m_pImageList16) {
		delete m_pImageList16;
		m_pImageList16 = NULL;
	}

	if (m_pImageList32) {
		delete m_pImageList32;
		m_pImageList32 = NULL;
	}
}


BEGIN_MESSAGE_MAP(CListSerialPort4Me, CListCtrl)
END_MESSAGE_MAP()

int CListSerialPort4Me::initSrPortListCtlIcon()
{
	CWinApp* pApp = (CWinApp*)::AfxGetApp();
	this->m_pImageList32 = new CImageList();
	ASSERT(m_pImageList32 != NULL);    // serious allocation failure checking
	m_pImageList32->Create(32, 32, ILC_COLOR16, 0, 1);
	m_pImageList32->Add(pApp->LoadIcon(IDI_ICON_COM));
	m_pImageList32->Add(pApp->LoadIcon(IDI_ICON_SERIAL));
	//m_pImageList32->Add(pApp->LoadIcon(IDICN_STRUCTURE_MANAGER_LIST_ACTIVE));
	this->SetImageList(m_pImageList32, LVSIL_NORMAL);

	//for the smaller;
	this->m_pImageList16 = new CImageList();
	ASSERT(this->m_pImageList16);
	this->m_pImageList16->Create(16, 16, ILC_COLOR16, 0, 1);
	this->m_pImageList16->Add(pApp->LoadIcon(IDI_ICON_COM));
	this->m_pImageList16->Add(pApp->LoadIcon(IDI_ICON_SERIAL));
//	this->m_pImageList16->Add(pApp->LoadIcon(IDICN_STRUCTURE_MANAGER_LIST_ACTIVE));
	this->SetImageList(this->m_pImageList16, LVSIL_SMALL);

	//fill columns;
	this->fillColumnSrPortItem();
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return true;
}

int CListSerialPort4Me::fillColumnSrPortItem()
{
	// Create the columns. 
	LVCOLUMN lvColumn;
	lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	lvColumn.fmt = LVCFMT_LEFT;
	lvColumn.cx = 90;

	CString sLocal;
	sLocal = _T("Name"); 
	lvColumn.iSubItem = 1;
	lvColumn.pszText = sLocal.GetBuffer();//
	int i = this->InsertColumn(0, &lvColumn);
	//TRACE(_T("column index:%d\n"), i);

	sLocal = _T("Read"); 
	lvColumn.iSubItem = 2;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(1, &lvColumn);

	sLocal = _T("Write"); 
	lvColumn.iSubItem = 3;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(2, &lvColumn);

	sLocal = _T("Synch"); 
	lvColumn.iSubItem = 4;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(3, &lvColumn);

	sLocal = _T("Baud"); 
	lvColumn.iSubItem = 5;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(4, &lvColumn);

	sLocal = _T("LinkDevice"); 
	lvColumn.iSubItem = 6;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(5, &lvColumn);

	sLocal = _T("Error"); 
	lvColumn.iSubItem = 7;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(6, &lvColumn);

	//TRACE(_T("column index:%d\n"), i);
	return true;
}

int CListSerialPort4Me::insertSrPortItem(const int i)
{
	if (!this->m_pFaceMegSerialPort) return false;
	CMegSerialPortxj* pCom = this->m_pFaceMegSerialPort->getSerialPort4Id(i, false);
	if (!pCom) {
		TRACE(_T("No com:%d \n"), i);
		return false;
	}

	//name;
	CString s;
	s = pCom->m_stCurrentPortName;
	int ic = pCom->isOpen();

	int itm = -1, id = 0;
	if (ic) {
		itm = this->InsertItem(i, s, 1);
	} else {
		itm = this->InsertItem(i, s, 0);
	}
	if (itm == -1) return false;
	pCom->m_nListItemID = itm;
	//TRACE(_T("index: %d  Insert Item: %d\n"), i, itm);

	//check if current work item;
	id++;
	if (pCom->m_dwDesiredAccess & GENERIC_READ) {
		s = _T("Read...");//.LoadString(IDS_M3DMANAGER_IMAGE_WORK);
	} else {
		s = _T("No");//s.LoadString(IDS_M3DMANAGER_IMAGE_REST);
	}
	BOOL b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//2D display 
	id++;
	if (pCom->m_dwDesiredAccess & GENERIC_WRITE) {
		s = "Write...";
	} else {
		s = "No";
 	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//synch
	id++;
	if (pCom->isOpenSyn()) {
		s = "Synchronize";
 	} else {
		s = "Overlap";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Data Range
	id++;
 	s.Format(_T("Max:%u"), pCom->getMaxBaud());
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	id++;
	if (pCom->m_sLinkDeviceType.IsEmpty()) {
		s = "None";
	} else {
		s = pCom->m_sLinkDeviceType;
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	id++;
	if (pCom->m_sErrorLast.IsEmpty()) {
		s = "None";
	} else {
		s = pCom->m_sErrorLast;
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	return true;
}

int CListSerialPort4Me::findSrPortItem(const int itm)
{

	if (!this->m_pFaceMegSerialPort) return -1;

	int nTotal = this->m_pFaceMegSerialPort->m_paSerialPort.GetSize();
	for (int i = 0; i< nTotal; i++) {
		CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_pFaceMegSerialPort->m_paSerialPort.GetAt(i);
		if (itm == pCom->m_nListItemID) {
			//	TRACE(_T("find Image:%s\n"), m_bmpShowInfo[i].m_sDataName);
			this->m_pFaceMegSerialPort->m_nSerialPortCurrent = i;
			return i;
		}
	}
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return -1;

}


