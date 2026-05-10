// MEMCxyzFA.cpp: implementation of the CMEMCxyzFA class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MEMCxyzFA.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMEMCxyzFA::CMEMCxyzFA()
{

}

CMEMCxyzFA::~CMEMCxyzFA()
{

}

CMEMCxyzFA& CMEMCxyzFA::operator =(CMEMCxyzFA &xyzFA)
{
	this->nXyzF = xyzFA.nXyzF;
	for(int i=0; i< this->nXyzF; i++){
		this->aXyzF[i] = xyzFA.aXyzF[i];
	}

	return *this;
}
