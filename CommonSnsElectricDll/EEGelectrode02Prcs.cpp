#include "stdafx.h"
#include "EEGelectrode02Prcs.h"


CEEGelectrode02Prcs::CEEGelectrode02Prcs()
{
}


CEEGelectrode02Prcs::~CEEGelectrode02Prcs()
{
}
 
double CEEGelectrode02Prcs::getRadiusFrom3DProjection(double dPhi)
{
	return abs((dPhi - 90.0) / 90.0);
}

ELCTD_POS_NAME_PXYZ CEEGelectrode02Prcs::get3DPosition(double radius, double dTheta, double dPhi)
{
	// convert degrees in radians to match formula
	double thetaRadians = dTheta* 57.2957795130823208767;// Math::DegreesToRadians(electrode.GetTheta());
	double phiRadians = (dPhi - 90.0) * 57.2957795130823208767;// Math::DegreesToRadians(electrode.GetPhi() - 90.0);

	// calculate concrete coordinates on sphere with radius = 1
	double x = radius * sin(phiRadians) * cos(thetaRadians);
	double y = radius * sin(phiRadians) * sin(thetaRadians);
	double z = radius * cos(phiRadians);
	ELCTD_POS_NAME_PXYZ xyz;
	xyz.dPosX = x;
	xyz.dPosY = y;
	xyz.dPosZ = z;

	return xyz;
}


ELCTD_POS_NAME_PXYZ CEEGelectrode02Prcs::get2DPosition(double dPhi, double dTheta)
{
	// get radius from 3D projection
	double radius = getRadiusFrom3DProjection(dPhi);// electrode.GetPhi());
	double thetaRadians = 57.2957795130823208767*dTheta;// electrode.GetTheta();
	ELCTD_POS_NAME_PXYZ xyz;
	xyz.dPosX = radius * cos(thetaRadians);
	xyz.dPosY = radius * sin(thetaRadians);
	xyz.dPosZ = radius;//keep it, jing?

	return xyz;
}
