#include "stdafx.h"
#include "AmOpm.h"


CMagVapor::CMagVapor()
{
	this->reset();
}


CMagVapor::~CMagVapor()
{
}

int CMagVapor::reset(void)
{
 	this->m_nOpmShapeType = OPM_SHAP_UNKNOWN;
	this->m_sTypeName = "OPM";
	for (int i = 0; i < 4; i++) {
		this->m_dOrientA4[i] = 0;
		this->m_dPositionA4[i] = 0;
		this->m_dNmlDirXYZ[i] = 0;
		this->m_d3DVectXYRD[i] = 0;
		this->m_dFlat2DXY[i] = 0;
	}
	for (int i = 0; i < 4; i++) {
		for (int ii = 0; ii < 3; ii++) {
			this->m_B12p[i].o[ii] = 0;
			this->m_B12p[i].p[ii] = 0;
		}
	}
	this->m_bB12Evaluat = false;

	//this->s_IntegrationOrder = 0;
	//this->s_NumSegments = 0;
	//this->s_IntegrationCoefs.clear();
	//this->m_segments.clear();

	return true;
}
