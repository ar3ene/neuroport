#pragma once

#define MEMONTAGE_TYPE_NONE  -1
#define MEMONTAGE_BSC_REFCHNL  0
#define MEMONTAGE_STD_AVRGCHNL 1
#define MEMONTAGE_PRO_COMNREFX  2
#define MEMONTAGE_ADV_INDVREFX  3


class AFX_EXT_CLASS CMtgChnlIdNamexj
{
public:
	CMtgChnlIdNamexj();
	~CMtgChnlIdNamexj();
public:
	int m_nChnlID;
	CString m_sChnlName;

	int m_nListID;
public:
	CMtgChnlIdNamexj& operator=(const CMtgChnlIdNamexj& ChnlIdNam);
};

