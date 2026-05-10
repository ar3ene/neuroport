#pragma once
#include <vector>
#include "LxyzRxyz.h"

//typedef std::vector<CLxyzRxyz> vPOx;

class  AFX_EXT_CLASS CLxyzRxyzSets
{
	CLxyzRxyzSets();
	~CLxyzRxyzSets();
public:
	std::vector<CLxyzRxyz> m_vPox;
	int m_nMaxSns;
	int m_nRefSnsID;
	int m_nStylusID;

public:

};

