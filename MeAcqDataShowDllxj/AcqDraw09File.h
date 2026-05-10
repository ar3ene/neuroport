#pragma once
#include "AcqDraw08ShowOptimize.h"
class AFX_EXT_CLASS CAcqDraw09File : public CAcqDraw08ShowOptimize {
public:
	CAcqDraw09File();
	~CAcqDraw09File();
protected:
	//int _serializex(CArchive& ar, bool bReadMagic=true);

public:
	int serializexj(CArchive& ar);
protected:
protected:
	int _01BaseSerialPen(CArchive& ar, CPen& pen);
	int _02serializeFont(CArchive& ar, CFont& f);

private:
 
	int serialize20170619(CArchive& ar);
};

