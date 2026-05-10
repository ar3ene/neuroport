// MfcListOpenBciElctSns.cpp : implementation file
//

#include "stdafx.h"
#include "MfcListOpenBciElctSns.h"


// CMfcListOpenBciElctSns

IMPLEMENT_DYNAMIC(CMfcListOpenBciElctSns, CMFCListCtrl)

CMfcListOpenBciElctSns::CMfcListOpenBciElctSns()
: m_pDrvOpbci(NULL)
{
	this->m_pImageList16 = NULL;
	this->m_pImageList32 = NULL;

}

CMfcListOpenBciElctSns::~CMfcListOpenBciElctSns()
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


BEGIN_MESSAGE_MAP(CMfcListOpenBciElctSns, CMFCListCtrl)
END_MESSAGE_MAP()





COLORREF CMfcListOpenBciElctSns::OnGetCellBkColor(int nRow, int nColumn)
{
	//TRACE("Cell bk R:%d C:%d \n", nRow, nColumn);
	COLORREF color = GetBkColor();;
	if (!m_pDrvOpbci) return color;
	if (!m_pDrvOpbci->m_pDeviceBci) return color;

	int nTc = m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry.Size();
	if ((nRow < 0) || (nRow >= nTc) || (nColumn < 0) || (nColumn >= 12)) return color;

	OPENBCIPARAMV1* pQzf = (OPENBCIPARAMV1* )m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry[nRow]->pExData;
	if (!pQzf) return color;

	switch (nColumn) {
		case 2: //
			if (pQzf->bPowerDown) {
				return RGB(125, 0, 0);   //dark red;
			} else {
				return 	 RGB(0, 255, 0); //green
			}
			break;
		case 3:	   //laser on/off
			if (pQzf->bWithinBias) {
				return RGB(255, 50, 50);
			} else {
				return 	 RGB(50, 255, 50);
			}
			break;
		case 4:	   //cell temperature lock;
			if (pQzf->bInput2Srb2) {
				return RGB(255, 100, 100);
			}  else {
				return 	 RGB(100, 255, 100);
			}
			break;
		case 5: //laser lock;
			if (pQzf->bAllNs2Srb1) {
				return RGB(255, 150, 150);
			}  else {
				return 	 RGB(150, 255, 150);
			}
			break;
	 
			break;
		default:
			;
	}

	return color;
	//	
	//if (nColumn == THE_COLUMN_IM_INTERESTED_IN) {
	//	return WHATEVER_COLOR_I_NEED;
	//}

}

COLORREF CMfcListOpenBciElctSns::OnGetCellTextColor(int nRow, int nColumn)
{
	//TRACE("Text color R:%d C:%d \n", nRow, nColumn);

	COLORREF color = GetTextColor();
	return color;

	//test;
	if (!m_pDrvOpbci) return color;
	if (!m_pDrvOpbci->m_pDeviceBci) return color;

	int nTc = m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry.Size();
	if ((nRow < 0) || (nRow >= nTc) || (nColumn < 0) || (nColumn >= 12)) return color;

	OPENBCIPARAMV1* pQzf = (OPENBCIPARAMV1*)m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry[nRow]->pExData;
	if (!pQzf) return color;

	return color;

	//return GetTextColor();
	//COLORREF color = GetParent()->SendMessage(UWM_QUERY_ITEM_COLOR, nRow, nColumn);

	//if (color == ((COLORREF)-1)) { // If the parent doesn't set the color, let the base class decide
	//	color = CMFCListCtrl::OnGetCellBkColor(nRow, nColumn);
	//}
}

int CMfcListOpenBciElctSns::initSrPortListCtlIcon()
{
	CWinApp* pApp = (CWinApp*)::AfxGetApp();
	this->m_pImageList32 = new CImageList();
	ASSERT(m_pImageList32 != NULL);    // serious allocation failure checking
	m_pImageList32->Create(32, 32, ILC_COLOR16, 0, 1);
	m_pImageList32->Add(pApp->LoadIcon(IDI_ICON_ELECTRODES));
	m_pImageList32->Add(pApp->LoadIcon(IDI_ICON_ELECTRODES));
	//m_pImageList32->Add(pApp->LoadIcon(IDICN_STRUCTURE_MANAGER_LIST_ACTIVE));
	this->SetImageList(m_pImageList32, LVSIL_NORMAL);

	//for the smaller;
	this->m_pImageList16 = new CImageList();
	ASSERT(this->m_pImageList16);
	this->m_pImageList16->Create(16, 16, ILC_COLOR16, 0, 1);
	this->m_pImageList16->Add(pApp->LoadIcon(IDI_ICON_ELECTRODES));
	this->m_pImageList16->Add(pApp->LoadIcon(IDI_ICON_ELECTRODES));
	//	this->m_pImageList16->Add(pApp->LoadIcon(IDICN_STRUCTURE_MANAGER_LIST_ACTIVE));
	this->SetImageList(this->m_pImageList16, LVSIL_SMALL);

	//fill columns;
	//this->fillColumnSrPortItem();
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return true;
}

int CMfcListOpenBciElctSns::fillColumnSrPortItem()
{
	// Create the columns. 
	LVCOLUMN lvColumn;
	lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	lvColumn.fmt = LVCFMT_LEFT;
	lvColumn.cx = 90;

	int c = 1, r = 0;
	CString sLocal;
	sLocal = _T("Name");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	int i = this->InsertColumn(r, &lvColumn);
	//TRACE(_T("column index:%d\n"), i);

	c++, r++;
	sLocal = _T("Pin");	   //serial number?
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Power Down");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Gain");	   //serial number?
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Input Type");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Within BIAS");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Input2SRB2");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("AllNs2SRB1");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Latency");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);
  
	c++, r++;
	sLocal = _T("Read Out");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("COM #");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	return true;
	//row = 10;
 
}

int CMfcListOpenBciElctSns::insertSrPortItem(const int i)
{
	if (!m_pDrvOpbci) return false;
	if (!m_pDrvOpbci->m_pDeviceBci) return false;

	int nTs = m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry.Size();
	if (i < 0) return false;
	if (i >= nTs) return false;

	OPENBCIPARAMV1* pQzf = (OPENBCIPARAMV1*)m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry[i]->pExData;
 	if (!pQzf) {
		TRACE(_T("No Electrode:%d \n"), i);
		return false;
	}

	//sensor;
	CString s;
	int itm = -1, id = 0;

	s.Format(_T("EEG%d"), 1 + i);
	if (pQzf->pAcqChnl) {
		CAcqChnlGeomxj* pAc = (CAcqChnlGeomxj*)pQzf->pAcqChnl;
		if (pAc) {
			if (GEOM_EEG_ELTD == pAc->nGeoType) {
				if (pAc->geom.pEetd) {
					s = pAc->geom.pEetd->m_sGivenName;
				}
			}
		}
	}

		itm = this->InsertItem(i, s, 0);
	if (itm == -1) return false;
	pQzf->nListID = itm;
	//TRACE(_T("index: %d  Insert Item: %d\n"), i, itm);

	//SN number?
	id++;
	if (HDWR_COM_OPENBCI_DAISY == m_pDrvOpbci->m_pDeviceBci->m_uDeviceType) {
		s.Format(_T("Daisy:%d"), 1 + i);
	} else if (HDWR_COM_OPENBCI_CYTON == m_pDrvOpbci->m_pDeviceBci->m_uDeviceType) {
		s.Format(_T("Cyton:%d"), 1 + i);
	} else {
		s.Format(_T("OpenBci:%d"), 1 + i);
	}
	BOOL b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Power Down
	id++;
	if (pQzf->bPowerDown) {
		s = "Down";
	} else {
		s = "Power";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	//gain
	id++;
	s = "Gain?";
	if ((pQzf->nGain >= 0) && (pQzf->nGain < CYTON_DAISY_GAIN_NUM)) {
		s.Format(_T("%d"), CytonDaisyGainx[pQzf->nGain]);
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//InputType		3
	id++;
	s = pQzf->sInputType;
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Cell temperature lock	   4
	id++;
	if (pQzf->bWithinBias) {
		s = "Within BIAS";
	} else {
		s = "Out BIAS";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Laser lock On/Off	   5
	id++;
	if (pQzf->bInput2Srb2) {
		s = "To SRB2";
	} else {
		s = "No";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Cell temperature error
	id++;
	if (pQzf->bAllNs2Srb1) {
		s = "All NSns to SRB1";
	} else {
		s = "No";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//cell temp control votage 7;
	id++;
	s.Format(_T("%f"), pQzf->dLatency);// = "T Ctl Vtg";

	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	//Field Zero done
	id++;
 
	s = m_pDrvOpbci->m_DvcMsg;
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//B0 field;
	id++;
	if (m_pDrvOpbci->m_pCom2openBci) {
		s = m_pDrvOpbci->m_pCom2openBci->m_stCurrentPortName;
	} else {
		s = "COM?";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
  
	return true;
}

int CMfcListOpenBciElctSns::updateItemData(const int i)
{
	if (!this->m_pDrvOpbci) return false;
	if (!m_pDrvOpbci->m_pDeviceBci) return false;
	int nTs = this->m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry.Size();
	if (i < 0) return false;
	if (i >= nTs) return false;

	OPENBCIPARAMV1* pQzf = (OPENBCIPARAMV1*)m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry[i]->pExData;
	if (!pQzf) {
		TRACE(_T("No Electrode:%d \n"), i);
		return false;
	}

	//sensor;
	CString s;
	int itm = pQzf->nListID, id = 0;

	//SN number?
	id++;
	if (HDWR_COM_OPENBCI_DAISY == m_pDrvOpbci->m_pDeviceBci->m_uDeviceType) {
		s.Format(_T("Daisy:%d"), 1 + i);
	} else if (HDWR_COM_OPENBCI_CYTON == m_pDrvOpbci->m_pDeviceBci->m_uDeviceType) {
		s.Format(_T("Cyton:%d"), 1 + i);
	} else {
		s.Format(_T("OpenBci:%d"), 1 + i);
	}
	BOOL b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//power
	id++;
	if (pQzf->bPowerDown) {
		s = "Down";
	} else {
		s = "Power";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	id++;
	s = "Gain?";
	if ((pQzf->nGain >= 0) && (pQzf->nGain < CYTON_DAISY_GAIN_NUM)) {
		s.Format(_T("%d"), CytonDaisyGainx[pQzf->nGain]);
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	id++;
	s = pQzf->sInputType;
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Cell temperature lock
	id++;
	if (pQzf->bWithinBias) {
		s = "Within BIAS";
	} else {
		s = "Out BIAS";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Laser lock On/Off
	id++;
	if (pQzf->bInput2Srb2) {
		s = "To SRB2";
	} else {
		s = "No";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	//Cell temperature error
	id++;
	if (pQzf->bAllNs2Srb1) {
		s = "All NSns to SRB1";
	} else {
		s = "No";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	id++;
	s.Format(_T("%f"), pQzf->dLatency);// = "T Ctl Vtg";

	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Field Zero done
	id++;
	s = m_pDrvOpbci->m_DvcMsg;

	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//B0 field;
	id++;
	if (m_pDrvOpbci->m_pCom2openBci) {
		s = m_pDrvOpbci->m_pCom2openBci->m_stCurrentPortName;
	} else {
		s = "COM?";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	return true;
}

int CMfcListOpenBciElctSns::findSrPortItem(const int itm)
{

	if (!this->m_pDrvOpbci) return -1;
	if (!m_pDrvOpbci->m_pDeviceBci) return -1;
 	int nTotal = m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry.Size();
 
 	for (int i = 0; i< nTotal; i++) {
		OPENBCIPARAMV1* pQzf = (OPENBCIPARAMV1*)m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry[i]->pExData;
		if (itm == pQzf->nListID) {
			//	TRACE(_T("find Image:%s\n"), m_bmpShowInfo[i].m_sDataName);
			this->m_pDrvOpbci->m_pDeviceBci->m_nChnlCrnt = i;
			return i;
		}
	}
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return -1;

}




