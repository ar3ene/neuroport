#pragma once
#include "StmTrgAcqAry.h"
class  AFX_EXT_CLASS  CStmTrgAcqAry09File : public CStmTrgAcqAry {
public:
	CStmTrgAcqAry09File();
	~CStmTrgAcqAry09File();
public:
	int serializexj(CArchive& ar);
private:
	int serializexj20090701(CArchive& ar);
	int serializexj20200210(CArchive& ar);
};

