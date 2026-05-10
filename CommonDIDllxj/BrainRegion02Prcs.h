#pragma once
#include "BrainRegion.h"
class  AFX_EXT_CLASS   CBrainRegion02Prcs : public CBrainRegion {
public:
	CBrainRegion02Prcs();
	~CBrainRegion02Prcs();
	int getPointBrainRegion(double x, double y, double z);
};

