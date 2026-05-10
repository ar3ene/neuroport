#include "stdafx.h"
#include "ScreenShotFacexj.h"
#include "DlgScreenShotxj.h"	// Added by ClassView
#include "DlgMeScreenCapture.h"
 
CScreenShotFacexj::CScreenShotFacexj()
{
	this->m_pDlgScreenShotxj = NULL;
	

}

CScreenShotFacexj::~CScreenShotFacexj()
{
	if(this->m_pDlgScreenShotxj){
		delete this->m_pDlgScreenShotxj;
		this->m_pDlgScreenShotxj = NULL;
	}
}

int CScreenShotFacexj::showScreenShotDlg(CWnd *pView)
{
	//this->BeginWaitCursor();
	if(!this->m_pDlgScreenShotxj){
		this->m_pDlgScreenShotxj = new CDlgScreenShotxj();
		ASSERT(this->m_pDlgScreenShotxj);
		this->m_pDlgScreenShotxj->Create(IDD_SCREEN_SHOTXJ);
		this->m_pDlgScreenShotxj->initCaptureCpy();
		//delete m_pDlgScreenShotxj;
		//this->m_pDlgScreenShotxj = NULL;
	}

	return this->m_pDlgScreenShotxj->ShowWindow(SW_SHOWNORMAL);

	//this->EndWaitCursor();
}

HGLOBAL CScreenShotFacexj::getSelectScreenImage(bool bDef)
{
	CDlgScreenShotxj dlss;
	if(IDOK == dlss.DoModal()){
		if(dlss.m_pScreenCaptureWin){
			HGLOBAL hDl = dlss.m_pScreenCaptureWin->m_hDibF;
			dlss.m_pScreenCaptureWin->m_hDibF =  NULL;
			delete dlss.m_pScreenCaptureWin;
			dlss.m_pScreenCaptureWin = NULL;
			return hDl;
		}
	}
	return NULL;
	/*
	if(bDef){
		this->m_hDibF = m_pScreenCaptureWin->m_hDibF; //memory device independent bitmap,including, 
		m_pScreenCaptureWin->m_hDibF = NULL;
		return m_hDibF;
	}else{
		return m_pScreenCaptureWin->m_hDibF;
	}
	*/
}

CImage* CScreenShotFacexj::getSelectScreen2CImage(bool bDef)
{
	CDlgScreenShotxj dlss;
	if (IDOK == dlss.DoModal()){
		if (dlss.m_pScreenCaptureWin){
			if (dlss.m_pScreenCaptureWin->m_pCbmRect){
				CImage* pImg = new CImage();
				if (pImg){
					//pImg->Attach((HBITMAP)dlss.m_pScreenCaptureWin->m_pCbmRect);
					pImg->Attach((HBITMAP)dlss.m_pScreenCaptureWin->m_pCbmRect->Detach());
					return pImg;
				}
			}
		}

	}

	return NULL;
	/*
	if(bDef){
		this->m_hDibF = m_pScreenCaptureWin->m_hDibF; //memory device independent bitmap,including, 
		m_pScreenCaptureWin->m_hDibF = NULL;
		return m_hDibF;
	}else{
		return m_pScreenCaptureWin->m_hDibF;
	}
	*/
}

int CScreenShotFacexj::showScreenShotWin(CWnd* pView)
{
	/*
	if(!this->m_pScreenCaptureWin){
		this->m_pScreenCaptureWin = new CScreenCaptureWin();
		ASSERT(this->m_pScreenCaptureWin);
	}
	m_pScreenCaptureWin->cleanBmp();
	m_pScreenCaptureWin->screen2Bitmap();
	m_pScreenCaptureWin->b_save2tempFile = false;
	m_pScreenCaptureWin->initSCwin();
	*/
	return true;
}


CImage* CScreenShotFacexj::getScreenShotCimag()
{
	CDlgMeScreenCapture dlss;
	if (IDOK == dlss.DoModal()){
		CImage* pImg = dlss.m_pMeScreenCapturexj;
		dlss.m_pMeScreenCapturexj = NULL;
		return pImg;
 	}
	return NULL;
}
