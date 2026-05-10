// Facexyz.cpp: implementation of the CFacexyz class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Facexyz.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CFacexyz::CFacexyz()
{
	this->Xmax = false;
	this->Xmin = false;
	this->Ymax = false;
	this->Ymin = false;
	this->Zmax = false;
	this->Zmin = false;
}

CFacexyz::~CFacexyz()
{

}

int CFacexyz::turnFacesOff()
{
	this->Xmax = false;
	this->Xmin = false;
	this->Ymax = false;
	this->Ymin = false;
	this->Zmax = false;
	this->Zmin = false;
		return true;

}

int CFacexyz::turnFacesOn()
{
	this->Xmax = true;
	this->Xmin = true;
	this->Ymax = true;
	this->Ymin = true;
	this->Zmax = true;
	this->Zmin = true;
	return true;

}
