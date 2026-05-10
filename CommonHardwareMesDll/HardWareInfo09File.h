#pragma once
#include "HardWareInfo02Process.h"

class   AFX_EXT_CLASS CHardWareInfo09File : public CHardWareInfo02Process
{
public:
	CHardWareInfo09File();
	~CHardWareInfo09File();
	int serializexj(CArchive& ar);
	int serialize20200210(CArchive& ar);
	int openChnlDataStd();
	int saveChnlDataStd();
};

