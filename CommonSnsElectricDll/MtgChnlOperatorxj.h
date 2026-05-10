#pragma once

class AFX_EXT_CLASS CMtgChnlOperatorxj
{
public:
	CMtgChnlOperatorxj();
	~CMtgChnlOperatorxj();
public:
	CString m_sName;
	int     m_nChnlID;
	double  m_dOperator; //-1.0, 0, 1.0;

public:
 	CMtgChnlOperatorxj& operator=(const CMtgChnlOperatorxj& mCo);
};

