#pragma once
#include "MEGSensor.h"
class AFX_EXT_CLASS CMEGSensor09File : public CMEGSensor {
public:
	CMEGSensor09File();
	~CMEGSensor09File();
public:
	int serializexj(CArchive& ar);
private:
	int serialize20080101(CArchive& ar);
	int serialize20091117(CArchive& ar);
	int serialize20140513(CArchive& ar);
	int serialize20190201(CArchive& ar);

public:
	int serialize20200210(CArchive& ar);
};

