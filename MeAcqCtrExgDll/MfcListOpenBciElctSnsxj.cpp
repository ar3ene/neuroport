// MfcListOpenBciElctSnsxj.cpp : implementation file
//

#include "stdafx.h"
#include "MfcListOpenBciElctSnsxj.h"


// CMfcListOpenBciElctSnsxj

IMPLEMENT_DYNAMIC(CMfcListOpenBciElctSnsxj, CMfcListOpenBciElctSns)

CMfcListOpenBciElctSnsxj::CMfcListOpenBciElctSnsxj()
{

}

CMfcListOpenBciElctSnsxj::~CMfcListOpenBciElctSnsxj()
{
}


BEGIN_MESSAGE_MAP(CMfcListOpenBciElctSnsxj, CMfcListOpenBciElctSns)
END_MESSAGE_MAP()


int CMfcListOpenBciElctSnsxj::updateListSrPortItem()
{
	this->removeAllSrPortItms();
	if (!this->m_pDrvOpbci) return false;
	if (!m_pDrvOpbci->m_pDeviceBci) return false;
	int nTS = this->m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry.Size();
	for (int i = 0; i < nTS; i++) {
		if (m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry[i]->pExData) {
			if (!this->insertSrPortItem(i)) return false;
		}
	}
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return true;
}


int CMfcListOpenBciElctSnsxj::updateListData()
{
	if (!this->m_pDrvOpbci) return false;
	if (!m_pDrvOpbci->m_pDeviceBci) return false;
	int nTS = this->m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry.Size();


	for (int i = 0; i < nTS; i++) {
		if (m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry[i]->pExData) {
			this->updateItemData(i);
		}
	}
	return true;


	////SetRedraw(false);
	//SetRedraw(true);
	//int counter = GetItemCount();
	//RedrawItems(0, counter - 1);

	//this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

}

int CMfcListOpenBciElctSnsxj::removeAllSrPortItms()
{
	if (!this->DeleteAllItems()) {
		::AfxMessageBox(_T("Clean all items error"));
		return false;
	}
	return true;
}

int CMfcListOpenBciElctSnsxj::setCurrentItemIndex(const int i)
{
	if (!this->m_pDrvOpbci) return false;
	if (!m_pDrvOpbci->m_pDeviceBci) return false;
	int nTS = this->m_pDrvOpbci->m_pDeviceBci->m_chnlGeomAry.Size();
	if (i < 0) return false;
	if (i >= nTS) return false;

	this->m_pDrvOpbci->m_pDeviceBci->m_nChnlCrnt = i;

	return true;

}



