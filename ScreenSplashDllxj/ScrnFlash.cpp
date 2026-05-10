// ScrnFlash.cpp: implementation of the CScrnFlash class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ScrnFlash.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CScrnFlash::CScrnFlash()
{

}

CScrnFlash::~CScrnFlash()
{

}




int CScrnFlash::setShowBm(CBitmap *pBm,DWORD dwTime)
{
	return this->m_wndApBmp.setShowBmT(pBm,dwTime);
}
int CScrnFlash::setShowBmName(CBitmap *pBm, DWORD dwTime, CString nWndName)
{
	return this->m_wndApBmp.setShowBmT(pBm,dwTime);
}
int CScrnFlash::setForeground()
{
	if(this->m_wndApBmp.m_dwShowTime < this->m_wndApBmp.m_dwTotalTime){
		this->m_wndApBmp.Invalidate(false);//();
		this->m_wndApBmp.SetForegroundWindow();
		return true;
	}else{
		this->m_wndApBmp.ShowWindow(SW_HIDE);
		return false;
	}
}

int CScrnFlash::setShowBmS(CString s, DWORD dwTime)
{
	CBitmap *pm = new CBitmap();
	if(pm->LoadBitmap(s)){
		return this->setShowBm(pm,dwTime);
	}

	return false;
}
int CScrnFlash::setShowBmU(UINT uID, DWORD dwTime)
{
	CBitmap *pm = new CBitmap();
	if(pm->LoadBitmap(uID)){
		return this->setShowBm(pm,dwTime);
	}

	return false;
}

DWORD CScrnFlash::getShowTime() const
{
	if(!this->m_wndApBmp.m_pBitmap) return 0;
	return (this->m_wndApBmp.m_dwTotalTime-this->m_wndApBmp.m_dwShowTime);
}
