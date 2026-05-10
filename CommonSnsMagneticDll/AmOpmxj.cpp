#include "stdafx.h"
#include "AmOpmxj.h"


CMagVaporxj::CMagVaporxj()
{
}


CMagVaporxj::~CMagVaporxj()
{
}


CMagVaporxj& CMagVaporxj::operator=(const CMagVaporxj& opm)
{
	this->m_nOpmShapeType = opm.m_nOpmShapeType;
 	this->m_sTypeName = opm.m_sTypeName;
 	this->m_bB12Evaluat = opm.m_bB12Evaluat;

	for (int i = 0; i < 4; i++) {
		this->m_dPositionA4[i] = opm.m_dPositionA4[i];
		this->m_dOrientA4[i] = opm.m_dOrientA4[i];
		this->m_dNmlDirXYZ[i] = opm.m_dNmlDirXYZ[i];
		this->m_d3DVectXYRD[i] = opm.m_d3DVectXYRD[i];
		this->m_dFlat2DXY[i] = opm.m_dFlat2DXY[i];

		this->m_dUnitVctX4[i] = opm.m_dUnitVctX4[i];
		this->m_dUnitVctY4[i] = opm.m_dUnitVctY4[i];
		this->m_dUnitVctZ4[i] = opm.m_dUnitVctZ4[i];
	}

	for (int i = 0; i < 12; i++) {
		for (int ii = 0; ii < 3; ii++) {
			this->m_B12p[i].o[ii] = opm.m_B12p[i].o[ii];
			this->m_B12p[i].p[ii] = opm.m_B12p[i].p[ii];
		}
	}
 

	return *this;
}
