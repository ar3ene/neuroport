#include "stdafx.h"
#include "SensorAccelerator.h"


CSensorAccelerator::CSensorAccelerator()
	: m_nAccDir(ACCLT_DIR_NONE)
	, m_sName(_T(""))
	, m_sInfo(_T(""))
{
	m_nGeomType = GEOM_SNS_ACC;
}


CSensorAccelerator::~CSensorAccelerator()
{
}
