#pragma once
#include <math.h>
#include "..\CommonDIDllxj\DefineMegEegData.h"
#include "..\CommonSnsElectricDll\Geomxj.h"
#include "BasicDetectorxj.h"

//typedef struct MEG_OPM_NAME_POS_TYPE
//{
//	CString  sName;
//	double   dPosX;
//	double   dPosY;
//	double   dPosZ;
//	double   dOrnX;
//	double   dOrnY;
//	double   dOrnZ;
//	int      nChnlType;	//jing
//}MEG_OPM_NAME_POS_TYPE;


class AFX_EXT_CLASS CMagVapor : public CBscMagSnsxj
{
public:
	CMagVapor();
	~CMagVapor();
public:
	BOOL m_bEvaluated;        //evaluation flag	 of the coil

	int m_nOpmShapeType;

	MEG_FIELD m_B12p[12];       //forward B evaluation points -- up to 12 point integration
	BOOL      m_bB12Evaluat;    //forward B12 valuation flag

public:
	int reset(void);
};

//int 	m_nNumTurns;	  // number of turns making up the coil  or sense & turns (close-spaced)
//double  m_dRadius;        // coil radius
//double	m_dArea;		  // _effective area of coil
//double  m_dAlpha;         // = m_dArea X  m_nNumTurns
//double  m_dUnitRatio;      //Unit ratio;
