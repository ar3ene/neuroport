#pragma once
#include "BrainRegion02Prcs.h"
class AFX_EXT_CLASS  CBrainRegion09File : public CBrainRegion02Prcs {
public:
	CBrainRegion09File();
	~CBrainRegion09File();
public:
	int openBrainPointLabel();
 
	int saveBrainPointLabel();
 
public:
	int serializeBpt(CArchive& ar);

private:
	int serializeBpt20190912(CArchive& ar);
	int serializeBpt20190917(CArchive& ar);
public:

};

