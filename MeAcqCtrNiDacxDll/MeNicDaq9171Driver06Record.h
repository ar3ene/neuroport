#pragma once
#include "MeNicDaq9171Driver03Setup.h"
class   AFX_EXT_CLASS CMeNicDaq9171Driver06Record : public CMeNicDaq9171Driver03Setup
{
public:
	CMeNicDaq9171Driver06Record();
	~CMeNicDaq9171Driver06Record();
public:
	int s0ReadNi32SC1();
	int s0ReadNi32SCn();
};

