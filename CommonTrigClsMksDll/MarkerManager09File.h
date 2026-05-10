#pragma once
#include "MarkerManager.h"

class  AFX_EXT_CLASS CMarkerManager09File : public CMarkerManager
{
public:
	CMarkerManager09File(void);
	~CMarkerManager09File(void);

public:
	int serializeMLM(CArchive& ar);
private:
	int serialize20060616(CArchive& ar);
 	int serialize20140516(CArchive& ar);
 	int serialize20170702(CArchive& ar);

};
