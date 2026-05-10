// DlgTrigManager.cpp : implementation file
//

#include "stdafx.h"
#include "..\CommonUIDll\RichInfoxj.h"
#include "DlgTrigManager.h"


// CDlgTrigManager dialog

IMPLEMENT_DYNAMIC(CDlgTrigManager, CDialog)

CDlgTrigManager::CDlgTrigManager(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgTrigManager::IDD, pParent)
	, m_sTrigNameCrnt(_T("Unknown"))
	, m_nDeleteJunkTrigPtB(1)
	, m_nDeleteJunkTrigPtE(2)
{

	this->m_pViewer = NULL;
	this->m_pMarkerManagerFile = NULL;

}

CDlgTrigManager::~CDlgTrigManager()
{
}

void CDlgTrigManager::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CB_TRIG_GROUP_LIST, m_cbTrigGroupList);
	DDX_Text(pDX, IDC_EDIT_NAME, m_sTrigNameCrnt);
	DDX_Control(pDX, IDC_LIST_TRIGGERS, m_listTriggers);
	DDX_Text(pDX, IDC_EDIT_DELETE_JUNK_POINT_B, m_nDeleteJunkTrigPtB);
	DDX_Text(pDX, IDC_EDIT_DELETE_JUNK_POINT_E, m_nDeleteJunkTrigPtE);
}


BEGIN_MESSAGE_MAP(CDlgTrigManager, CDialog)
	ON_WM_CONTEXTMENU()
	ON_CBN_SELCHANGE(IDC_CB_TRIG_GROUP_LIST, &CDlgTrigManager::OnCbnSelchangeCbTrigGroupList)
	ON_BN_CLICKED(IDC_BTN_UPDATE, &CDlgTrigManager::OnBnClickedBtnUpdate)
	ON_WM_SIZE()
	ON_COMMAND(ID_TRIGGERM_DELETE, &CDlgTrigManager::OnTriggermDelete)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_TRIGGERS, &CDlgTrigManager::OnLvnItemchangedListTriggers)
	ON_COMMAND(ID_TRIGGERM_TRIGGERPARAMETERS, &CDlgTrigManager::OnTriggermTriggerparameters)
	ON_BN_CLICKED(IDC_BTN_TRIG_PARAMETERS, &CDlgTrigManager::OnBnClickedBtnTrigParameters)
	ON_BN_CLICKED(IDC_BTN_APPLY_NAMES, &CDlgTrigManager::OnBnClickedBtnApplyNames)
	ON_BN_CLICKED(IDC_BTN_TRIGGER_DELETE, &CDlgTrigManager::OnBnClickedBtnTriggerDelete)
END_MESSAGE_MAP()


// CDlgTrigManager message handlers

int CDlgTrigManager::_data2dlg(void)
{

	this->updateTrigGroupList();
	if(this->m_pMarkerManagerFile){
		CMarkerDataxj* pMkData = this->m_pMarkerManagerFile->getMarkerRoundIndx(-1,false);
		if(pMkData){
			this->m_sTrigNameCrnt = pMkData->m_sName;
		}
		this->m_listTriggers.m_pMarkData = this->m_pMarkerManagerFile->getMarkerRoundIndx(-1,false);
		this->m_listTriggers.updateListTrigger();

		////updata range;
		//if(this->m_listTriggers.m_pMarkData){
		//	__int64 nMin,nMax,nMean;
		//	this->m_listTriggers.m_pMarkData->getTrgPtsShft2Syn(nMin,nMax,nMean);
		//}
	}
 
	this->UpdateData(false);

	return true;
}


int CDlgTrigManager::_dlg2data(void)
{
	this->UpdateData(true);
	if(this->m_pMarkerManagerFile){
		CMarkerDataxj* pMkData = this->m_pMarkerManagerFile->getMarkerRoundIndx(-1,false);
		if(pMkData){
			pMkData->m_sName = this->m_sTrigNameCrnt;
		}
		this->updateTrigGroupList();
	}

	return true;
}

int CDlgTrigManager::updateTrigGroupList(void)
{
	this->m_cbTrigGroupList.ResetContent();

	if(!this->m_pMarkerManagerFile) return false;

	const INT_PTR nTGT = this->m_pMarkerManagerFile->m_paTrigMarkxj.GetSize();
	if(nTGT <= 0){
		this->m_cbTrigGroupList.SetCurSel(0);
		return false;
	}
	
	for(INT_PTR t=0; t < nTGT; t++){
		CMarkerDataxj* pMD = (CMarkerDataxj* )m_pMarkerManagerFile->m_paTrigMarkxj.GetAt(t);
		if(pMD){
			this->m_cbTrigGroupList.AddString(pMD->getName());
		}
	}
	//check correct the index;
	if(m_pMarkerManagerFile->m_nCurntMarkxj < 0) m_pMarkerManagerFile->m_nCurntMarkxj=0;
	if(m_pMarkerManagerFile->m_nCurntMarkxj >= nTGT) m_pMarkerManagerFile->m_nCurntMarkxj=nTGT-1;

	this->m_cbTrigGroupList.SetCurSel(m_pMarkerManagerFile->m_nCurntMarkxj);



	return true;
}

void CDlgTrigManager::OnContextMenu(CWnd* pWnd, CPoint point)
{
	CMenu menu;
	VERIFY(menu.LoadMenu(IDR_MENU_POPUP_TRIG));
	CMenu* pPopup = menu.GetSubMenu(0);//must call this;//The number is popup menu index;
	ASSERT(pPopup != NULL);
	//if((this->m_pCtfSamFace6File)){
	//	//&& (this->m_pCtfSamFace6File->getCurrentSam3Dxj()->m_bShow)){
	//	CVolumSourcImagxj* pSam = this->m_pCtfSamFace6File->getCurrentSam3Dxj();
	//	if(pSam){
	//		pPopup->CheckMenuItem(IDRM_SFM_MANAGER_SHOW,MF_CHECKED);
	//	}else{
	//		pPopup->CheckMenuItem(IDRM_SFM_MANAGER_SHOW,MF_UNCHECKED);
	//	}
	//}else{
	//	pPopup->CheckMenuItem(IDRM_SFM_MANAGER_SHOW,MF_UNCHECKED);
	//}

	pPopup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this);
	pPopup->DestroyMenu();
}

void CDlgTrigManager::OnCbnSelchangeCbTrigGroupList()
{
	int nIndx  = this->m_cbTrigGroupList.GetCurSel();
	int nCount = this->m_cbTrigGroupList.GetCount();
	if((nIndx != CB_ERR) && (nCount > 1)){
		if(this->m_pMarkerManagerFile){
			this->m_pMarkerManagerFile->setCurrentMark(nIndx);
			this->m_listTriggers.m_pMarkData = this->m_pMarkerManagerFile->getMarkerRoundIndx(-1,false);
			this->m_listTriggers.updateListTrigger();

			CMarkerDataxj* pMkData = this->m_pMarkerManagerFile->getMarkerRoundIndx(-1,false);
			if(pMkData){
				this->m_sTrigNameCrnt = pMkData->m_sName;
			}
		}
	}
}

void CDlgTrigManager::OnBnClickedBtnUpdate()
{
	this->_data2dlg();
}

BOOL CDlgTrigManager::OnInitDialog()
{
	CDialog::OnInitDialog();

	this->SetIcon(::AfxGetApp()->LoadIconW(IDI_ICON_TRIG16), true);

	//define report style;
	long  lStyle, lStyleOld;
	lStyle = LVS_REPORT|LVS_ALIGNLEFT;
	lStyleOld = GetWindowLong(this->m_listTriggers.m_hWnd, GWL_STYLE);
	lStyleOld &= ~(LVS_TYPEMASK);  // turn off all the style (view mode) bits
	lStyleOld |= lStyle;           // Set the new style for the control
	SetWindowLong(this->m_listTriggers.m_hWnd, GWL_STYLE, lStyleOld);
	m_listTriggers.SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_TRACKSELECT |LVS_EX_TWOCLICKACTIVATE);
	//initialization icon;
	this->m_listTriggers.initListColumn();

	this->UpdateData(false);

	return TRUE;  
}

void CDlgTrigManager::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	if(this->m_listTriggers.m_hWnd){
		WINDOWPLACEMENT wp;
		this->m_listTriggers.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy -10;
		this->m_listTriggers.SetWindowPlacement(&wp);
	}
}

void CDlgTrigManager::OnTriggermDelete()
{
	this->m_listTriggers.deleteSelectTriggers();//OnTriggermDelete();
}

void CDlgTrigManager::OnLvnItemchangedListTriggers(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	this->UpdateData();

	int i = this->m_listTriggers.findTrig4ListID(pNMLV->iItem);

	*pResult = true;
}

BOOL CDlgTrigManager::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN){
		switch(pMsg->wParam){
			case   VK_DELETE:
				this->m_listTriggers.OnTriggermDelete();
				break;
		}


	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CDlgTrigManager::OnTriggermTriggerparameters()
{
	if(!this->m_listTriggers.m_pMarkData) return;
	__int64 nMin,nMax,nMean;	
	double dMin,dMax,dMean;

	CString sInfo = this->m_listTriggers.m_pMarkData->getTrgPtsShiftTimeInfoStd(dMin, dMax, dMean, nMin, nMax, nMean);

	CString st, sp, sAll;
	st.Format(_T("Trigger shift time (ms)(min mean max):   %f %f %f \n"),dMin,dMean,dMax); 
	sp.Format(_T("Trigger shift points:   %I64d %I64d %I64d \n"),nMin, nMean,nMax); 

	sAll = st + sp + sInfo;

	CString title;
	title.Format(_T("%s trigger parameters"), m_listTriggers.m_pMarkData->m_sName);
	//info = sp + st;
	CRichInfoxj ri;
	ri.showRichInfo(sAll, title);

	//__int64 nMin,nMax,nMean;
	//this->m_listTriggers.m_pMarkData->getTrgPtsShft2Syn(nMin,nMax,nMean);
	//CString sp; 
	////sp.Format(_T("Trigger shift points:: mean %I64d(min %I64d -> max %I64d) points\n"),nMean,nMin,nMax); 
	//sp.Format(_T("Trigger shift points:   %I64d %I64d %I64d \n"),nMin, nMean,nMax); 

	//double dMin,dMax,dMean;
	//this->m_listTriggers.m_pMarkData->getTrgPtsShft2SynTims(dMin,dMax,dMean);
	//CString st; 
	//st.Format(_T("Trigger shift time (ms)(min mean max):   %f %f %f \n"),dMin,dMean,dMax); 

	//CString title, info;
	//title.Format(_T("%s trigger parameters"), m_listTriggers.m_pMarkData->m_sName);
	//info = sp + st;


}

void CDlgTrigManager::OnBnClickedBtnTrigParameters()
{
	this->OnTriggermTriggerparameters();
}


void CDlgTrigManager::OnBnClickedBtnApplyNames()
{
	this->_dlg2data();
}


void CDlgTrigManager::OnBnClickedBtnTriggerDelete()
{
	if(IDNO == ::AfxMessageBox(_T("This function will delete <junk trigger in a point range> permanently, would you like to continue?"), MB_YESNO)){
		return;
	}
	this->UpdateData();
	if(this->m_pMarkerManagerFile){
		CMarkerDataxj* pMkData = this->m_pMarkerManagerFile->getMarkerRoundIndx(-1,false);
		if(pMkData){
			pMkData->deleteMarker4TrgPtRng(this->m_nDeleteJunkTrigPtB,this->m_nDeleteJunkTrigPtE);
		}
		this->m_listTriggers.m_pMarkData = this->m_pMarkerManagerFile->getMarkerRoundIndx(-1,false);
		this->m_listTriggers.updateListTrigger();
	}

}
