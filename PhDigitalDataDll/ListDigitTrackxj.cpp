// ListDigitTrackxj.cpp : implementation file
//

#include "stdafx.h"
#include "ListDigitTrackxj.h"
#include "DigitTrackFacexj.h"
//#include "DlgDigitDataAcquirePolhemus.h"


// CListDigitTrackxj

IMPLEMENT_DYNAMIC(CListDigitTrackxj, CListDigitTrack00)
CListDigitTrackxj::CListDigitTrackxj()
{
}

CListDigitTrackxj::~CListDigitTrackxj()
{
}


BEGIN_MESSAGE_MAP(CListDigitTrackxj, CListDigitTrack00)
	ON_NOTIFY_REFLECT(LVN_ITEMCHANGED, OnLvnItemchanged)
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_DIGITRACK_RECORD_EDIT_SHOW, OnDigitrackRecordEditShow)
	ON_UPDATE_COMMAND_UI(ID_DIGITRACK_RECORD_EDIT_SHOW, OnUpdateDigitrackRecordEditShow)
	ON_COMMAND(ID_EDIT_ADDRECORD, OnEditAddrecord)
	ON_COMMAND(ID_EDIT_DELETERECORD, OnEditDeleterecord)
	ON_COMMAND(ID_EDIT_LINKTORECORDING, OnEditLinktorecording)
END_MESSAGE_MAP()



// CListDigitTrackxj message handlers


void CListDigitTrackxj::OnLvnItemchanged(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	*pResult = 0;

	if(!this->m_pDigitTrackFace9File) return;
	this->m_pPtrArray = &this->m_pDigitTrackFace9File->m_ptrADigitDataxj;
	if(!this->m_pPtrArray) return;
	if(this->m_pPtrArray->IsEmpty()) return;
	int n = this->m_pPtrArray->GetSize();
	CDigitTrackFacexj* pDX = NULL;
	for(int i=0; i < n; i++){
		CDigitDataxj* pDD = (CDigitDataxj* )this->m_pPtrArray->GetAt(i);
		if(NULL == pDD) continue;
		if(pDD->m_nListID == pNMLV->iItem){
			this->m_pDigitTrackFace9File->m_nCurntDataset = i;
			pDX = (CDigitTrackFacexj* )m_pDigitTrackFace9File;
			if(pDX){
				pDX->setCurntDigiTrackRecord2AllDlg();
			}
			break;
		}
	}

	//Show selected one only;
	if((this->m_pbShowSelectRecord) && (*this->m_pbShowSelectRecord) &&  (this->m_pDigitTrackFace9File)){
		this->m_pDigitTrackFace9File->setShowAllDigitTrackRecord(false);
		CDigitDataxj* pDD = m_pDigitTrackFace9File->getCurrentDataset(-1,false);
		if(pDD){
			pDD->setDataShow(true);
		}
		this->updateAllDigitTracks();
	}
	//
}

void CListDigitTrackxj::OnContextMenu(CWnd* pWnd, CPoint point)
{
	//Show popup menu;
	CMenu menu;
	VERIFY(menu.LoadMenu(IDR_MENU_DIGITRACK_RECORDS_MANAGER));
	CMenu* pPopup = menu.GetSubMenu(1);//must call this;//The number is popup menu index;
	ASSERT(pPopup != NULL);
	/*
	if(this->m_bHideAllShowCurrent){
		pPopup->CheckMenuItem(IDRM_SHOW_DIPOLE_HIDE_ALL_SHOWCURRENT,MF_CHECKED);
	}else{
		pPopup->CheckMenuItem(IDRM_SHOW_DIPOLE_HIDE_ALL_SHOWCURRENT,MF_UNCHECKED);
	}
	*/
	pPopup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this);
	pPopup->DestroyMenu();
}

void CListDigitTrackxj::OnDigitrackRecordEditShow()
{
	if(!m_pDigitTrackFace9File) return;
	CDigitDataxj* pDD = (CDigitDataxj* )this->m_pDigitTrackFace9File->getCurrentDataset(-1,false);
	if(pDD){
		pDD->m_bShowAllDigitizedData = !pDD->m_bShowAllDigitizedData;
		this->updateAllDigitTracks();
		if(this->m_cbfUpdateViewers){
			this->m_cbfUpdateViewers(false);
		}
	}
}

void CListDigitTrackxj::OnUpdateDigitrackRecordEditShow(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

void CListDigitTrackxj::OnEditAddrecord()
{
	if(!m_pDigitTrackFace9File) return;
	CDigitTrackFacexj* pDTFX = (CDigitTrackFacexj* )this->m_pDigitTrackFace9File;
	if(pDTFX){
		pDTFX->addNewDigitTrackRecords();//->a
		this->updateAllDigitTracks();
		if(this->m_cbfUpdateViewers){
			this->m_cbfUpdateViewers(false);
		}
	}
}

void CListDigitTrackxj::OnEditDeleterecord()
{
	if(!m_pDigitTrackFace9File) return;
	CDigitTrackFacexj* pDTFX = (CDigitTrackFacexj* )this->m_pDigitTrackFace9File;
	if(pDTFX){
		if(pDTFX->deleteDigitTrackRecords()){
			this->updateAllDigitTracks();
			if(this->m_cbfUpdateViewers){
				this->m_cbfUpdateViewers(false);
			}
		}
	}
}

void CListDigitTrackxj::OnEditLinktorecording()
{
	if (m_pDlgAcq) {
		m_pDlgAcq->PostMessageW(WM_DLGACQ_SEND_ONEDATA);
	}
	//this->updateAllDigitTracks();
	//CDigitTrackFacexj* pDTF = (CDigitTrackFacexj* )this->m_pDigitTrackFace9File;
	//if(!pDTF) return;
	//CDialog* pD = pDTF->getDlgDigitDataAcquirePolhemus(-1);
	//if(!pD) return;
	//CDlgDigitDataAcquirePolhemus* pDDA = (CDlgDigitDataAcquirePolhemus* )pD;
	//if(!pDDA) return;
	//pDDA->OnBtnDigitPortReadingStop();
	//pDDA->OnBtnDigitPortReadingStart();
}


BOOL CListDigitTrackxj::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	switch (message) {
	case	WM_DLGACQ_SEND_ONEDATA://check processing one dataset;

		this->updateAllDigitTracks();
		break;
	}

	return CListDigitTrack00::OnWndMsg(message, wParam, lParam, pResult);
}
