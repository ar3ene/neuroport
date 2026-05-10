#include "stdafx.h"
#include "Geomxj.h"

CGeomxj::CGeomxj(void)
: m_bHasMEGSnsr(false)
, m_bHasEEGSnsr(false)
//, m_bHasVCSnsr(false)
, m_bHasMiscSnsr(false)
, m_nGeomType(GEOM_NONE)
{
}

CGeomxj::~CGeomxj(void)
{
}


int CGeomxj::reset(void)
{
	m_nGeomType = GEOM_NONE;

	return true;
}


int CGeomxj::getChnlGeomType()
{
	return m_nGeomType;
}
