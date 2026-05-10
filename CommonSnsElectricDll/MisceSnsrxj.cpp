#include "stdafx.h"
#include "MisceSnsrxj.h"

CMisceSnsrxj::CMisceSnsrxj(void)
{
	this->m_sName = "Miscellaneous";
}

CMisceSnsrxj::~CMisceSnsrxj(void)
{
}


CMisceSnsrxj& CMisceSnsrxj::operator=(const CMisceSnsrxj& mis)
{
	m_nGeomType = mis.m_nGeomType;

	m_sName = mis.m_sName;

	return *this;
}
