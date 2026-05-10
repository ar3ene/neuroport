// MEMC9Parms.cpp: implementation of the CMEMC9Parms class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MEMC9Parms.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMEMC9Parms::CMEMC9Parms()
{
	reset();
}

CMEMC9Parms::~CMEMC9Parms()
{

}

int CMEMC9Parms::reset()
{
	this->maxX = (float)0;
	this->maxY = (float)0;
	this->maxZ = (float)0;
	this->minX = (float)0;
	this->minY = (float)0;
	this->minZ = (float)0;
	this->ranX = (float)0;
	this->ranY = (float)0;
	this->ranZ = (float)0;
		return true;

}

int CMEMC9Parms::trace(CString info)
{

	TRACE(_T("%s %m_fLX%f %m_fLY%f %m_fLZ%f %f:%f:%f \n"), info,minX, maxX, minY, maxY, minZ, maxZ, ranX, ranY, ranZ);
		return true;

}

int CMEMC9Parms::updateRange()
{
	this->ranX = maxX - minX;
	this->ranY = maxY - minY;
	this->ranZ = maxZ - minZ;
	ASSERT(ranX >= 0);
	ASSERT(ranY >= 0);
	ASSERT(ranZ >= 0);
	return true;
}

int CMEMC9Parms::updateRange(float x, float y, float z)
{
	//
	if(x < this->minX) this->minX = x;
	else if(x > this->maxX) this->maxX = x;

	if(y <  this->minY) this->minY = y;
	else if(y > this->maxY) this->maxY = y;

	if(z <  this->minZ) this->minZ = z;
	else if(z > this->maxZ) this->maxZ = z;

	//
	this->ranX = maxX - minX;
	this->ranY = maxY - minY;
	this->ranZ = maxZ - minZ;

	//
	ASSERT(ranX >= 0);
	ASSERT(ranY >= 0);
	ASSERT(ranZ >= 0);
	return true;
}


float CMEMC9Parms::getMaxRange() const
{
	float mr = this->ranX;
	if(mr < this->ranY) mr = this->ranY;
	if(mr < this->ranZ) mr = this->ranZ;

	return mr;
}

int CMEMC9Parms::serialize(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << this->maxX;
		ar << this->maxY;
		ar << this->maxZ;
		ar << this->minX;
		ar << this->minY;
		ar << this->minZ;
		ar << this->ranX;
		ar << this->ranY;
		ar << this->ranZ;
	}else{
		ar >> this->maxX;
		ar >> this->maxY;
		ar >> this->maxZ;
		ar >> this->minX;
		ar >> this->minY;
		ar >> this->minZ;
		ar >> this->ranX;
		ar >> this->ranY;
		ar >> this->ranZ;
	}
	return true;
}
