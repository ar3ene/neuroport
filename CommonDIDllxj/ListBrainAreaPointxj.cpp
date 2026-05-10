// ListBrainAreaPointxj.cpp : implementation file
//

#include "stdafx.h"
#include "ListBrainAreaPointxj.h"


// CListBrainAreaPointxj

IMPLEMENT_DYNAMIC(CListBrainAreaPointxj, CListBrainAreaPoint)

CListBrainAreaPointxj::CListBrainAreaPointxj()
{

}

CListBrainAreaPointxj::~CListBrainAreaPointxj()
{
}


BEGIN_MESSAGE_MAP(CListBrainAreaPointxj, CListBrainAreaPoint)
END_MESSAGE_MAP()





int CListBrainAreaPointxj::removeAllBalFiles()
{
	if (!this->DeleteAllItems()) {
		::AfxMessageBox(_T("Clean all items error"));
		return false;
	}
	return true;
}

int CListBrainAreaPointxj::updateListBalFileItem()
{
	if (!this->m_pBrainRegionFile) return false;
	this->removeAllBalFiles();
	int nTS = this->m_pBrainRegionFile->m_paBrnPtLb.GetSize();
	for (int i = 0; i < nTS; i++) {
		if (!this->insertBalFile(i)) return false;
	}


	this->SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT | LVS_EX_TWOCLICKACTIVATE);

	return true;

}




