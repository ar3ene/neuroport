// MfcListMagsns.cpp : implementation file
//

#include "stdafx.h"
#include "MfcListMagsns.h"


// CMfcListMagsns

IMPLEMENT_DYNAMIC(CMfcListMagsns, CMFCListCtrl)

CMfcListMagsns::CMfcListMagsns()
: m_pQspnDriver(NULL)
{
 	this->m_pImageList16 = NULL;
	this->m_pImageList32 = NULL;

}

CMfcListMagsns::~CMfcListMagsns()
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


BEGIN_MESSAGE_MAP(CMfcListMagsns, CMFCListCtrl)
END_MESSAGE_MAP()



// CMfcListMagsns message handlers


COLORREF CMfcListMagsns::OnGetCellBkColor(int nRow, int nColumn)
{
	//TRACE("Cell bk R:%d C:%d \n", nRow, nColumn);
	COLORREF color = GetBkColor();;
	if (!m_pQspnDriver) return color;
	int nTc = m_pQspnDriver->m_aCom2sns.Size();
	if ((nRow < 0) || (nRow >= nTc) || (nColumn < 0) || (nColumn >= 12)) return color;

	QZFM4DTParamV1* pQzf = m_pQspnDriver->m_aCom2sns[nRow];
	if (!pQzf) return color;

	switch (nColumn) {
		case 2: //slave
			if (ME_SNS_STATX_NO_OFF == pQzf->nLedMasterSlaveSns) {
				return RGB(255, 200, 0);   //yellow;
			} else if (ME_SNS_STATX_YES_ON == pQzf->nLedMasterSlaveSns) {
				return RGB(0, 255, 255);
			} else {
				return 	 RGB(0, 0, 0);
			}
			break;
		case 3:	   //laser on/off
			if (ME_SNS_STATX_NO_OFF == pQzf->nLedLaserOffOn) {
				return RGB(255, 0, 0);
			} else if (ME_SNS_STATX_YES_ON == pQzf->nLedLaserOffOn) {
				return RGB(0, 255, 0);
			} else {
				return 	 RGB(125, 125, 125);
			}
			break;
		case 4:	   //cell temperature lock;
			if (ME_SNS_STATX_NO_OFF == pQzf->nLedCellTempLockOffOn) {
				return RGB(255, 100, 100);
			} else if (ME_SNS_STATX_YES_ON == pQzf->nLedCellTempLockOffOn) {
				return RGB(100, 255, 100);
			} else {
				return 	 RGB(100, 100, 100);
			}
			break;
		case 5: //laser lock;
			if (ME_SNS_STATX_NO_OFF == pQzf->nLedLaserLockOffOn) {
				return RGB(255, 150, 150);
			} else if (ME_SNS_STATX_YES_ON == pQzf->nLedLaserLockOffOn) {
				return RGB(0, 255, 150);
			} else {
				return 	 RGB(150, 150, 150);
			}
			break;
		case 6:// Cell temperature error;
			if (ME_SNS_STATX_NO_OFF == pQzf->nOpmCellTempError) {
				return RGB(255, 200, 200);
			} else if (ME_SNS_STATX_YES_ON == pQzf->nOpmCellTempError) {
				return RGB(200, 255, 200);
			} else {
				return 	 RGB(200, 220, 220);
			}
			break;
		case 7:// Cell temperature control votage;
			if (ME_SNS_STATX_NO_OFF == pQzf->nOpmCellTempCtlVtg) {
				return RGB(255, 100, 100);
			} else if (ME_SNS_STATX_YES_ON == pQzf->nOpmCellTempCtlVtg) {
				return RGB(100, 255, 100);
			} else {
				return 	 RGB(100, 120, 120);
			}
			break;
		case 8:// field zero;
			if (ME_SNS_STATX_NO_OFF == pQzf->nLedZeroFieldOffOn) {
				return RGB(255, 200, 200);
			} else if (ME_SNS_STATX_YES_ON == pQzf->nLedZeroFieldOffOn) {
				return RGB(200, 255, 200);
			} else {
				return 	 RGB(200, 220, 220);
			}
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

COLORREF CMfcListMagsns::OnGetCellTextColor(int nRow, int nColumn)
{
	//TRACE("Text color R:%d C:%d \n", nRow, nColumn);

	COLORREF color = GetTextColor();
	return color;

	//test;
	if (!m_pQspnDriver) return color;
	int nTc = m_pQspnDriver->m_aCom2sns.Size();
	if ((nRow < 0) || (nRow >= nTc) || (nColumn < 0) || (nColumn >= 12)) return color;

	QZFM4DTParamV1* pQzf = m_pQspnDriver->m_aCom2sns[nRow];
	if (!pQzf) return color;

	switch (nColumn) {
		case 2: //slave
			if (0 == pQzf->nLedMasterSlaveSns) {
				return RGB(0,255, 255);
			} else if (1 == pQzf->nLedLaserOffOn) {
				return RGB(255, 255, 0);   //yellow;
			} else {
				return 	 RGB(0, 0, 0);
			}
			break;
		case 3:	   //laser on/off
			if (0 == pQzf->nLedLaserOffOn) {
				return RGB(255, 0, 0);
			} else if (1 == pQzf->nLedLaserOffOn) {
				return RGB(0, 255, 0);
			} else {
				return 	 RGB(0, 0, 0);
			}
			break;
		case 4:	   //cell temperature lock;
			if (0 == pQzf->nLedCellTempLockOffOn) {
				return RGB(255, 0, 0);
			} else if (1 == pQzf->nLedCellTempLockOffOn) {
				return RGB(0, 255, 0);
			} else {
				return 	 RGB(0, 0, 0);
			}
			break;
		case 5: //laser lock;
			if (0 == pQzf->nLedLaserLockOffOn) {
				return RGB(255, 0, 0);
			} else if (1 == pQzf->nLedLaserLockOffOn) {
				return RGB(0, 255, 0);
			} else {
				return 	 RGB(0, 0, 0);
			}
			break;
		case 6:// field zero;
			if (0 == pQzf->nLedZeroFieldOffOn) {
				return RGB(255, 0, 0);
			} else if (1 == pQzf->nLedZeroFieldOffOn) {
				return RGB(0, 255, 0);
			} else {
				return 	 RGB(0, 0, 0);
			}
			break;
		default:
			;
	}
 
	return color;

	//return GetTextColor();
 	//COLORREF color = GetParent()->SendMessage(UWM_QUERY_ITEM_COLOR, nRow, nColumn);

	//if (color == ((COLORREF)-1)) { // If the parent doesn't set the color, let the base class decide
	//	color = CMFCListCtrl::OnGetCellBkColor(nRow, nColumn);
	//}
}

int CMfcListMagsns::initSrPortListCtlIcon()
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
	//this->fillColumnSrPortItem();
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return true;
}

int CMfcListMagsns::fillColumnSrPortItem()
{
	// Create the columns. 
	LVCOLUMN lvColumn;
	lvColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	lvColumn.fmt = LVCFMT_LEFT;
	lvColumn.cx = 90;

	int c = 1, r = 0;
	CString sLocal;
	sLocal = _T("Sensor");
	lvColumn.iSubItem =c;
	lvColumn.pszText = sLocal.GetBuffer();//
	int i = this->InsertColumn(r, &lvColumn);
	//TRACE(_T("column index:%d\n"), i);

	c++, r++;
	sLocal = _T("SN");	   //serial number?
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Master/Slave");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("LaserOn/Off");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Cell T Lock");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Laser Lock");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Cell T Error");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

 	c++, r++;
	sLocal = _T("Cell T CtlVtg");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Field Zero");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("B0(pT)");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("By(pT)");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);

	c++, r++;
	sLocal = _T("Bz(pT)");
	lvColumn.iSubItem = c;
	lvColumn.pszText = sLocal.GetBuffer();//
	i = this->InsertColumn(r, &lvColumn);


	c++, r++;
	sLocal = _T("Stream");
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
	//row = 12;
	//TRACE(_T("column index:%d\n"), i);
}

int CMfcListMagsns::insertSrPortItem(const int i)
{
	if (!this->m_pQspnDriver) return false;
	int nTs = m_pQspnDriver->m_aCom2sns.Size();
	if (i < 0) return false;
	if (i >= nTs) return false;

	QZFM4DTParamV1* pQzf = this->m_pQspnDriver->m_aCom2sns[i];
	if (!pQzf) {
		TRACE(_T("No QZFM:%d \n"), i);
		return false;
	}

	//sensor;
	CString s;
	int itm = -1, id = 0;
	 
	s.Format(_T("M#%d"), 1 + i); 
	if (pQzf->pAcqChnl) {
		CAcqChnlGeomxj* pAc = (CAcqChnlGeomxj*)pQzf->pAcqChnl;
		if (pAc) {
			if (GEOM_MEG_SNSR == pAc->nGeoType) {
				if (pAc->geom.pMsns) {
					s = pAc->geom.pMsns->m_sNameShow;
				}
			}
		}
	}
	int ic = pQzf->nBootStart;
 	if (ic) {
		itm = this->InsertItem(i, s, 1);
	} else {
		itm = this->InsertItem(i, s, 0);
	}
	if (itm == -1) return false;
	pQzf->nListID = itm;
	//TRACE(_T("index: %d  Insert Item: %d\n"), i, itm);

	//SN number?
	id++;
 	s.Format( _T("QZFM-000%d"), 1+i); 
	BOOL b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Master/slave;
	id++;
	if (pQzf->nLedMasterSlaveSns) {
		s = "Slave";
	} else {
		s = "Master";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Laser on/off			3
	id++;
	if (pQzf->nLedLaserOffOn) {
		s = "Laser On";
	} else {
		s = "Laser Off";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Cell temperature lock	   4
	id++;
	if (pQzf->nLedCellTempLockOffOn) {
		s = "CTL On";
	} else {
		s = "CTL Off";
	}
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Laser lock On/Off	   5
	id++;
	if (pQzf->nLedLaserLockOffOn) {
		s = "LL On";
	} else {
		s = "LL Off";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Cell temperature error
	id++;
	if (pQzf->nOpmCellTempError) {
		s.Format(_T("%f"), pQzf->dCellTempError);// = "Cell T Error";
	} else {
		s = "No Cell T Er";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//cell temp control votage 7;
	id++;
	 if (pQzf->nOpmCellTempCtlVtg) {
		 s.Format(_T("%f"), pQzf->dCellTempCtlVtg);// = "T Ctl Vtg";
	}  else {
		s = "No T Ctl Vtg";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	//Field Zero done
	id++;
	if (pQzf->nLedZeroFieldOffOn) {
		s = "FZ Done";
	} else {
		s = "No FZ";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//B0 field;
	id++;
 	s.Format(_T("%f"), pQzf->dOpmFieldB0);
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//By field;
	id++;
 	s.Format(_T("%f"), pQzf->dOpmFieldBy);
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Bz field;
	id++;
 	s.Format(_T("%f"), pQzf->dOpmFieldBz);
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
	
	id++;
	if (pQzf->nMagSignalStream) {
		s = "Stream on";
	} else {
  		s = "Stream off";
	}  
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	id++;
	if (pQzf->sRead4show.IsEmpty()) {
		s = "No Reading";
	} else {
		s = pQzf->sRead4show;
	}  
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

   id++;
	if (pQzf->pCom2Qzfm->m_stCurrentPortName.IsEmpty()) {
		s = "No Com Name";
	} else {
		s = pQzf->pCom2Qzfm->m_stCurrentPortName;
	}  
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	return true;
}

int CMfcListMagsns::updateItemData(const int i)
{
	if (!this->m_pQspnDriver) return false;
	int nTs = m_pQspnDriver->m_aCom2sns.Size();
	if (i < 0) return false;
	if (i >= nTs) return false;

	QZFM4DTParamV1* pQzf = this->m_pQspnDriver->m_aCom2sns[i];
	if (!pQzf) {
		TRACE(_T("No QZFM:%d \n"), i);
		return false;
	}

	//sensor;
	CString s;
	int itm = pQzf->nListID, id = 0;
 
	//SN number?
	id++;
 	s.Format( _T("QZFM1.5-000%d"), 13+i); 
	BOOL b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Master/slave;
	id++;
	if (pQzf->nLedMasterSlaveSns) {
		s = "Slave";
	} else {
		s = "Master";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Laser on/off
	id++;
	if (pQzf->nLedLaserOffOn) {
		s = "Laser On";
	} else {
		s = "Laser Off";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Cell temperature lock
	id++;
	if (pQzf->nLedCellTempLockOffOn) {
		s = "CTL On";
	} else {
		s = "CTL Off";
	}
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Laser lock On/Off
	id++;
	if (pQzf->nLedLaserLockOffOn) {
		s = "LL On";
	} else {
		s = "LL Off";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}


	//Cell temperature error
	id++;
	if (pQzf->nOpmCellTempError) {
		s.Format(_T("%f"), pQzf->dCellTempError);// = "Cell T Error";
	} else {
		s = "No Cell T Err";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

  	id++;
	if (pQzf->nOpmCellTempCtlVtg) {
		s.Format(_T("%f"), pQzf->dCellTempCtlVtg);// = "T Ctl Vtg";
	} else {
		s = "No CT CtlVtg";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}
 
	//Field Zero done
	id++;
	if (pQzf->nLedZeroFieldOffOn) {
		s = "FZ Done";
	} else {
		s = "No FZ";
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//B0 field;
	id++;
 	s.Format(_T("%f"), pQzf->dOpmFieldB0);
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//By field;
	id++;
 	s.Format(_T("%f"), pQzf->dOpmFieldBy);
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	//Bz field;
	id++;
 	s.Format(_T("%f"), pQzf->dOpmFieldBz);
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

 	id++;
	if (pQzf->nMagSignalStream) {
		s = "Streaming";
	} else {
  		s = "No Streaming";
	}  
 	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	id++;
	if (pQzf->sRead4show.IsEmpty()) {
		s = "No Reading";
	} else {
		s = pQzf->sRead4show;
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

   
	id++;
	if (pQzf->pCom2Qzfm->m_stCurrentPortName.IsEmpty()) {
		s = "No COM Name";
	} else {
		s = pQzf->pCom2Qzfm->m_stCurrentPortName;
	}
	b = this->SetItem(itm, id, LVIF_TEXT, s, 0, 0, 0, 0);
	if (!b) {
		TRACE(_T("Set sub item 1 failed \n"));
		return false;
	}

	return true;
}

int CMfcListMagsns::findSrPortItem(const int itm)
{

	if (!this->m_pQspnDriver) return -1;

	int nTotal = this->m_pQspnDriver->m_aCom2sns.Size();
	for (int i = 0; i< nTotal; i++) {
		QZFM4DTParamV1* pQzf =  m_pQspnDriver->m_aCom2sns[i];
		if (itm == pQzf->nListID) {
			//	TRACE(_T("find Image:%s\n"), m_bmpShowInfo[i].m_sDataName);
			this->m_pQspnDriver->m_nCom2SnsCrnt = i;
			return i;
		}
	}
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return -1;

}


