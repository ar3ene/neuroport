#include "stdafx.h"
#include "MtgChnlOperatorxj.h"


CMtgChnlOperatorxj::CMtgChnlOperatorxj()
{
	m_sName = "Unknown";
	m_nChnlID = -1;
	m_dOperator = 1.0;
}


CMtgChnlOperatorxj::~CMtgChnlOperatorxj()
{
}


CMtgChnlOperatorxj& CMtgChnlOperatorxj::operator=(const CMtgChnlOperatorxj& mCo)
{
	m_nChnlID = mCo.m_nChnlID;
	m_sName = mCo.m_sName;
	m_dOperator = mCo.m_dOperator;

	return *this;
}
