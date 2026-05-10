// MfcListMagsnsxj.cpp : implementation file
//

#include "stdafx.h"
#include "MfcListMagsnsxj.h"


// CMfcListMagsnsxj

IMPLEMENT_DYNAMIC(CMfcListMagsnsxj, CMfcListMagsns)

CMfcListMagsnsxj::CMfcListMagsnsxj()
{

}

CMfcListMagsnsxj::~CMfcListMagsnsxj()
{
}


BEGIN_MESSAGE_MAP(CMfcListMagsnsxj, CMfcListMagsns)

END_MESSAGE_MAP()



int CMfcListMagsnsxj::updateListSrPortItem()
{
	if (!this->m_pQspnDriver) return false;
	this->removeAllSrPortItms();
	int nTS = this->m_pQspnDriver->m_aCom2sns.Size();
	for (int i = 0; i < nTS; i++) {
		if (!this->insertSrPortItem(i)) return false;
	}
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return true;
}


int CMfcListMagsnsxj::updateListData()
{
	if (!this->m_pQspnDriver) return false;

	int nTS = this->m_pQspnDriver->m_aCom2sns.Size();
	for (int i = 0; i < nTS; i++) {
		this->updateItemData(i);
	}


	////SetRedraw(false);
	//SetRedraw(true);
	//int counter = GetItemCount();
	//RedrawItems(0, counter - 1);
	return true;

	//this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

}

int CMfcListMagsnsxj::removeAllSrPortItms()
{
	if (!this->DeleteAllItems()) {
		::AfxMessageBox(_T("Clean all items error"));
		return false;
	}
	return true;
}

int CMfcListMagsnsxj::setCurrentItemIndex(const int i)
{
	if (!m_pQspnDriver) return false;
	int nTS = this->m_pQspnDriver->m_aCom2sns.Size();
	if (i < 0) return false;
	if (i >= nTS) return false;

	this->m_pQspnDriver->m_nCom2SnsCrnt = i;

	return true;
 
}

