#pragma once
#include <math.h>
#include "..\CommonSnsElectricDll\Geomxj.h"
#include "BasicDetectorxj.h"

class   AFX_EXT_CLASS CMagCoil : public CBscMagSnsxj
{
public:
	CMagCoil(void);
	~CMagCoil(void);
public:


public:
	int convertCTFm2xjCm(void);
	int convertNeuromagM2mm(void);
public:
	int reset(void);
	int getCoilTurns(void);
	double getCoilArea(void);
	//double getCoilApha(void);
	int  setCoilPosition(double x, double y, double z);
};

//#include "Geomxj.h"

//typedef union MD_3DP{
//	struct			{ double x,y,z, junk;} c;
//	struct 			{ double r,theta,phi, junk ;} s;
//	double 			point[4];
//} MD_3DP;
//
//typedef union MD_2DP{
//	struct			{ double x,y; } c;
//	struct			{ double r,theta; } p;
//	double			point[2];
//} MD_2DP;
//// 'COIL' -- the PHYSICAL coil data
//typedef struct {
//	MEG_FIELD	origin;		// coil origin vectors
//	double		radius;		// coil radius
//	int		    SenseTurns;	// sense & turns (close-spaced)
//	MEG_FIELD	B[12];		// B evaluation points -- up to 12 point integration
//	int		Evaluated;	// evaluation flag
//}CTF_COIL;




	//
	//static int s_IntegrationOrder;	   //this is useless?
	//static int s_NumSegments;
	//static std::vector< double > s_IntegrationCoefs;	
	//typedef struct SegmentRec{
	//	double	point[4];
	//	double	weight;
	//} SegmentRec;
	//std::vector< CMagCoil::SegmentRec >	m_segments;
//public:
//	friend class CNeuromagLoadEvok09Raw;
//	friend class CNeuromagLoadEvok;
//	friend class CNeuromagLoadEvokxj;
//	friend class CMEGSensorxj;
//
//	friend class CForwardChnlxj;
//
//	friend class CMDataForward02PreFwdProcess;
//	friend class CMDataForward03PostFwdProcess;
//
//	friend class CMForward;
//	friend class CMForward03Snsr06Bxyz;
//	friend class CMForward03Snsr03XYZ;
//	friend class CMForward03Snsr01Bpo;
//	friend class CMForward03Snsr02LfAxl;
//	friend class CMForward03Snsr04LfOpt;
//
//	friend class CMEGSensor;
//	friend class CCTF2006MEGRead2Resources;
//	friend class CDlgMEGSensorSetup;
//	friend class CMDChannel9File;
//
//	friend class CMultiModalUtility02Meg02;
//	friend class CMultiModalUtility02Meg01;
//	friend class CDlgRotateTranslateFI;
//
//	friend class CBiomag4DRead06ChnlData;
//	friend class CCardioMag36ChnlRead03Info;
//	friend class CGenetesisMcg03Info;
//	friend class CQuspinMagSns03Info;

//
// 	int convertCTFCoil2XJcoordinate(void);
//
//int CMagCoil::convertCTFCoil2XJcoordinate(void)
//{
//	//This is same as dipole;
//	//x->z, y->x, z->y;	
//
//	//location;
//	//double nx = this->m_dPositionA4[0];
//	double nx = this->m_dPositionA4[0]*(-1.0);	   //from openGl -> d3d ( z is reversed, 201009-26
//	double ny = this->m_dPositionA4[1];
//	double nz = this->m_dPositionA4[2];
// 	this->m_dPositionA4[0] = ny;
//	this->m_dPositionA4[1] = nz;
//	this->m_dPositionA4[2] = nx;
//
//	//orientation;
//	//nx = this->m_dOrientA4[0];
//	nx = this->m_dOrientA4[0]*(-1.0);
//	ny = this->m_dOrientA4[1];
//	nz = this->m_dOrientA4[2];
// 	this->m_dOrientA4[0] = ny;
//	this->m_dOrientA4[1] = nz;
//	this->m_dOrientA4[2] = nx;
//
//
//	return true;
//}
//
//
// 'SENSOR' -- the PHYSICAL MEG sensor data
//typedef struct {
//	MEG_FIELD		origin;		// sensor origin vectors
//	CTF_COIL		*Coil;		// Coil[] -- coil array for sensor
//	int		NumCoils;	// number of coils in sensor
////	double		gain;		// sensitivity (Tesla/Volt)
//	double		LocalSphere[3];	// local sphere origin for sensor
//}CTF_SENSOR;

/* CTF format;
typedef struct CoilRec_ext
{  
	d3_point_ext	position;	//* position of coil /
	d3_point_ext	orient;		//* orientation of coil /
	Int16 		numturns;	//* number of turns making up the coil /
	SDouble		area;		/* area of coil	/
} CoilRec_ext;

/*
typedef struct CoilRec_ext
{  
	d3_point_ext	position;	/* position of coil  
	d3_point_ext	orient;		/* orientation of coil  
	Int16			numturns;	/* number of turns making up the coil  
	short			reserved1;	/* pad out to the next 8 byte boundary  
	short			reserved2;
	short			reserved3;
	SDouble			area;		/* area of coil	 
} CoilRec_ext __PACKED__ ;

*/
// 'COIL' -- the PHYSICAL coil data
//typedef struct {
//	FIELD		origin;		// coil origin vectors
//	double		radius;		// coil radius
//	int		SenseTurns;	// sense & turns (close-spaced)
//	FIELD		B[12];		// B evaluation points -- up to 12 point integration
//	int		Evaluated;	// evaluation flag
//} COIL;
/*	

Well, if you're trying to produce a unit-length vector (I believe OpenGL uses those a lot), I think these are the steps you'll want to take:

Note: I'm going to use degrees just because they are easier to picture in my head...

Let's say your angle vector, vAngle, is (37, 23, 124).

First you'll need some variables to hold some temporary values (let's use rX, rY, rZ).

:: Create a vector, called vDirection with (1, 0, 0). Right now, if there were no rotations necessary, it would point to the right edge of the screen.

:: Rotate vDirection on the z-axis.

  Here's some pseudo-code:

   rX = (vDirection.x * cos(vAngle.m_posXYZW[2])) + (vDirection.y * sin(vAngle.z))
   rY = (-VDirection.x * sin(vAngle.z)) + (vDirection.y * cos(vAngle.z))
  
   vDirection.x = rX
   VDirection.y = rY
  
   (vDirection.z won't be affected)

:: Rotate vDirection on the y-axis. Use basically the same code but use rX, rZ, and vAngle.y instead of the previous ones.

:: Rotate vDirection on the x-axis. Same as before, but use rY, rZ, and vAngle.x.


This should work, but just make sure that you put the sin()'s and cos()'s in the right spots, and also be careful with your signs (+/-).

vDirection doesn't necessarily need to start as (1, 0, 0). vDirection.x could be any number (even 572.94848...), but if it is a different number make sure you make the entire vector unit-length in the end. Here's how you do that:

l = sqrt(vDirection.x^2 + vDirection.y^2 + vDirection.z^2)
vDirection.x = vDirection.x / l
vDirection.y = vDirection.y / l
vDirection.z = vDirection.z / l

... which is just the pythagorean theorem in 3D.

But make a note that with this "code"), you could never end up with vDirection being (1, 1, 1) or even (0, 1, 1). The unit-length vector of (0, 1, 1) would be (0, 1/sqrt(2), 1/sqrt(2)) - I think.

Hope I helped and good luck with everything! Bringing rotations into the whole picture gives way to many new possibilities.

:: Rotate vDirection on the z-axis.

   double rX = (vDirection.x * cos(vAngle.z)) + (vDirection.y * sin(vAngle.z))
   double rY = (-VDirection.x * sin(vAngle.z)) + (vDirection.y * cos(vAngle.z))
	vDirection.x = rX
    VDirection.y = rY

	:: Rotate vDirection on the y-axis. 
	Use basically the same code but use rX, rZ, and vAngle.y instead of the previous ones.
    rX = (vDirection.x * cos(vAngle.y)) + (vDirection.z * sin(vAngle.y))
   double rZ = (-VDirection.x * sin(vAngle.y)) + (vDirection.z * cos(vAngle.y))

*/