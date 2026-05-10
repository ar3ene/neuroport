#pragma once
#include "StimTrig.h"
class  AFX_EXT_CLASS  CStimTrig09File : public CStimTrig
{
public:
	CStimTrig09File();
	~CStimTrig09File();
public:
	int serializexj(CArchive& ar);
private:
	int serializexj20090701(CArchive& ar);
	int serializexj20200210(CArchive& ar);
};

