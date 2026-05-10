#include "stdafx.h"
#include "megcoilxj.h"

CMagCoilxj::CMagCoilxj(void)
{
}

CMagCoilxj::~CMagCoilxj(void)
{
}

CMagCoilxj& CMagCoilxj::operator =(const CMagCoilxj& coil)
{
	this->m_bEvaluated = coil.m_bEvaluated;
	this->m_nNumTurns = coil.m_nNumTurns;
	this->m_dRadius = coil.m_dRadius;
	this->m_dArea = coil.m_dArea;
	this->m_dAlpha = coil.m_dAlpha;
	this->m_dUnitRatio = coil.m_dUnitRatio;
	this->m_nCoilShapeType = coil.m_nCoilShapeType;
	this->m_sTypeName = coil.m_sTypeName;
	for(int i=0;i < 4;i++){
		this->m_dPositionA4[i] = coil.m_dPositionA4[i];
		this->m_dOrientA4[i] = coil.m_dOrientA4[i];
		this->m_dNmlDirXYZ[i] = coil.m_dNmlDirXYZ[i];
		this->m_d3DVectXYRD[i] = coil.m_d3DVectXYRD[i];
		this->m_dFlat2DXY[i] = coil.m_dFlat2DXY[i];

		this->m_dUnitVctX4[i] = coil.m_dUnitVctX4[i];
		this->m_dUnitVctY4[i] = coil.m_dUnitVctY4[i];
		this->m_dUnitVctZ4[i] = coil.m_dUnitVctZ4[i];
	}

	for(int i=0;i < 12;i++){
		for(int ii=0;ii < 3;ii++){
			this->m_B12p[i].o[ii] = coil.m_B12p[i].o[ii];
			this->m_B12p[i].p[ii] = coil.m_B12p[i].p[ii];
		}
	}

	this->m_bB12Evaluat = coil.m_bB12Evaluat;
	this->m_dBaseLine = coil.m_dBaseLine;
	this->m_dCoilSide = coil.m_dCoilSide;


	return *this;
	//
	//this->s_IntegrationOrder = coil.s_IntegrationOrder;
	//this->s_NumSegments = coil.s_NumSegments;
	////remove all elements in  integration = coil.
	//s_IntegrationCoefs.clear();
	//__int64 nSize = coil.s_IntegrationCoefs.size();
	//if(nSize > 0){
	//	for( __int64 i=0;i < nSize; i++){
	//		double& tmp = coil.s_IntegrationCoefs.at(i);
	//		s_IntegrationCoefs.push_back(tmp);// iterator 
	//	}
	//}
	//save segments = coil.
	//m_segments.clear();
 //	nSize = coil.m_segments.size();
	//if(nSize > 0){
 //		for( int i=0;i < nSize;i++){
	//		m_segments[i] = coil.m_segments[i];
 //		}
	//}

}
