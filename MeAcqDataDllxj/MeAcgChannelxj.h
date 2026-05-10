#pragma once
#include "MeAcgChannel09File.h"

class AFX_EXT_CLASS CMeAcgChannelxj : public CMeAcgChannel09File
{
public:
	CMeAcgChannelxj();
	~CMeAcgChannelxj();
public:
	int copyChannelInfo(CMeAcgChannelxj* pChnl);
	int operateChnl(CMeAcgChannelxj* pChnlA, CMeAcgChannelxj* pChnlB, bool bInit, int nOperator);


	int setChnlGeom(CAcqChnlGeomxj* pChnlGeom);
};

