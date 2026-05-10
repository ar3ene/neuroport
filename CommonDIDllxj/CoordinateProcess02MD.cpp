#include "stdafx.h"
#include "CoordinateProcess02MD.h"

CCoordinateProcess02MD::CCoordinateProcess02MD(void)
{
}

CCoordinateProcess02MD::~CCoordinateProcess02MD(void)
{
}

int CCoordinateProcess02MD::setFidsXj2Ctf(const CFiducialxj& fidXj, CPoint3Du& na, CPoint3Du& le, CPoint3Du& re)
{
	double x,y,z;
	//nasion;
	x = fidXj.NLRITB[0].m_posXYZW[0];
	y = fidXj.NLRITB[0].m_posXYZW[1];
	z = fidXj.NLRITB[0].m_posXYZW[2];
	cvtD3Dxj_ctf(x,y,z);
	na.c.x = x;
	na.c.y = y;
	na.c.z = z;

	//left ear;
	x = fidXj.NLRITB[1].m_posXYZW[0];
	y = fidXj.NLRITB[1].m_posXYZW[1];
	z = fidXj.NLRITB[1].m_posXYZW[2];
	cvtD3Dxj_ctf(x,y,z);
	le.c.x = x;
	le.c.y = y;
	le.c.z = z;

	//right ear;
	x = fidXj.NLRITB[2].m_posXYZW[0];
	y = fidXj.NLRITB[2].m_posXYZW[1];
	z = fidXj.NLRITB[2].m_posXYZW[2];
	cvtD3Dxj_ctf(x,y,z);
	re.c.x = x;
	re.c.y = y;
	re.c.z = z;
	 
	return true;
}

int CCoordinateProcess02MD::setXjFid2CtfFid(const CFiducialxj& fidXj, Fid3Points& fidCtf)
{
	return setFidsXj2Ctf(fidXj,fidCtf.nasion,fidCtf.leftEar,fidCtf.rightEar);
}
int CCoordinateProcess02MD::setFidsCtf2Xj(const CPoint3Du& na, const CPoint3Du& le, const CPoint3Du& re, CFiducialxj& fidXj)
{
	double x,y,z;

	//nasion
	x = na.c.x;
	y = na.c.y;
	z = na.c.z;
	cvtCtf_D3Dxj(x,y,z);
	fidXj.setNasionf(x,y,z);

	//left ear;
	x = le.c.x;
	y = le.c.y;
	z = le.c.z;
	cvtCtf_D3Dxj(x,y,z);
	fidXj.setLeftEarf(x,y,z);

	//right ear;
	x = re.c.x;
	y = re.c.y;
	z = re.c.z;
	cvtCtf_D3Dxj(x,y,z);
	fidXj.setRightEarf(x,y,z);

	return true;
}


int CCoordinateProcess02MD::setPuCtf2XjA4(const CPoint3Du& Pctf, double Axj[4])
{
	double x,y,z;
	x = Pctf.c.x;
	y = Pctf.c.y;
	z = Pctf.c.z;
	cvtCtf_D3Dxj(x,y,z);
	Axj[0] = x;
	Axj[1] = y;
	Axj[2] = z;

	return true;
}
