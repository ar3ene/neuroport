// ListDigitalDataxj.cpp : implementation file
//

#include "stdafx.h"
//#include "PhDigitalDataDll.h"
#include "ListDigitalDataxj.h"
#include "DlgDigitDataManager.h"

// CListDigitalDataxj

IMPLEMENT_DYNAMIC(CListDigitalDataxj, CListDigitalData01)
CListDigitalDataxj::CListDigitalDataxj()
{
}

CListDigitalDataxj::~CListDigitalDataxj()
{
}


BEGIN_MESSAGE_MAP(CListDigitalDataxj, CListDigitalData01)
	ON_COMMAND(ID_EDIT_EDIT, OnEditEdit)
	ON_NOTIFY_REFLECT(LVN_ITEMCHANGED, OnLvnItemchanged)
	ON_COMMAND(ID_EDIT_DELETE, OnEditDelete)
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()



// CListDigitalDataxj message handlers


void CListDigitalDataxj::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if(this->m_pDlgDigitDataManager){
		CDlgDigitDataManager* pDP = (CDlgDigitDataManager* )this->m_pDlgDigitDataManager;
		if(pDP){
			pDP->OnEditEdit();
		}
	}

	//CListDigitalData01::OnLButtonDblClk(nFlags, point);
}
void CListDigitalDataxj::OnEditEdit()
{
	if(this->m_pDlgDigitDataManager){
		CDlgDigitDataManager* pDP = (CDlgDigitDataManager* )this->m_pDlgDigitDataManager;
		if(pDP){
			pDP->OnEditEdit();
		}
	}
	// TODO: Add your command handler code here
}

void CListDigitalDataxj::OnLvnItemchanged(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	*pResult = 0;
	if(!this->m_pnTotalPts) return;

	for(int i=0; i < (*this->m_pnTotalPts); i++){
		if(this->m_pDigitPtxj[i].m_nListID == pNMLV->iItem){
			this->m_nSelectPt = i;
			if(this->m_pDlgDigitPointEditor){
				CDlgDigitPointEditor* pDDE = (CDlgDigitPointEditor* )this->m_pDlgDigitPointEditor;
				if((pDDE) && (pDDE->IsWindowVisible())){
					pDDE->_data2dlg();
				}
			}
			//TRACE(_T("Select:%d "), this->m_nSelectPt);
			break;
		}
	}
	
	//NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	/*
	if(this->m_bHideAllShowCurrent){
		this->m_listDipole.hideAllShowCurrentVolumeItem(pNMListView->iItem);
		if((this->m_pView) && (!this->m_bUpdateViewers)){
			this->m_pView->Invalidate(false);
		}
	}else{
		//transfer selection to dipoles, so as to be visible in 2D and 3D environment
		this->m_listDipole.synchronizeSelection();
		if(this->m_pView){
			this->m_pView->Invalidate(false);
		}
	}
	if((this->m_pShowDipole6File) && (this->m_bUpdateViewers)){
		if(this->m_cbfDipoleXYZL){
			this->m_listDipole.setCurrentVolumeItem(pNMListView->iItem);
			double x,y,z;
			if(this->m_pShowDipole6File->getCurrentDipoleXYZ(x,y,z)){
				m_cbfDipoleXYZL(x,y,z,m_pShowDipole6File->m_pDipoleA[m_pShowDipole6File->m_nDipoleCurrent]->m_fLatency);
			}
		}
	}	
	*pResult = 0;*/
}

void CListDigitalDataxj::OnEditDelete()
{
	//make temp store;
	CDigitPtxj* pTmp = new CDigitPtxj[(*this->m_pnTotalPts)];
	if(!pTmp){
		 ::AfxMessageBox(_T("Not enough memory!"));
		 return;
	}
	//delete;
	int nTotal = 0;
	for(int i=0; i < (*this->m_pnTotalPts); i++){
		if(LVIS_SELECTED  == this->GetItemState(this->m_pDigitPtxj[i].m_nListID, LVIS_SELECTED)){
			continue;
		}else{
			pTmp[nTotal] = this->m_pDigitPtxj[i];
			nTotal++;
		}
	}
	//check and put on show;
	if(nTotal > 0){
		for(int i=0; i < nTotal; i++){
		this->m_pDigitPtxj[i] = pTmp[i];
		}
	}
	*this->m_pnTotalPts = nTotal;
	delete []pTmp;
	this->upDateAllDigitPts();
}
