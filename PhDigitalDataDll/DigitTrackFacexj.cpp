#include "stdafx.h"
#include "../CommonUIDll/DlgRichInfoxj.h"
#include "digittrackfacexj.h"


#include "DlgDigitDisplayOption.h" // jing
#include "DlgDigitData2DVeiwer.h"	// Added by ClassView
#include "DlgDigitDataTransform.h"	// Added by ClassView

#include "DlgDigitCoordinate.h"	// Added by ClassView
#include "DlgDigitTrackManager.h"	// Added by ClassView


CDigitTrackFacexj::CDigitTrackFacexj(void)
: m_pDlgDigitTrackManager(NULL)
{
	this->m_pDlgDigitDisplayOption = NULL;
	this->m_pDlgDigitData2DViewer = NULL;
	this->m_pDlgDigitDataTransform = NULL;
	this->m_pDlgIGTOpenFiducial = NULL;
	this->m_pDlgDigitCoordinate = NULL;

}

CDigitTrackFacexj::~CDigitTrackFacexj(void)
{
	
	if(this->m_pDlgDigitDisplayOption){
		delete this->m_pDlgDigitDisplayOption;
		this->m_pDlgDigitDisplayOption = NULL;
	}
	if(this->m_pDlgDigitData2DViewer){
		delete this->m_pDlgDigitData2DViewer;
		this->m_pDlgDigitData2DViewer = NULL;
	}
	if(this->m_pDlgDigitDataTransform){
		delete this->m_pDlgDigitDataTransform;
		this->m_pDlgDigitDataTransform = NULL;
	}

	if(this->m_pDlgIGTOpenFiducial){
		delete this->m_pDlgIGTOpenFiducial;
		this->m_pDlgIGTOpenFiducial = NULL;
	}
	if(this->m_pDlgDigitCoordinate){
		delete this->m_pDlgDigitCoordinate;
		this->m_pDlgDigitCoordinate = NULL;
	}
	if(this->m_pDlgDigitTrackManager){
		delete this->m_pDlgDigitTrackManager;
		this->m_pDlgDigitTrackManager = NULL;
	}
}

CDialog* CDigitTrackFacexj::setDisplay(int(* updtViewers)(bool bErase))
{
	CDlgDigitDisplayOption* pDDDO = NULL;
	if(NULL == this->m_pDlgDigitDisplayOption){
		pDDDO = new CDlgDigitDisplayOption();
		pDDDO->Create(IDD_DIGITDATA_DRAW_OPTION);
		this->m_pDlgDigitDisplayOption = pDDDO;
	}else{
		pDDDO = (CDlgDigitDisplayOption* )m_pDlgDigitDisplayOption;
	}
	ASSERT(pDDDO);
	pDDDO->m_pDigitDataGL = this->getCurrentDataset(-1,false);
	pDDDO->m_updtViewersCbk = updtViewers;
	pDDDO->ShowWindow(SW_SHOWNORMAL);
	pDDDO->data2dlg();

	return pDDDO;
}

CDialog* CDigitTrackFacexj::showDigitData2DWnd(CWnd *pView)
{
	CDlgDigitData2DVeiwer* pDDV = NULL;
	if(NULL == this->m_pDlgDigitData2DViewer){
		pDDV = new CDlgDigitData2DVeiwer();
		pDDV->Create(IDD_DIGITDATA_2DVIEW);
		this->m_pDlgDigitData2DViewer = pDDV;
	}else{
		pDDV = (CDlgDigitData2DVeiwer*  )this->m_pDlgDigitData2DViewer;
	}
	ASSERT(pDDV);
	CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
	if(pDD){
		pDDV->m_pDigit9File = pDD;
		pDD->m_pWnd3DView = pView;
		pDD->m_pWnd2DView = m_pDlgDigitData2DViewer;
	}
	pDDV->ShowWindow(SW_SHOWNORMAL);
	return pDDV;
}

CDialog* CDigitTrackFacexj::showDigitDataTransform(int(* updtViewers)(bool bErase))
{
	CDlgDigitDataTransform* pDDT = NULL;
	if(NULL == this->m_pDlgDigitDataTransform){
		pDDT = new CDlgDigitDataTransform();
		pDDT->Create(IDD_DIGITDATA_TRANSFORM);
		this->m_pDlgDigitDataTransform = pDDT;
	}else{
		pDDT = (CDlgDigitDataTransform* )this->m_pDlgDigitDataTransform;
	}
	ASSERT(pDDT);
	pDDT->m_updtViewersCbk = updtViewers;
	pDDT->m_pDigitData9File = this->getCurrentDataset(-1,false);
	pDDT->ShowWindow(SW_SHOWNORMAL);
	//this->m_pWnd3DView = pView;
	return pDDT;
}


CDialog* CDigitTrackFacexj::showDigitCoordinateDlg(int(* updtViewers)(bool bErase))
{
	CDlgDigitCoordinate* pDDC=NULL;
	if(NULL == this->m_pDlgDigitCoordinate){
		pDDC = new CDlgDigitCoordinate();
		pDDC->Create(IDD_DIGITDATA_COORDINATE);
		this->m_pDlgDigitCoordinate = pDDC;
	}else{
		pDDC = (CDlgDigitCoordinate*  )m_pDlgDigitCoordinate;
	}
	ASSERT(pDDC);
	pDDC->m_pDigitData9File = this->getCurrentDataset(-1,false);
	pDDC->m_updtViewersCbk = updtViewers;
	pDDC->ShowWindow(SW_SHOWNORMAL);
	pDDC->data2dlg();
	return pDDC;
}

CDialog*  CDigitTrackFacexj::showDigitTrackManager(int (*  cbfUpdateViewers) (bool bErase))
{
	CDlgDigitTrackManager* pDDC=NULL;
	if(NULL == this->m_pDlgDigitTrackManager){
		pDDC = new CDlgDigitTrackManager();
		pDDC->Create(IDD_DIGITTRACK_DATASET_MANAGER);
		pDDC->m_listDigitTrackxj.initListIcons();//called this: pDDC->m_listDigitTrackxj.fillColumnItem();
		this->m_pDlgDigitTrackManager = pDDC;
	}else{
		pDDC = (CDlgDigitTrackManager*  )m_pDlgDigitTrackManager;
	}
	ASSERT(pDDC);
	pDDC->m_pDigitTrackFace9File = this;
	pDDC->m_listDigitTrackxj.m_pDigitTrackFace9File = this;
	pDDC->m_listDigitTrackxj.m_pPtrArray = &this->m_ptrADigitDataxj;
	pDDC->m_cbfUpdateViewers = cbfUpdateViewers;
	pDDC->m_listDigitTrackxj.m_cbfUpdateViewers = cbfUpdateViewers;
	pDDC->ShowWindow(SW_SHOWNORMAL);
	pDDC->data2dlg();
	pDDC->m_listDigitTrackxj.updateAllDigitTracks();

	return pDDC;
}

int CDigitTrackFacexj::showDigitInputRaw(void)
{
	CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
	if(!pDD) return false;

	CDlgRichInfoxj dl;
	int i = pDD->m_saFiducialInput.GetSize();
	if(i > 0){
		CString s;
		s.Format(_T("%s \n"), pDD->m_saFiducialInput.GetAt(i));
		dl.m_sRichInfo += s;
	}else{
		dl.m_sRichInfo = _T("No input!");
	}
	if(dl.DoModal()){

	}
	return 0;
}

int CDigitTrackFacexj::updateDataProcessDlg(void)
{	
	if(this->m_pDlgDigitCoordinate){
		CDlgDigitCoordinate* pDDC=(CDlgDigitCoordinate*  )m_pDlgDigitCoordinate;;
		if((pDDC) && (pDDC->IsWindowVisible())){
			pDDC->data2dlg();
		}
	}

	if(m_pDlgDigitDataTransform){
		CDlgDigitDataTransform* pDDT = (CDlgDigitDataTransform* )this->m_pDlgDigitDataTransform;
		if((pDDT)&& (pDDT->IsWindowVisible())){
			pDDT->data2dlg();
		}
	}

	return true;
}


int CDigitTrackFacexj::setCurntDigiTrackRecord2AllDlg(void)
{
	CDigitDataxj* pDD =	this->getCurrentDataset(-1,true);
	if(!pDD) return NULL;

	if(this->m_pDlgDigitCoordinate){
		CDlgDigitCoordinate* pDDC=(CDlgDigitCoordinate*  )m_pDlgDigitCoordinate;;
		if(pDDC){
			pDDC->m_pDigitData9File = pDD;
		}
	}

	if(m_pDlgDigitDisplayOption){
		CDlgDigitDisplayOption* pDDO = (CDlgDigitDisplayOption* )this->m_pDlgDigitDisplayOption;
		if(pDDO){
			pDDO->m_pDigitDataGL = pDD;
		}
	}

	if(m_pDlgDigitData2DViewer){
		CDlgDigitData2DVeiwer* pD2DO = (CDlgDigitData2DVeiwer* )this->m_pDlgDigitData2DViewer;
		if(pD2DO){
			pD2DO->m_pDigit9File = pDD;
		}
	}
	if(m_pDlgDigitDataTransform){
		CDlgDigitDataTransform* pDDT = (CDlgDigitDataTransform* )this->m_pDlgDigitDataTransform;
		if(pDDT){
			pDDT->m_pDigitData9File = pDD;
		}
	}
	//if(m_pDlgDigitDataAcquirePolhemus){
	//	CDlgDigitDataAcquirePolhemus* pDDT = (CDlgDigitDataAcquirePolhemus* )this->m_pDlgDigitDataAcquirePolhemus;
	//	if(pDDT){
	//		if(this->m_pDigitalTrackADCxj){
	//			this->m_pDigitalTrackADCxj->m_pDigitDataxj = pDD;
	//		}
	//		pDDT->m_pDigitData9File = pDD;
	//	}
	//}

	return true;
}

int CDigitTrackFacexj::updateDigiTrackRecordManager(void)
{
	if((this->m_pDlgDigitTrackManager) && (this->m_pDlgDigitTrackManager->IsWindowVisible())){
		CDlgDigitTrackManager* pDDC = (CDlgDigitTrackManager*  )m_pDlgDigitTrackManager;
		if(pDDC){
			pDDC->m_listDigitTrackxj.updateAllDigitTracks();
		}
	}
	return true;
}

int CDigitTrackFacexj::getSnsPosition(double* pdXyzOrn6) 
{
	ASSERT(false);
	return true;
}
