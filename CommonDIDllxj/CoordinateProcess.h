#pragma once
#include "Fiducialxj.h"
#include "DefineCoordinate.h"
#include "BrainRegionxj.h"


class AFX_EXT_CLASS CCoordinateProcess
{
public:
	CCoordinateProcess(void);
	~CCoordinateProcess(void);
public:
	MI_COORD_D3D	   m_MeCoordD3D;
	MI_COORD_TALAIRACH m_MeCoordTal;
	MI_COORD_MNI       m_MeCoordMni;

	CBrainRegionxj m_area2LabelMe;
 
	CBrainRegionxj m_area2LabelTal;
 
	CBrainRegionxj m_area2LabelMni;
 
public:
	static int cvtCtf_D3Dxj(double& x, double& y, double& z);
	static int cvtCtf_D3DxjA3(double* pA);
	static int cvtCtf_D3Dxj_rotat(double& rx, double& ry, double& rz);

	static int cvtD3Dxj_ctf(double& x, double& y, double& z);
	static int cvtD3Dxj_ctfA3(double* pA);
	static int cvtD3Dxj_ctf_Rotat(double& rx, double& ry, double& rz);

	static int cvtCtf_OpenGL(double& x, double& y, double& z);
	int cleanPtrBal(CPtrArray& ptA);
};
