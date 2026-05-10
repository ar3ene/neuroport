#include "stdafx.h"
#include "FiduciaryPt02Prcs.h"

CFiduciaryPt02Prcs::CFiduciaryPt02Prcs(void)
{
}

CFiduciaryPt02Prcs::~CFiduciaryPt02Prcs(void)
{
}

int CFiduciaryPt02Prcs::flipX2Y()
{
	double tmp = m_posXYZW[0];
	m_posXYZW[0] = m_posXYZW[1];
	m_posXYZW[1] = tmp;
	return true;
}

int CFiduciaryPt02Prcs::flipX2Z()
{
	double tmp = m_posXYZW[0];
	m_posXYZW[0] = m_posXYZW[2];
	m_posXYZW[2] = tmp;

	return true;
}

int CFiduciaryPt02Prcs::flipY2Z()
{
	double tmp = m_posXYZW[1];
	m_posXYZW[1] = m_posXYZW[2];
	m_posXYZW[2] = tmp;

	return true;
}
