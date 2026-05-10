#include "stdafx.h"
#include "CoordinateProcess03Neuromag_CTF.h"


CCoordinateProcess03Neuromag_CTF::CCoordinateProcess03Neuromag_CTF(void)
{
}


CCoordinateProcess03Neuromag_CTF::~CCoordinateProcess03Neuromag_CTF(void)
{
}


int CCoordinateProcess03Neuromag_CTF::setCtfPosOri(double* pPos, double* pOri, int coordFrame)
{
//	CPoint3Dd posInFifDC; // coil position in fiff device coord.
//	CPoint3Dd oriInFifDC;
//	CPoint3Dd posInFifHC; // coil position in fiff head coord.
//	CPoint3Dd oriInFifHC;
//
//	// The sensor positions in the fif may be in device or head coordinate. So we first transform
//	// whatever was stored in the fif into the fif device coordinate system.
//	//transformPoint( coilPos, coordFrame, FIFFV_COORD_DEVICE, coordTrans, &posInFifDC );
//
//  	if ( srcCoordFrame == destCoordFrame )
//	{
//		// Do nothing. The pt is already in destination coord sys.
//		*ptInDestCoord = ptInSrcCoord;
//		return;
//	}
//
//	// Transform to device coordinates using the supplied transformation matrix.
//	if ( srcCoordFrame == coordTrans.from )
//	{
//		// Apply forward transformation to get destination.
//		*ptInDestCoord = MathUtil::translatePoint( MathUtil::rotatePoint(ptInSrcCoord, coordTrans.rot), coordTrans.move );
//	}
//	else
//	{
//		// Apply inverse transformation to get destination.
//		*ptInDestCoord = MathUtil::translatePoint( MathUtil::rotatePoint(ptInSrcCoord, coordTrans.invrot), coordTrans.invmove );
//	}
//
//
//	transformOrientation( coilOri, coordFrame, FIFFV_COORD_DEVICE, coordTrans, &oriInFifDC );
//
//	// Then do the same for transforming to the fif head coordinate.
//	transformPoint( coilPos, coordFrame, FIFFV_COORD_HEAD, coordTrans, &posInFifHC );
//	transformOrientation( coilOri, coordFrame, FIFFV_COORD_HEAD, coordTrans, &oriInFifHC );
//
//#if 0
//	if ( s_useNeuromagCoordSys )
//	{
//		// Copy results into the CTF coil structure.
//		MathUtil::copyPoint3DToArray( posInFifDC, ctfCoil->posWrtDewar);
//		MathUtil::copyPoint3DToArray( oriInFifDC, ctfCoil->oriWrtDewar );
//		MathUtil::copyPoint3DToArray( posInFifHC, ctfCoil->posWrtHead);
//		MathUtil::copyPoint3DToArray( oriInFifHC, ctfCoil->oriWrtHead );
//		return;
//	}
//#endif
//
//	// CTF definition of the head coordinate system based on the cardinal (fiducial) points is
//	// different than Neuromag's. Therefore once we have the coil pos in the fiff head coordinates,
//	// we have to transform them to the CTF head coords.
//
//	Point3D posInCtfDC; // coil position in ctf dewar coord.
//	Point3D oriInCtfDC;
//	Point3D posInCtfHC; // coil position in ctf head coord.
//	Point3D oriInCtfHC;
//
//	// Transform from fiff device coord to ctf dewar coord system.
//	posInCtfDC = MathUtil::transformPointToCoordSys( posInFifDC, s_ctfDewarCoordSysWrtFifDeviceCoordSys );
//	oriInCtfDC = MathUtil::rotatePointToCoordSys( oriInFifDC, s_ctfDewarCoordSysWrtFifDeviceCoordSys );
//
//	// Transform from fiff head coord to ctf head coord system.
//	posInCtfHC = MathUtil::transformPointToCoordSys( posInFifHC, s_ctfHeadCoordSysWrtFifHeadCoordSys );
//	oriInCtfHC = MathUtil::rotatePointToCoordSys( oriInFifHC, s_ctfHeadCoordSysWrtFifHeadCoordSys );
//
//	// Copy results into the CTF coil structure.
//	MathUtil::copyPoint3DToArray( posInCtfDC, ctfCoil->posWrtDewar);
//	MathUtil::copyPoint3DToArray( oriInCtfDC, ctfCoil->oriWrtDewar );
//	MathUtil::copyPoint3DToArray( posInCtfHC, ctfCoil->posWrtHead);
//	MathUtil::copyPoint3DToArray( oriInCtfHC, ctfCoil->oriWrtHead );

	return false;
}
