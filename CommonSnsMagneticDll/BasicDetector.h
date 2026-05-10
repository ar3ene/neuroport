#pragma once
#include "..\CommonDIDllxj\DefineMegEegData.h"


class AFX_EXT_CLASS CBscMagSns {
public:
	CBscMagSns();
	~CBscMagSns();
public:
	CString m_sTypeName;		//detector name raw and show;

	double m_dPositionA4[4];   //3+1 for matrix;//x,y,z, junk
	double m_dOrientA4[4];     //3+1 for matrix;//x,y,z, junk;//r,theta,phi, junk // it is not true;

	//add by jing
	double m_dNmlDirXYZ[4];     //x,y, z;
	double m_d3DVectXYRD[4];    //x,y, rotation;
	double m_dFlat2DXY[4];      //

	double m_dUnitVctX4[4]; /**< Coil coordinate system x-axis unit vector, rx,ry,rz, rw */
	double m_dUnitVctY4[4]; /**< Coil coordinate system y-axis unit vector, rx,ry,rz, rw */
	double m_dUnitVctZ4[4]; /**< Coil coordinate system z-axis unit vector, rx,ry,rz, rw */


	//forward/inverse need;
	BOOL m_bEvaluated;        //evaluation flag	 of the coil/Opm sensor;
	MEG_FIELD m_B12p[12];       //forward B evaluation points -- up to 12 point integration
	BOOL      m_bB12Evaluat;    //forward B12 valuation flag


	int 	m_nNumTurns;	  // number of turns making up the coil  or sense & turns (close-spaced)
	double  m_dRadius;        // coil radius
	double	m_dArea;		  // _effective area of coil
	double  m_dAlpha;         // = m_dArea X  m_nNumTurns
	double  m_dUnitRatio;      //Unit ratio;

	int     m_nCoilShapeType;  /**< What kind of coil. */

	//Neuromag 2014;
	double m_dBaseLine;		   //from the 1st coil to the second one?
	double m_dCoilSide;		   //
	//may add in the future;

public:
	static int spherical2Cartesian(double dR, double dTheta, double dPhi, double& dX, double& dY, double& dZ, bool bNormalize);
	static int spherical2CartesianVSM(double dR, double dTheta, double dPhi, double& dX, double& dY, double& dZ, bool bNormalize);
	static int flatten3Dto2D(double dX, double dY, double dZ, double& dX2d, double& dY2d);
	static int project3Dto2D(double dX, double dY, double dZ, double r, double& dX2d, double& dY2d);
public:
	int getCoilVctXYRr(double& dXo, double& dYo, double& dZo);
	int getNmlDirXYZ(double& dXo, double& dYo, double& dZo);
	int getNmlDirXYZf(double& dXo, double& dYo, double& dZo);
	int getCoilPositionD(double& dXp, double& dYp, double& dZp);
	int getCoilPositionF(float& dXp, float& dYp, float& dZp); //D3D only support float!?
	int setCoilPosition(double x, double y, double z);
	int orient2DirXYZW_VctXYRD(void);
	int matlab2xjCoordinate(double& x, double& y, double& z);
	double* getPosP4(void);
	double* getOriP4(void);

	double getMagApha();

};

