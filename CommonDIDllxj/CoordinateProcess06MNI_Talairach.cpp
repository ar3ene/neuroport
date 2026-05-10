#include "stdafx.h"
#include "CoordinateProcess06MNI_Talairach.h"


CCoordinateProcess06MNI_Talairach::CCoordinateProcess06MNI_Talairach()
{
}


CCoordinateProcess06MNI_Talairach::~CCoordinateProcess06MNI_Talairach()
{
}


int CCoordinateProcess06MNI_Talairach::MNI2Tal(double* pMxyz, double* pTxyz)
{
	pTxyz[0] = 0.88*pMxyz[0] - 0.8;
	pTxyz[1] = 0.97*pMxyz[1] - 3.32;
	pTxyz[2] = 0.05*pMxyz[1] + 0.88*pMxyz[2]-0.44;

	return true;
	//To get from McGill[MNI] - SPM96 - coordinates to Talairach 88 - SPM 95 coordinates:

	//X' = 0.88X-0.8

	//	Y' = 0.97Y-3.32

	//	Z' = 0.05Y+0.88Z-0.44"
	//Tfrm = [0.88 0 0 -0.8;0 0.97 0 -3.32; 0 0.05 0.88 -0.44;0 0 0 1];
}


int CCoordinateProcess06MNI_Talairach::MNI2Talx(double* pMxyz, double* pTxyz)
{
	if (pMxyz[2] >= 0) {
		pTxyz[0] = 0.99*pMxyz[0];
		pTxyz[1] = 0.9688*pMxyz[1] + 0.0460*pMxyz[2];
		pTxyz[2] = 0.0485*pMxyz[1] + 0.9189*pMxyz[2];

	} else {
		pTxyz[0] = 0.99*pMxyz[0];
		pTxyz[1] = 0.9688*pMxyz[1] + 0.0420*pMxyz[2];
		pTxyz[2] = 0.0485*pMxyz[1] + 0.8390*pMxyz[2];

	}

	return true;


	/*This algorithm gave me the following transformations :

	Above the AC(Z >= 0) :

		X'= 0.9900X

		Y'= 0.9688Y +0.0460Z

		Z'= -0.0485Y +0.9189Z

		Below the AC(Z < 0) :

		X'= 0.9900X

		Y'= 0.9688Y +0.0420Z

		Z'= -0.0485Y +0.8390Z
		
	upT = spm_matrix([0 0 0 0.05 0 0 0.99 0.97 0.92]);
    downT = spm_matrix([0 0 0 0.05 0 0 0.99 0.97 0.84]);
	
		*/
}

int CCoordinateProcess06MNI_Talairach::Tal2MNIx(double* pTxyz, double* pMxyz)
{
	if (pMxyz[2] >= 0) {
		pTxyz[0] = 0.99*pMxyz[0];
		pTxyz[1] = 0.9688*pMxyz[1] + 0.0460*pMxyz[2];
		pTxyz[2] = 0.0485*pMxyz[1] + 0.9189*pMxyz[2];

	} else {
		pTxyz[0] = 0.99*pMxyz[0];
		pTxyz[1] = 0.9688*pMxyz[1] + 0.0420*pMxyz[2];
		pTxyz[2] = 0.0485*pMxyz[1] + 0.8390*pMxyz[2];

	}

	return true;


	/*
	tal2mni(r):
	"""
	Convert coordinates (electrode locations) from Talairach to MNI space

	Parameters
	----------
	r : ndarray
	Coordinate locations (Talairach space)


	Returns
	----------
	results : ndarray
	Coordinate locations (MNI space)

	"""

	rotmat = np.array([[1, 0, 0, 0], [0, 0.9988, 0.0500, 0], [0, -0.0500, 0.9988, 0], [0, 0, 0, 1.0000]])
	up = np.array([[0.9900, 0, 0, 0], [0, 0.9700, 0, 0], [0, 0, 0.9200, 0], [0, 0, 0, 1.0000]])
	down = np.array([[0.9900, 0, 0, 0], [0, 0.9700, 0, 0], [0, 0, 0.8400, 0], [0, 0, 0, 1.0000]])

	% Transformation matrices, different zooms above/below AC
	rotn  = spm_matrix([0 0 0 0.05]);
	upz   = spm_matrix([0 0 0 0 0 0 0.99 0.97 0.92]);
	downz = spm_matrix([0 0 0 0 0 0 0.99 0.97 0.84]);
		
		*/
}


int CCoordinateProcess06MNI_Talairach::myPt2Tal(double* pM3d, double* pTal)
{
	if (!m_MeCoordTal.dAPM[0].bSet) return false;

	//first shift;
	double x = pM3d[0] - m_MeCoordTal.dAPM[0].x;
	double y = pM3d[1] - m_MeCoordTal.dAPM[0].y;
	double z = pM3d[2] - m_MeCoordTal.dAPM[0].z;

	//transform to Talairach;
	pTal[0] = -1.0*x; //Me right->Left To Tal: L2R;
	pTal[1] = -1.0*y; //Me A->P To Tal: P 2 A;
	pTal[2] = z; //Me I->S To Tal: I 2 S;

	return true;
}
