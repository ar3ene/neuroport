#pragma once
#include "SeegProbe09File.h"

class AFX_EXT_CLASS CSeegProbexj : public CSeegProbe09File
{
public:
	CSeegProbexj();
	~CSeegProbexj();
public:
	CSeegProbexj& operator=(const CSeegProbexj& sep);
};

