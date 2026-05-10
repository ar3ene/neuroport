#pragma once
#include "Fiducialxj.h"
#include "Spherexj.h"
#include "ICPSfr.h"


class  AFX_EXT_CLASS Ccoregistration
{
public:
	Ccoregistration(void);
	~Ccoregistration(void);
public:
	double R[3][3], T[3];

public:
	int coregistration(CFiducialxj* pFidMRI, CFiducialxj* pFidDipole);
    int rotateandtransmitPt(double *in, double *out);

private:
	void Set_Column(double *A, double v[], int col, int nrows, int ncols);
	void Add_Vectors(double w[], double u[], double v[], int n);
	void Multiply_Matrix_by_Vector(double u[], double *A, int nrows, int ncols, double v[]);


public:
	int coregistrationxj(CFiducialxj* pDipolePt, CFiducialxj* pMRIPt, int nW, int nH, int nD, double fMSX, double fMSY, double fMSZ);
};
