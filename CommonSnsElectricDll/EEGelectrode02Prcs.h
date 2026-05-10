#pragma once
#include "EEGelectrode.h"
class   AFX_EXT_CLASS CEEGelectrode02Prcs : public CEEGelectrode {
public:
	CEEGelectrode02Prcs();
	~CEEGelectrode02Prcs();
public:
	double getRadiusFrom3DProjection(double dPhi);
	ELCTD_POS_NAME_PXYZ get3DPosition(double radius, double dTheta, double dPhi);
	ELCTD_POS_NAME_PXYZ get2DPosition(double dPhi, double dTheta);
};

