#pragma once
#include "MtgChnlOperatorxj.h"
#include "MtgChnlIdNamexj.h"

class AFX_EXT_CLASS  CMtgUnit4CommonRefxj
{
public:
	CMtgUnit4CommonRefxj();
	~CMtgUnit4CommonRefxj();
public:
	CPtrArray m_paInput1ChnlIdName;	  ////input 1: just keep the channel ID and Name;

	CString m_sInput2ChnlAryName;	 //input 2;	 all input 1 channel link to this common reference;
	CPtrArray m_paInput2ChnlAryOperator;  //pointing to MtgChnlOperatorxj;
	double    m_dDivid;					  //

	int m_bMtgWorkBackup;

public:


	int cleanMontageCrInfo();
	int serialize(CArchive& ar);
private:
	int serialize20160704(CArchive& ar);
};

