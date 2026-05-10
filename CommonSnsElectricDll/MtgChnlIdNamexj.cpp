#include "stdafx.h"
#include "MtgChnlIdNamexj.h"


CMtgChnlIdNamexj::CMtgChnlIdNamexj()
{
	m_nChnlID = -1;
	m_sChnlName = _T("Unknown");
	m_nListID = -1;
}


CMtgChnlIdNamexj::~CMtgChnlIdNamexj()
{
}


CMtgChnlIdNamexj& CMtgChnlIdNamexj::operator=(const CMtgChnlIdNamexj& ChnlIdNam)
{
	m_nChnlID = ChnlIdNam.m_nChnlID;
	m_sChnlName = ChnlIdNam.m_sChnlName;
	m_nListID = ChnlIdNam.m_nListID;

	return *this;
}
