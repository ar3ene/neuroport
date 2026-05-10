#include "stdafx.h"
#include "coregistration.h"

Ccoregistration::Ccoregistration(void)
{
}

Ccoregistration::~Ccoregistration(void)
{
}



// Function name	: Ccoregistration::rotateandtransmitPt
// Description	    : 
// Return type		: int 
// Argument         : double *in
// Argument         : double *out
int Ccoregistration::rotateandtransmitPt(double *in, double *out)
{
	double w[3];

	Multiply_Matrix_by_Vector(w, &R[0][0], 3, 3, in);
	Add_Vectors(out, w, T, 3); 


	return false;


}


// Function name	: Ccoregistration::coregistration
// Description	    : Get the rotation matrix R and translation vector T. Transforming pDipolePt to pMRIPt.  
// Return type		: int 
// Argument         : CFiducialxj* pDipolePt
// Argument         : CFiducialxj* pMRIPt
int Ccoregistration::coregistration(CFiducialxj* pDipolePt, CFiducialxj* pMRIPt)
{	
	double Input[3][nPts], Target[3][nPts];
	double u[3];
	double f1, f2, f0;
	
	//======================Processing pDipolePt=========================//
	//1.
	pDipolePt -> getLeftEar(f0, f1, f2);
	u[0] = (double)f0;
	u[1] = (double)f1;
	u[2] = (double)f2;
	Set_Column(&Input[0][0], u, 0, 3, nPts); 
	//2.
	pDipolePt -> getRightEar(f0, f1, f2);
	u[0] = (double)f0;
	u[1] = (double)f1;
	u[2] = (double)f2;
	Set_Column(&Input[0][0], u, 1, 3, nPts); 
	//3.
	pDipolePt -> getNasion(f0, f1, f2);
	u[0] = (double)f0;
	u[1] = (double)f1;
	u[2] = (double)f2;
	Set_Column(&Input[0][0], u, 2, 3, nPts); 

//	//4.
//	pDipolePt -> getRightEar(f0, f1, f2);
//	u[0] = (double)f0;
//	u[1] = (double)f1;
//	u[2] = (double)f2;
//	Set_Column(&Input[0][0], u, 3, 3, nPts); 
//	//5.
//	pDipolePt -> getRightEar(f0, f1, f2);
//	u[0] = (double)f0;
//	u[1] = (double)f1;
//	u[2] = (double)f2;
//	Set_Column(&Input[0][0], u, 4, 3, nPts); 
//	//6.
//	pDipolePt -> getRightEar(f0, f1, f2);
//	u[0] = (double)f0;
//	u[1] = (double)f1;
//	u[2] = (double)f2;
//	Set_Column(&Input[0][0], u, 5, 3, nPts); 

	//======================Processing pMRIPt=========================//
	//1.
	pMRIPt -> getLeftEar(f0, f1, f2);
	u[0] = (double)f0;
	u[1] = (double)f1;
	u[2] = (double)f2;
	Set_Column(&Target[0][0], u, 0, 3, nPts); 
	//2.
	pMRIPt -> getRightEar(f0, f1, f2);
	u[0] = (double)f0;
	u[1] = (double)f1;
	u[2] = (double)f2;
	Set_Column(&Target[0][0], u, 1, 3, nPts); 
	//3.
	pMRIPt -> getNasion(f0, f1, f2);
	u[0] = (double)f0;
	u[1] = (double)f1;
	u[2] = (double)f2;
	Set_Column(&Target[0][0], u, 2, 3, nPts); 

//	//4.
//	pMRIPt -> getRightEar(f0, f1, f2);
//	u[0] = (double)f0;
//	u[1] = (double)f1;
//	u[2] = (double)f2;
//	Set_Column(&Target[0][0], u, 3, 3, nPts); 
//	//5.
//	pMRIPt -> getRightEar(f0, f1, f2);
//	u[0] = (double)f0;
//	u[1] = (double)f1;
//	u[2] = (double)f2;
//	Set_Column(&Target[0][0], u, 4, 3, nPts); 
//	//6.
//	pMRIPt -> getRightEar(f0, f1, f2);
//	u[0] = (double)f0;
//	u[1] = (double)f1;
//	u[2] = (double)f2;
//	Set_Column(&Target[0][0], u, 5, 3, nPts); 

	//======================Processing pMRIPt=========================//
	//CICP *p;
	//p -> ICPCommon(R, T, (double *)Input, (double *)Target);
	CICP  p;
	p.ICPCommon(R, T, (double* )Input, (double* )Target);

	return false;
}

// Function name	: Set_Column
// Description	    : Set matrix A  column col to vector v
// Return type		: void 
// Argument         : double *A
// Argument         : double v[]	Source address of the column col to be inserted into the matrix A
// Argument         : int col		The column of matrix A to copy to the vector v
// Argument         : int nrows
// Argument         : int ncols
void Ccoregistration::Set_Column(double *A, double v[], int col, int nrows, int ncols)
{
   int i;

   for (A += col, i = 0; i < nrows; A += ncols, i++)
	   *A = v[i];
}

// Function name	: Add_Vectors
// Description	    : w = u + v
// Return type		: void 
// Argument         : double w[]
// Argument         : double u[]
// Argument         : double v[]
// Argument         : int n
void Ccoregistration::Add_Vectors(double w[], double u[], double v[], int n) 
{
   register int i;

   for (i = 0; i < n; i++)
	   w[i] = u[i] + v[i];
}

// Function name	: Multiply_Matrix_by_Vector
// Description	    : 
// Return type		: void 
// Argument         : double u[]	Pointer to the first element of the vector u
// Argument         : double *A		Pointer to the first element of the matrix A.
// Argument         : int nrows		The number of rows of the matrix A
// Argument         : int ncols     The number of columns of the matrices A 
// Argument         : double v[]    Pointer to the first element of the vector v
void Ccoregistration::Multiply_Matrix_by_Vector(double u[], double *A, int nrows, int ncols, double v[]) 
{
   int i,j;

   for (i = 0; i < nrows; A += ncols, i++) 
      for (u[i] = 0.0, j = 0; j < ncols; j++)
		  u[i] += A[j] * v[j];
}
int Ccoregistration::coregistrationxj(CFiducialxj* pDipolePt, CFiducialxj* pMRIPt, int nW, int nH, int nD, double fMSX, double fMSY, double fMSZ)
{
	//calculate the dipole coordinate, use the imported one;
	//for calculation, use the passed one, because the imaging may have changed.
	//however, the passed one has also get changed, so delimited it;
	CFiducialxj cf = *pMRIPt;
	double hdX = (fMSX*nW)/2;//the fiduciary x,y and z are not voxel anymore;
	double hdY = (fMSY*nH)/2;
	double hdZ = (fMSZ*nD)/2;
	cf.NLRITB[1].shiftFidPtPosition(hdX,hdY,hdZ);
	cf.NLRITB[2].shiftFidPtPosition(hdX,hdY,hdZ);
	cf.NLRITB[0].shiftFidPtPosition(hdX,hdY,hdZ);
	cf.NLRITB[3].shiftFidPtPosition(hdX,hdY,hdZ);
	cf.NLRITB[4].shiftFidPtPosition(hdX,hdY,hdZ);
	cf.NLRITB[5].shiftFidPtPosition(hdX,hdY,hdZ);

	return this->coregistration(&cf,pDipolePt);

}
