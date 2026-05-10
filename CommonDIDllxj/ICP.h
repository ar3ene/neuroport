#pragma once

#include <math.h>                            
#include <float.h>   

#define nPts 6 

class  AFX_EXT_CLASS CICP
{
public:
	CICP(void);
	~CICP(void);

protected:
	void Jacobi_Cyclic_Method(double eigenvalues[], double *eigenvectors, double *A, int n);
	void Zero_Matrix(double *A, int nrows, int ncols);
	void Zero_Vector(double *A, int n);
	double Trace_of_Matrix(double *A, int n);
	void Subtract_Vectors(double w[], double u[], double v[], int n);
	double Vector_L2_Norm_Square(double v[], int n);
	void Get_Column(double v[], double *A, int col, int nrows, int ncols);
	void Multiply_Matrix_by_Vector(double u[], double *A, int nrows, int ncols, double v[]);
	void Add_Vectors(double w[], double u[], double v[], int n); 
	void Copy_Vector(double *d, double *s, int n);
	void Divide_3d_Vector_by_Scalar(double *v, double x); 
	void Multiply_Vector_by_Vector(double *A, int nrows, int ncols, double u[], double v[]);
	void Add_Matrices(double *C, double *A, double *B, int nrows, int ncols);
	void Copy_Matrix(double *A, double *B, int nrows, int ncols);
	void Divide_3x3_Matrix_by_Scalar(double *A, double x); 
	void Subtract_Matrices_3x3(double *C, double *A, double *B);
	void Transpose_Square_Matrix( double *A, int n ); 
	void Multiply_Matrix_by_Scalar(double *A, double x, int nrows, int ncols); 
	void Set_Column(double *A, double v[], int col, int nrows, int ncols);
	void Identity_Matrix_3x3(double A[3][3]);

	void ICP(double R[3][3], double *T, double *input, double *target);


public:
	void ICPCommon(double R[3][3], double *T, double *input, double *target);
	int CICP_A(int init);           // protected constructor used by dynamic creation

};
