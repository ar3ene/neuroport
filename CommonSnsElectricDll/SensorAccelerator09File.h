#pragma once
#include "SensorAccelerator.h"
class  AFX_EXT_CLASS   CSensorAccelerator09File : public CSensorAccelerator {
public:
	CSensorAccelerator09File();
	~CSensorAccelerator09File();
	int serializexj(CArchive& ar);
private:
	int serializexj20200428(CArchive& ar);
};

