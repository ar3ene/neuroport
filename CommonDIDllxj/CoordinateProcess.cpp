#include "stdafx.h"
#include "CoordinateProcess.h"

CCoordinateProcess::CCoordinateProcess(void)
{
}

CCoordinateProcess::~CCoordinateProcess(void)
{
}

int CCoordinateProcess::cvtCtf_D3Dxj(double& x, double& y, double& z)
{
	//x-> -z, y->x, z->y;
	double nx = x;
	double ny = y;
	double nz = z;
 	
	x = ny;
	y = nz;
	z = nx*(-1.0);//from openGL->D3D (z is reversed, 2011.2.9)

	return true;
}

int CCoordinateProcess::cvtCtf_D3Dxj_rotat(double& rx, double& ry, double& rz)
{
	//x-> -z, y->x, z->y;
	double nx = rx;
	double ny = ry;
	double nz = rz;
 	
	rx = ny;
	ry = nz;
	rz = nx;//*(-1.0)from openGL->D3D (z is reversed, 2011.2.9)

	return true;
}

int CCoordinateProcess::cvtCtf_D3DxjA3(double* pA)
{
	ASSERT(pA);
	return cvtCtf_D3Dxj(pA[0],pA[1],pA[2]);
}

int CCoordinateProcess::cvtCtf_OpenGL(double& x, double& y, double& z)
{
	double nx = x;//openGL 
	double ny = y;
	double nz = z;
	
	//This is same as dipole;
	//x->z, y->x, z->y;
	
	x = ny;
	y = nz;
	z = nx;

	return true;
}
int CCoordinateProcess::cvtD3Dxj_ctf(double& x, double& y, double& z)
{
	//x->y, y->z, z-> -x;
	double nx = x;
	double ny = y;
	double nz = z;
 	
	x = nz*(-1.0);//from D3D (z is reversed, 2011.2.9)
	y = nx;
	z = ny;

	return true;
}

int CCoordinateProcess::cvtD3Dxj_ctf_Rotat(double& rx, double& ry, double& rz)
{
	//x->y, y->z, z-> -x;
	double nx = rx;
	double ny = ry;
	double nz = rz;
 	
	rx = nz; //*(-1.0); rotation may not need the -1.0;
	ry = nx;
	rz = ny;

	return true;
}

int CCoordinateProcess::cvtD3Dxj_ctfA3(double* pA)
{
	ASSERT(pA);
	return cvtD3Dxj_ctf(pA[0],pA[1],pA[2]);
}


int CCoordinateProcess::cleanPtrBal(CPtrArray& ptA)
{
	INT_PTR nOld = ptA.GetSize();
	for (INT_PTR i = 0; i < nOld; i++) {
		ME_BRAIN_POINT_LABEL* pBal = (ME_BRAIN_POINT_LABEL*)ptA.GetAt(i);
		if (pBal) delete pBal;
	}
	ptA.RemoveAll();

	return true;
}
