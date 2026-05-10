// RichInfoxj.cpp: implementation of the CRichInfoxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "RichInfoxj.h"
#include "DlgRichInfoxj.h"
#include "resourceCommonUIDll.h"

CRichInfoxj::CRichInfoxj()
{
	this->m_pDlgWnd = NULL;
}

CRichInfoxj::~CRichInfoxj()
{
	if(this->m_pDlgWnd){
		delete this->m_pDlgWnd;
		m_pDlgWnd = NULL;
	}

}

int CRichInfoxj::showRichInfo(CString info, CString wndTitle)
{
	CDlgRichInfoxj ri;
	ri.m_sRichInfo = info;
	ri.m_wndTitle = wndTitle;
	//ri.SetWindowText(wndTitle);
//ri.m
	return ri.DoModal();

}


int CRichInfoxj::showRichInfo02(CString sInfo, CString sWndTitle)
{
	CDlgRichInfoxj* pri=NULL;
	if(!this->m_pDlgWnd){
		pri = new 	CDlgRichInfoxj();
		ASSERT(pri);
		pri->Create(IDD_RICH_INFO_DIAL);
		this->m_pDlgWnd =  pri;
		pri->m_sRichInfo = sInfo;
	}else{
		pri = (CDlgRichInfoxj* )this->m_pDlgWnd;
		if(!pri) return false;
		pri->m_sRichInfo += sInfo;
	}
	if(!pri) return false;

	//-------------------------
	pri->m_wndTitle = sWndTitle;
	pri->ShowWindow(SW_SHOW);
	pri->update();//(
 	pri->SetForegroundWindow();
	
	return true;
}


int CRichInfoxj::showRichInfo03(void)
{
	CDlgRichInfoxj* pri=NULL;
	if(!this->m_pDlgWnd){
		pri = new 	CDlgRichInfoxj();
		ASSERT(pri);
		pri->Create(IDD_RICH_INFO_DIAL);
		this->m_pDlgWnd =  pri;
	}else{
		pri = (CDlgRichInfoxj* )this->m_pDlgWnd;
	}
	if(!pri) return false;

	//-------------------------
 	pri->ShowWindow(SW_NORMAL);
	pri->SetForegroundWindow();
	pri->update();
	//pri->UpdateData(false);
 	
	return true;
}


int CRichInfoxj::addResult(CString sNew, BOOL bInit)
{
	CDlgRichInfoxj* pri=NULL;
	if(bInit){
		if(!this->m_pDlgWnd){
			pri = new 	CDlgRichInfoxj();
			ASSERT(pri);
			pri->Create(IDD_RICH_INFO_DIAL);
			this->m_pDlgWnd =  pri;
		}
	}

	if(this->m_pDlgWnd){
		pri = (CDlgRichInfoxj* )this->m_pDlgWnd;
	}
	if(!pri) return false;

	pri->addResults(sNew);

	return true;
}


int CRichInfoxj::setInfo(CString sInfo, int bInit)
{
	CDlgRichInfoxj* pri = NULL;
	if (bInit) {
		if (!this->m_pDlgWnd) {
			pri = new 	CDlgRichInfoxj();
			ASSERT(pri);
			pri->Create(IDD_RICH_INFO_DIAL);
			this->m_pDlgWnd = pri;
		}
	}

	if (this->m_pDlgWnd) {
		pri = (CDlgRichInfoxj*)this->m_pDlgWnd;
	}
	if (!pri) return false;

	if (pri->IsWindowVisible()) {
		pri->setInfo(sInfo);
	} else {
		pri->m_sRichInfo = sInfo;
	}

	return true;
}

int CRichInfoxj::setInfoTitle(CString sInfo, CString sTitle, int bInit)
{
	CDlgRichInfoxj* pri = NULL;
	if (bInit) {
		if (!this->m_pDlgWnd) {
			pri = new 	CDlgRichInfoxj();
			ASSERT(pri);
			pri->Create(IDD_RICH_INFO_DIAL);
			this->m_pDlgWnd = pri;
		}
	}

	if (this->m_pDlgWnd) {
		pri = (CDlgRichInfoxj*)this->m_pDlgWnd;
	}
	if (!pri) return false;

	pri->m_sRichInfo = sInfo;
	pri->m_wndTitle = sTitle;
 
	return true;
}

int CRichInfoxj::cleanInfo(void)
{
	CDlgRichInfoxj* pri=NULL;
	if(!this->m_pDlgWnd){
		return false;
	}else{
		pri = (CDlgRichInfoxj* )this->m_pDlgWnd;
		if(pri){
			pri->m_sRichInfo.Empty();
			return true;
		}
	}
	return false;
}


CString CRichInfoxj::getInfo()
{
	CDlgRichInfoxj* pri = NULL;
	CString s;// (_T("None"));
	if (!this->m_pDlgWnd){
		return s;
	} else{
		pri = (CDlgRichInfoxj*)this->m_pDlgWnd;
		if (pri){
			return pri->m_sRichInfo;
 		}
	}
	return s;
}


CString CRichInfoxj::byte2Sz4T(float Bytes)
{
	float tb = 1099511627776;
	float gb = 1073741824;
	float mb = 1048576;
	float kb = 1024;


	CString s;
 
	if (Bytes >= tb)
		s.Format(_T( "%.2f TB"), (float)Bytes / tb);
	else if (Bytes >= gb && Bytes < tb)
		s.Format(_T("%.2f GB"), (float)Bytes / gb);
	else if (Bytes >= mb && Bytes < gb)
		s.Format(_T("%.2f MB"), (float)Bytes / mb);
	else if (Bytes >= kb && Bytes < mb)
		s.Format(_T("%.2f KB"), (float)Bytes / kb);
	else if (Bytes < kb)
		s.Format(_T("%.2f Bytes"), Bytes);
	else
		s.Format(_T("%.2f Bytes"), Bytes);


	return s;
}



int CRichInfoxj::setReColor(COLORREF clBackground, COLORREF clText)
{
	if (m_pDlgWnd) {
		CDlgRichInfoxj* pri = (CDlgRichInfoxj*)this->m_pDlgWnd;
		if (pri) {
			//CHARFORMAT cf;
			//memset(&cf, 0, sizeof(CHARFORMAT));
			//cf.cbSize = sizeof(CHARFORMAT);
			//pri->m_ctlRichInfo.GetDefaultCharFormat(cf); // get default char format
			//cf.dwMask = CFM_COLOR;
			//cf.crTextColor = clText;
 		//	pri->m_ctlRichInfo.SetDefaultCharFormat(cf); // get default char format

			pri->m_ctlRichInfo.SetBackgroundColor(false, clBackground);

			//CHARFORMAT2  cf = {  };
			//cf.cbSize = sizeof(CHARFORMAT2);
			// pri->m_ctlRichInfo.GetDefaultCharFormat(cf); // get default char format
			// cf.crTextColor = clText;

			return true;
		}
	}
	return false;
}


int CRichInfoxj::postMsg2addInfo(UINT uMessage, WPARAM wParam, LPARAM lParam)
{
	if (!this->m_pDlgWnd) {
		return false;
	} else {
		CDlgRichInfoxj* pri = (CDlgRichInfoxj*)this->m_pDlgWnd;
		if (pri) {
			return pri->PostMessageW(uMessage, wParam, lParam);
		}
	}
	return false;
}
