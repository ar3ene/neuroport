#include "stdafx.h"
#include "BasicDetector.h"


CBscMagSns::CBscMagSns()
{
	m_dUnitRatio = 1.0;

	this->m_sTypeName = "None";
	for (int i = 0; i < 4; i++) {
		this->m_dOrientA4[i] = 0;
		this->m_dPositionA4[i] = 0;
		this->m_dNmlDirXYZ[i] = 0;
		this->m_d3DVectXYRD[i] = 0;
		this->m_dFlat2DXY[i] = 0;
	}

}


CBscMagSns::~CBscMagSns()
{
}

int  CBscMagSns::getCoilVctXYRr(double& dXo, double& dYo, double& dZo)
{
	dXo = this->m_d3DVectXYRD[0];
	dYo = this->m_d3DVectXYRD[1];
	dZo = this->m_d3DVectXYRD[2];

	return true;
}

int CBscMagSns::spherical2Cartesian(double dR, double dTheta, double dPhi, double& dX, double& dY, double& dZ, bool bNormalize)
{
	//double R = fabs(dR);
	double x = dR* sin(dTheta)* sin(dPhi);  //Y = R* Sin(phi)*Sin(theta)
	double y = dR* cos(dPhi);				// z = R* Cos(phi);
	double z = dR *sin(dPhi)*cos(dTheta);    //X = R* Sin(phi) *Cos(theta)
	if (bNormalize) {
		double n = ::sqrt(x*x + y*y + z*z);
		x /= n;
		y /= n;
		z /= n;
	}

	dX = x;
	dY = y;
	dZ = z;

	return true;
	//standard cartesian coordinates:
	//x->right;
	//y->back;
	//z->up;
	//X = (Dist)*( sin( (M_PI/180.0) * (90-Dec) ) ) * ( cos( (M_PI/180.0)*RA ) );
	// 
	//  Y = (Dist)*( sin( (M_PI/180.0) * (90-Dec) ) ) * ( sin( (M_PI/180.0)*RA ) );
	// 
	//  Z = (Dist)*( cos( (M_PI/180.0) * (90-Dec) ) );

	//double x = R* sin(dTheta)* sin(dPhi);  //Y = R* Sin(phi)*Sin(theta)
	//double y = R* cos(dPhi);					 // z = R* Cos(phi);
	//double z = R *sin(dPhi)*cos(dTheta);//X = R* Sin(phi) *Cos(theta)


}

int CBscMagSns::spherical2CartesianVSM(double dR, double dTheta, double dPhi, double& dX, double& dY, double& dZ, bool bNormalize)
{
	//This is same as dipole;
	//x->z, y->x, z->y;
	dX = dR * sin(dTheta) * sin(dPhi);   // Y = R Sin(Beta) Sin(Alpha)
	dY = dR * cos(dTheta);                   // R Cos(Beta)
	dZ = dR * sin(dTheta) * cos(dPhi); // R Sin(Beta) Cos(Alpha)

	if (bNormalize) {
		double nml = ::sqrt(dX*dX + dY*dY + dZ*dZ);
		dX /= nml;
		dY /= nml;
		dZ /= nml;
	}

	return true;
	/*
	To convert a vector from spherical to Cartesian coordinates use:

	X = R Sin(Beta) Cos(Alpha)
	Y = R Sin(Beta) Sin(Alpha)
	Z = R Cos(Beta)
	Where:
	R = length (magnitude) of the vector
	Beta = polar angle of vector (i.e. angle from Z-axis)
	Alpha = azimuthal angle of vector (i.e. angle off X-axis in X-Y
	plane)
	*/
}

int CBscMagSns::getNmlDirXYZ(double& dXo, double& dYo, double& dZo)
{
	dXo = this->m_dNmlDirXYZ[0];
	dYo = this->m_dNmlDirXYZ[1];
	dZo = this->m_dNmlDirXYZ[2];
	return true;
}

int CBscMagSns::getNmlDirXYZf(double& dXo, double& dYo, double& dZo)
{
	dXo = this->m_dNmlDirXYZ[0];
	dYo = this->m_dNmlDirXYZ[1];
	dZo = this->m_dNmlDirXYZ[2];
	return true;
}

int CBscMagSns::getCoilPositionD(double& dXp, double& dYp, double& dZp)
{
	dXp = this->m_dPositionA4[0];
	dYp = this->m_dPositionA4[1];
	dZp = this->m_dPositionA4[2];

	return true;
}

int CBscMagSns::getCoilPositionF(float& dXp, float& dYp, float& dZp)
{
	dXp = this->m_dPositionA4[0];
	dYp = this->m_dPositionA4[1];
	dZp = this->m_dPositionA4[2];

	return true;
}

int CBscMagSns::setCoilPosition(double x, double y, double z)
{
	this->m_dPositionA4[0] = x;
	this->m_dPositionA4[1] = y;
	this->m_dPositionA4[2] = z;

	return true;
}
int CBscMagSns::orient2DirXYZW_VctXYRD(void)
{
	//The ctf orientation is not in spherical coordinate, it is in cartesian coordinate;

	//changed to xj coordinates during reading;
	double x = this->m_dOrientA4[0];
	double y = this->m_dOrientA4[1];
	double z = this->m_dOrientA4[2];


	//1. calculate normalized direction for coils;
	const double  v = ::sqrt(x*x + y*y + z*z);
	if (0.0 == v) {
		this->m_dNmlDirXYZ[0] = 0;
		this->m_dNmlDirXYZ[1] = 0;
		this->m_dNmlDirXYZ[2] = 0;
		this->m_dNmlDirXYZ[3] = 0;
		this->m_d3DVectXYRD[0] = 0;
		this->m_d3DVectXYRD[1] = 0;
		this->m_d3DVectXYRD[2] = 0;
		this->m_d3DVectXYRD[3] = 0;
		return false;
	}

	//1. set normalized direction;
	this->m_dNmlDirXYZ[0] = x / v;
	this->m_dNmlDirXYZ[1] = y / v;
	this->m_dNmlDirXYZ[2] = z / v;
	this->m_dNmlDirXYZ[3] = v;

	//2. calculate GLopen rotation 
	//Determine the Rotation Angle
	if (z == 0.0) {
		z = 0.0000001;   //make sure every sensor work;s
	}
	static double r2d = (180) / 3.1415926538;//(PI=3.14159265358979323846264338327950288419716939937510);	
	double ax = acos(z / v); // rotation angle
	if (z <= 0.0) ax = -ax;

	//Determine the Axis of Rotation
	this->m_d3DVectXYRD[0] = -y*z;
	this->m_d3DVectXYRD[1] = +x*z;
	this->m_d3DVectXYRD[2] = ax;///r2d;
	this->m_d3DVectXYRD[3] = r2d*ax;	//degree;

	return true;
}

int CBscMagSns::matlab2xjCoordinate(double& x, double& y, double& z)
{
	//matlab is same as CTF, EEG lab;
	//x->z, y->x, z->y;

	double jz = x;// in my system z is towards the nose in openGL;
	double jx = y;
	double jy = z;

	x = jx;
	y = jy;
	z = jz*(-1.0);	   //z is away from noise in D3D;

	return 0;
	//Matlab/EEGLAB/CTF Cartesian coordinates. Here. x is towards the nose,
	//y is towards the left ear, and z towards the vertex. Note that the first
	//column (x) is -Y in a Matlab 3-D plot, the second column (y) is X in a
	//matlab 3-D plot, and the third column (z) is Z.
	//Fields: channum x y z label
	//Sample: 
	//1 .950 .308 -.035 Fp1
	//2 .950 -.308 -.035 Fp2
	//3 0 .719 .695 C3
	//4 0 -.719 .695 C4

}

int CBscMagSns::flatten3Dto2D(double dX, double dY, double dZ, double& dX2d, double& dY2d)
{
	//#ifndef M_PI_2
#define M_PI_2 1.57079632679489661923
#define M_PI   3.14159265358979323846

	double	r, r2, theta, phi;
	r2 = (dX *dX) + (dY*dY);
	r = sqrt(r2 + dZ*dZ);

	if (r2 >= r*r) {
		phi = M_PI_2;//M_PI_2      1.57079632679489661923
	} else if (dZ >= 0) {
		phi = asin(sqrt(r2) / r);
	} else {
		phi = M_PI - asin(sqrt(r2) / r);
	}

	if (!(dY || dX)) {
		theta = 0.0;
	} else {
		theta = atan2(dY, dX);
	}

	const  double NormCoef = M_PI_2 * 1.2;
	//double* p2d = new double[2];
	dX2d = phi * cos(theta) / NormCoef;
	dY2d = phi * sin(theta) / NormCoef;

	//PPoint unWrapedPoint(x);

	return true;
}

int CBscMagSns::project3Dto2D(double dX, double dY, double dZ, double r, double& dX2d, double& dY2d)
{
	//rad = Zrad / 2;
	//
	//t = (Z + rad) * ( 1/rad );
	//
	//Xt = X .* t;
	//Yt = Y .* t;

	double rz = fabs(r);
	if (rz == 0) {
		return false;
	}
	double t = 1 + dZ / rz;
	dX2d = dX / t;
	dY2d = dY / t;


	return true;
}

double* CBscMagSns::getPosP4(void)
{
	return this->m_dPositionA4;
}

double* CBscMagSns::getOriP4(void)
{
	return this->m_dOrientA4;
}


double CBscMagSns::getMagApha()
{

	m_dAlpha = (m_dArea*m_nNumTurns);

	return m_dAlpha;

}
