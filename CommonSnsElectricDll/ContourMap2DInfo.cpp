#include "stdafx.h"
#include "ContourMap2DInfo.h"


CContourMap2DInfo::CContourMap2DInfo(void)
	: m_bSnsLocNml2Siz(0)
{
	this->m_fMe3dCntMapXmax = 0;
	this->m_fMe3dCntMapXmin = 0;
	this->m_fMe3dCntMapYmax = 0;
	this->m_fMe3dCntMapYmin = 0;
	this->m_fMe3dCntMapZmax = 0;
	this->m_fMe3dCntMapZmin = 0;
	//
	this->m_f2dCntMapXmin = 0;
	this->m_f2dCntMapXmax = 0;
	this->m_f2dCntMapYmin = 0;
	this->m_f2dCntMapYmax = 0;
	this->m_f2dCntMapScale = 1;

}


CContourMap2DInfo::~CContourMap2DInfo(void)
{
}
