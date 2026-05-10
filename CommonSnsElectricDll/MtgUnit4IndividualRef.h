#pragma once
#include "MtgChnlOperatorxj.h"

class AFX_EXT_CLASS CMtgUnit4IndividualRef
{
public:
	CMtgUnit4IndividualRef();
	~CMtgUnit4IndividualRef();

public:
	//input 1; alway 1 channel;
	int m_nInput1ChnlID;  //0 based
	CString m_sInput1ChnlName;

	//input 2;	 could be more than one channels;
	CString m_sInput2ChnlAryName;
	CPtrArray m_paInput2ChnlAryOperator;  //pointing to MtgChnlOperatorxj;
	double    m_dDivid;					  //

	int m_nListID;

public:
	int cleanInput2ChnlAry();
};

