#pragma once
class AFX_EXT_CLASS CContourMap2DInfo
{
public:
	CContourMap2DInfo(void);
	~CContourMap2DInfo(void);
public:
	//trial contour mapp in 3D;
	double m_fMe3dCntMapXmin;
	double m_fMe3dCntMapXmax;
	double m_fMe3dCntMapYmin;
	double m_fMe3dCntMapYmax;
	double m_fMe3dCntMapZmin;
	double m_fMe3dCntMapZmax;

	//contour map in 2D (projected);
	double m_f2dCntMapXmin;
	double m_f2dCntMapXmax;
	double m_f2dCntMapYmin;
	double m_f2dCntMapYmax;
	double m_f2dCntMapScale;

	int m_bSnsLocNml2Siz;


};

