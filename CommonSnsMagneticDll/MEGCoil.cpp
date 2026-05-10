#include "stdafx.h"
#include "megcoil.h"
//int CMagCoil::s_IntegrationOrder = 0;
//int CMagCoil::s_NumSegments = 0;
//std::vector< double > CMagCoil::s_IntegrationCoefs;	

CMagCoil::CMagCoil(void)
{
	this->reset();
}

CMagCoil::~CMagCoil(void)
{
	//this->m_segments.clear();
}

int CMagCoil::reset(void)
{
	this->m_nNumTurns = 0;
	this->m_dArea = 0;
	this->m_dAlpha = 0;
	this->m_dRadius = 0;
	this->m_dUnitRatio=1;
	this->m_bEvaluated = false;
	this->m_nCoilShapeType = COIL_SHAP_UNKNOWN;
	this->m_sTypeName = "Coil";
	for(int i=0; i < 4; i++){
		this->m_dOrientA4[i]=0;
		this->m_dPositionA4[i] = 0;
		this->m_dNmlDirXYZ[i]=0;
		this->m_d3DVectXYRD[i] = 0;
		this->m_dFlat2DXY[i] = 0;
	}
	for(int i=0; i < 4; i++){
		for(int ii=0; ii < 3; ii++){
			this->m_B12p[i].o[ii]=0;
			this->m_B12p[i].p[ii]=0;
		}
	}
	this->m_bB12Evaluat = false;

	//this->s_IntegrationOrder = 0;
	//this->s_NumSegments = 0;
	//this->s_IntegrationCoefs.clear();
	//this->m_segments.clear();

	return true;
}

int CMagCoil::convertCTFm2xjCm(void)
{

	 double r = 10.0;///this->m_dUnitRatio;

	this->m_dPositionA4[0] *= r;
	this->m_dPositionA4[1] *= r;
	this->m_dPositionA4[2] *= r;
	this->m_dArea *= r;

 	this->m_dUnitRatio = r;


	return true;
}

int CMagCoil::convertNeuromagM2mm(void)
{

	 double r = 1000.0;///this->m_dUnitRatio;

	this->m_dPositionA4[0] *= r;
	this->m_dPositionA4[1] *= r;
	this->m_dPositionA4[2] *= r;
	this->m_dArea *= r;

 	this->m_dUnitRatio = r;


	return true;
}

int CMagCoil::getCoilTurns(void)
{
	return this->m_nNumTurns;
}

double CMagCoil::getCoilArea(void)
{
	return this->m_dArea;
}

//
//double CMagCoil::getCoilApha(void)
//{
//	m_dAlpha = (m_dArea*m_nNumTurns);
//
//	return m_dAlpha;
//}
