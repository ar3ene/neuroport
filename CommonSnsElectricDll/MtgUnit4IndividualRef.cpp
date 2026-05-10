#include "stdafx.h"
#include "MtgUnit4IndividualRef.h"


CMtgUnit4IndividualRef::CMtgUnit4IndividualRef()
{
	m_nInput1ChnlID = -1;
	m_sInput1ChnlName = _T("Input1Unknown");

	m_sInput2ChnlAryName = _T("Input2ArrayUnknown");
	m_dDivid = 1.0;

	m_nListID = -1;
}


CMtgUnit4IndividualRef::~CMtgUnit4IndividualRef()
{
	this->cleanInput2ChnlAry();
}


int CMtgUnit4IndividualRef::cleanInput2ChnlAry()
{
	int n = m_paInput2ChnlAryOperator.GetSize();

	for (int i = 0; i < n; i++){
		CMtgChnlOperatorxj* pMco = (CMtgChnlOperatorxj*)m_paInput2ChnlAryOperator.GetAt(i);
		if (pMco){
			delete pMco;
		}
	}

	m_paInput2ChnlAryOperator.RemoveAll();

	return n;
}
