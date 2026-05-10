#pragma once
#include "StmTrgAcqAry09File.h"

class  AFX_EXT_CLASS CStmTrgAcqAryxj : public CStmTrgAcqAry09File {
public:
	CStmTrgAcqAryxj();
	~CStmTrgAcqAryxj();
public:
	int setupTrig();
	CStmTrgAcqAryxj& operator=(const CStmTrgAcqAryxj& trig);

};

