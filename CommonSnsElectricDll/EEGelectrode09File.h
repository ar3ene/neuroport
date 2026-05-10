#pragma once
#include "EEGelectrode02Prcs.h"

class AFX_EXT_CLASS CEEGelectrode09File : public CEEGelectrode02Prcs
{
public:
	CEEGelectrode09File(void);
	~CEEGelectrode09File(void);
public:
	int serializexj(CArchive& ar);
private:
	int serialize20090701(CArchive& ar);
	int serialize20151013(CArchive& ar);
	int serialize20160216(CArchive& ar);
	int serialize20161122(CArchive& ar);
	int serialize20170725(CArchive& ar);
	int serialize20200210(CArchive& ar);
};
