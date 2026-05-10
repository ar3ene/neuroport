#include "stdafx.h"
#include "icp.h"

CICP::CICP(void)
{
}

CICP::~CICP(void)
{
}
int CICP::CICP_A(int init)
{
	CICP();
	return true;
}


void CICP::ICPCommon(double R[3][3], double *T, double *input, double *target)
{

	ICP(R, T, input, target);

}


// Function name	: ICP
// Description	    : 
// Return type		: void 
// Argument         : double R[3][3]	The rotation matrix.
// Argument         : double *T			The transmit vector.
// Argument         : double *input		The input points.
// Argument         : double *target	The reference points.
void CICP::ICP(double R[3][3], double *T, double *input, double *target)
{
	int i, j;

	//Find the closet points.
	double u[3], v[3], w[3];
	double m, t;
	int cp[nPts];//the closet points.

	for(i = 0; i < nPts; i++){		
		Get_Column(u, input, i, 3, nPts);

		Get_Column(v, target, 0, 3, nPts);
		Subtract_Vectors(w, u, v, 3);
		m = Vector_L2_Norm_Square(w, 3);
		cp[i] = 0;
		for(j = 1; j < nPts; j++){			
			Get_Column(v, target, j, 3, nPts);
			Subtract_Vectors(w, u, v, 3);  
			t = Vector_L2_Norm_Square(w, 3);
			if(t <= m){
				cp[i] = j;
				m = t;
			}
		}
	}

	//Initializing the Rotation matrix and the Quaternions
	double q[7];//the Quaternions

	Identity_Matrix_3x3(R);
    Zero_Vector(q, 7);
	q[0] = 1.0;

	//Main loop.
	double err = 2.0e-4;//The tolerance.
	int itermax = 10000;//The maximum of iteration.

	double rot_temp[3];
	double qt[3];

	int iter = 0;
	double f1 = 0.0, f2 = 0.0;

	for(;;){


		// Calculation of the mean square distance
		f1 = f2;
		f2 = 0;
		for(i = 0; i < nPts; i++){

			Get_Column(u, input, i, 3, nPts);
			Multiply_Matrix_by_Vector(rot_temp, &R[0][0], 3, 3, u);   

			Get_Column(u, target, cp[i], 3, nPts);
			Subtract_Vectors(v, u, rot_temp, 3);
			qt[0] = q[4];
			qt[1] = q[5];
			qt[2] = q[6];
			Subtract_Vectors(w, v, qt, 3);
			f2 += Vector_L2_Norm_Square(w, 3) / nPts;
		}

  
		// Calculation centre of mass of template image P & target image X 
		double mp[3], mx[3];//centre of mass
		Zero_Vector(u, 3);
		for(i = 0; i < nPts; i++){
			Get_Column(v, input, i, 3, nPts);
			Add_Vectors(w, u, v, 3);
			Copy_Vector(u, w, 3);
		}
		Divide_3d_Vector_by_Scalar(u, nPts);
		Copy_Vector(mp, u, 3);

		Zero_Vector(u, 3);
		for(i = 0; i < nPts; i++){
			Get_Column(v, target, i, 3, nPts);
			Add_Vectors(w, u, v, 3);
			Copy_Vector(u, w, 3);
		}
		Divide_3d_Vector_by_Scalar(u, nPts);
		Copy_Vector(mx, u, 3);


		// Calculation of the co-variance matrix
		double covarmat[3][3];//the co-variance matrix
		double A[3][3], B[3][3], C[3][3], D[3][3];

		Zero_Matrix(&A[0][0], 3, 3);
		for(i = 0; i < nPts; i++){
			Get_Column(u, input, i, 3, nPts);
			Get_Column(v, target, i, 3, nPts);
			Multiply_Vector_by_Vector(&B[0][0], 3, 3, u, v); 
			Add_Matrices(&covarmat[0][0], &A[0][0], &B[0][0], 3, 3);
			Copy_Matrix(&A[0][0], &covarmat[0][0], 3, 3);
		}

		Divide_3x3_Matrix_by_Scalar(&covarmat[0][0], nPts);
		Multiply_Vector_by_Vector(&A[0][0], 3, 3, mp, mx); 
		Subtract_Matrices_3x3(&B[0][0], &covarmat[0][0], &A[0][0]);
		Copy_Matrix(&covarmat[0][0], &B[0][0], 3, 3);

		// Calculation of the Q matrix 
		double Q[4][4];

		Transpose_Square_Matrix(&B[0][0], 3);
		Subtract_Matrices_3x3(&A[0][0], &covarmat[0][0], &B[0][0]);//A

		Identity_Matrix_3x3(C);
		Multiply_Matrix_by_Scalar(&C[0][0], covarmat[0][0] + covarmat[1][1] + covarmat[2][2], 3, 3); 
		Add_Matrices(&D[0][0], &covarmat[0][0], &B[0][0], 3, 3);
		Subtract_Matrices_3x3(&B[0][0], &D[0][0], &C[0][0]);//T

		Q[0][0] = covarmat[0][0] + covarmat[1][1] + covarmat[2][2];
		Q[0][1] = A[1][2];
		Q[0][2] = A[2][0];
		Q[0][3] = A[0][1];

		Q[1][0] = A[1][2];
		Q[1][1] = B[0][0];
		Q[1][2] = B[0][1];
		Q[1][3] = B[0][2];

		Q[2][0] = A[2][0];
		Q[2][1] = B[1][0];
		Q[2][2] = B[1][1];
		Q[2][3] = B[1][2];
		
		Q[3][0] = A[0][1];
		Q[3][1] = B[2][0];
		Q[3][2] = B[2][1];
		Q[3][3] = B[2][2];

		// Updating the quartenions to the eigenvector corresponding to the largest eigenvalue
		double eigenvalues[4], eigenvectors[4][4];
		
		Jacobi_Cyclic_Method(eigenvalues, (double *)eigenvectors, (double *)Q,  4); 

		int ind;
		double t = eigenvalues[0];
		for(i = 0; i < 4; i++){
			if(eigenvalues[i] >= t){
				t = eigenvalues[i];
				ind = i;
			}
		}

		for(i = 0; i < 4; i++)
			q[i] = eigenvectors[i][ind];

		// Updating the rotation matrix as per the new quartenions    
		R[0][0] = q[0] * q[0]  +  q[1] * q[1] - q[2] * q[2] - q[3] * q[3];
		R[0][1] = 2 * (q[1] * q[2]  -  q[0] * q[3]);
		R[0][2] = 2 * (q[1] * q[3]  +  q[0] * q[2]);

		R[1][0] = 2 * (q[1] * q[2]  +  q[0] * q[3]);
		R[1][1] = q[0] * q[0] + q[2] * q[2] - q[1] * q[1] - q[3] * q[3];
		R[1][2] = 2 * (q[2] * q[3]  -  q[0] * q[1]);

		R[2][0] = 2 * (q[1] * q[3]  -  q[0] * q[2]);
		R[2][1] = 2 * (q[2] * q[3]  +  q[0] * q[1]);
		R[2][2] = q[0] * q[0]  +  q[3] * q[3] - q[1] * q[1] - q[2] * q[2];

		// Updating the translation vector    
		Multiply_Matrix_by_Vector(v, &R[0][0], 3, 3, mp);  
		Subtract_Vectors(w, mx, v, 3);//qT

		for(i = 4; i < 7; i++)
			q[i] = w[i - 4];

		iter++;

		// Checking for maximum error allowed    
		if((iter >= 2 && f1 - f2 < err) || iter >= itermax) 
			break;
			

	}//

	// Get the transmit.
	for(i = 4; i < 7; i++)
		T[i - 4] = q[i];



}

// Function name	: Set_Column
// Description	    : Set matrix A  column col to vector v
// Return type		: void 
// Argument         : double *A
// Argument         : double v[]	Source address of the column col to be inserted into the matrix A
// Argument         : int col		The column of matrix A to copy to the vector v
// Argument         : int nrows
// Argument         : int ncols
void CICP::Set_Column(double *A, double v[], int col, int nrows, int ncols)
{
   int i;

   for (A += col, i = 0; i < nrows; A += ncols, i++)
	   *A = v[i];
}


// Function name	: Multiply_Matrix_by_Scalar
// Description	    : Multiply each element of the matrix A by the scalar x
// Return type		: void 
// Argument         : double *A
// Argument         : double x
// Argument         : int nrows
// Argument         : int ncols
void CICP::Multiply_Matrix_by_Scalar(double *A, double x, int nrows, int ncols) 
{
   register int n = nrows * ncols - 1;
   
   for (; n >= 0; n--)
	   A[n] *= x;
}



// Function name	: Transpose_Square_Matrix
// Description	    : 
// Return type		: void 
// Argument         : double *A
// Argument         : int n
void CICP::Transpose_Square_Matrix( double *A, int n ) 
{
   double *pA, *pAt;
   double temp;
   int i,j;

   for (i = 0; i < n; A += n + 1, i++) {
      pA = A + 1;
      pAt = A + n;
      for (j = i+1 ; j < n; pA++, pAt += n, j++) {
         temp = *pAt;
         *pAt = *pA;
         *pA = temp;
      } 
   }
}


// Function name	: Subtract_Matrices_3x3
// Description	    : Subtract the 3x3 matrix B from the 3x3 matrix A to form the 3x3 matrix  C
// Return type		: void 
// Argument         : double *C
// Argument         : double *A
// Argument         : double *B
void CICP::Subtract_Matrices_3x3(double *C, double *A, double *B) 
{
   C[0] = A[0] - B[0];
   C[1] = A[1] - B[1];
   C[2] = A[2] - B[2];
   C[3] = A[3] - B[3];
   C[4] = A[4] - B[4];
   C[5] = A[5] - B[5];
   C[6] = A[6] - B[6];
   C[7] = A[7] - B[7];
   C[8] = A[8] - B[8];
}

// Function name	: Divide_3x3_Matrix_by_Scalar
// Description	    : Divide each element of the matrix A by the scalar x
// Return type		: void 
// Argument         : double *A
// Argument         : double x
void CICP::Divide_3x3_Matrix_by_Scalar(double *A, double x) 
{
   double z = 1.0 / x;

   A[0] *= z;
   A[1] *= z;
   A[2] *= z;
   A[3] *= z;
   A[4] *= z;
   A[5] *= z;
   A[6] *= z;
   A[7] *= z;
   A[8] *= z;
}



// Function name	: Copy_Matrix
// Description	    : 
// Return type		: void 
// Argument         : double *A		the destination matrix
// Argument         : double *B     the source matrix
// Argument         : int nrows
// Argument         : int ncols
void CICP::Copy_Matrix(double *A, double *B, int nrows, int ncols)
{
   int n = nrows * ncols;

   for (; n > 0; n--) *A++ = *B++;
}


// Function name	: Add_Matrices
// Description	    : C = A + B
// Return type		: void 
// Argument         : double *C
// Argument         : double *A
// Argument         : double *B
// Argument         : int nrows
// Argument         : int ncols
void CICP::Add_Matrices(double *C, double *A, double *B, int nrows, int ncols) 
{
   register int i;
   register int n = nrows * ncols;

   for (i = 0; i < n; i++)
	   C[i] = A[i] + B[i];
}



// Function name	: Multiply_Vector_by_Vector
// Description	    : A = u * v;
// Return type		: void 
// Argument         : double *A
// Argument         : int nrows		The number of rows of the matrix A and the number of components of the column vector u.
// Argument         : int ncols		The number of columns of the matrices A and the number of components of the row vector v.
// Argument         : double u[]
// Argument         : double v[]
void CICP::Multiply_Vector_by_Vector(double *A, int nrows, int ncols, double u[], double v[])
{
   int i,j;

   for (i = 0; i < nrows; i++) {
      for (j = 0; j < ncols; j++)
		  *A++ = u[i] * v[j];
   }
}

// Function name	: Divide_3d_Vector_by_Scalar
// Description	    : 
// Return type		: void 
// Argument         : double *v
// Argument         : double x		Scalar which divides each element of the vector v
void CICP::Divide_3d_Vector_by_Scalar(double *v, double x) 
{
   double z = 1.0 / x;

   v[0] *= z;
   v[1] *= z;
   v[2] *= z;
}

// Function name	: Copy_Vector
// Description	    : 
// Return type		: void 
// Argument         : double *d
// Argument         : double *s
// Argument         : int n
void CICP::Copy_Vector(double *d, double *s, int n)
{
   for (; n > 0; n--)
	   *d++ = *s++;
}

// Function name	: Add_Vectors
// Description	    : w = u + v
// Return type		: void 
// Argument         : double w[]
// Argument         : double u[]
// Argument         : double v[]
// Argument         : int n
void CICP::Add_Vectors(double w[], double u[], double v[], int n) 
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
void CICP::Multiply_Matrix_by_Vector(double u[], double *A, int nrows, int ncols, double v[]) 
{
   int i,j;

   for (i = 0; i < nrows; A += ncols, i++) 
      for (u[i] = 0.0, j = 0; j < ncols; j++)
		  u[i] += A[j] * v[j];
}



// Function name	: Identity_Matrix_3x3
// Description	    : 
// Return type		: void 
// Argument         : double A[3][3]
void CICP::Identity_Matrix_3x3(double A[3][3])
{
	for(int i = 0; i < 3; i++)
		for(int j = 0; j < 3; j++)
			A[i][j] = 0.0;

	A[0][0] = 1.0;
	A[1][1] = 1.0;
	A[2][2] = 1.0;

}

// Function name	: Get_Column
// Description	    : 
// Return type		: void 
// Argument         : double v[]	Destination address of the column col of the matrix A.
// Argument         : double *A		Pointer to the first element of the matrix A.
// Argument         : int col		The column of matrix A to copy to the vector v
// Argument         : int nrows		The number of rows matrix A
// Argument         : int ncols		The number of columns of the matrix A
void CICP::Get_Column(double v[], double *A, int col, int nrows, int ncols)
{
   int i;

   for (A += col, i = 0; i < nrows; A += ncols, i++) 
	   v[i] = *A;
}

// Function name	: Vector_L2_Norm_Square
// Description	    : 
// Return type		: double 
// Argument         : double v[]
// Argument         : int n			The number of elements of the vector
double CICP::Vector_L2_Norm_Square(double v[], int n)
{
   double norm = 0.0;
   int i;

   for (i = 0; i < n; i++) 
	   norm +=  v[i] * v[i];

   return norm/*sqrt(norm)*/;
}

// Function name	: Subtract_Vectors
// Description	    : w = u - v
// Return type		: void 
// Argument         : double w[]
// Argument         : double u[]
// Argument         : double v[]
// Argument         : int n
void CICP::Subtract_Vectors(double w[], double u[], double v[], int n) 
{
   register int i;

   for (i = 0; i < n; i++) 
	   w[i] = u[i] - v[i];
}

// Function name	: Zero_Matrix
// Description	    : 
// Return type		: void 
// Argument         : double *A		 Pointer to the first element of the matrix A. 
// Argument         : int nrows	  	 The number of rows of the matrix A.  
// Argument         : int ncols      The number of columns of the matrix A.
void CICP::Zero_Matrix(double *A, int nrows, int ncols)
{
//   *A = 0.0;
//   memcpy( A+1, A, sizeof(double) * (nrows * ncols - 1) );

	int i, n = nrows * ncols;

	for(i = 0; i < n; i++)
		*A++ = 0.0;
}


// Function name	: Zero_Vector
// Description	    : 
// Return type		: void 
// Argument         : double *A		Pointer to the first element of the vector A.
// Argument         : int n			The number of components of the vector A.
void CICP::Zero_Vector(double *A, int n)
{
//   *A = 0.0;
//   memcpy( A+1, A, sizeof(double) * (n - 1) );

	for(int i = 0; i < n; i++)
		*A++ = 0.0;

}

// Function name	: Trace_of_Matrix
// Description	    : 
// Return type		: double 
// Argument         : double *A		Pointer to the first element of the matrix A.
// Argument         : int n			The number of rows and columns of the square matrix A.
double CICP::Trace_of_Matrix(double *A, int n) 
{
   double trace = 0.0;
   int i;

   for (i = 0; i < n; A += (n+1), i++)
	   trace += *A;

   return trace;
}

// Function name	: Jacobi_Cyclic_Method
// Description	    : Computing the eigenvalues and eigenvectors by Jacobi's mathod.
// Return type		: void 
// Argument         : double eigenvalues[]		Array of dimension n, which upon return contains 
//												the eigenvalues of the matrix A.                                                       
// Argument         : double *eigenvectors		Matrix of eigenvectors, the ith column of which contains 
//												an eigenvector corresponding to the ith eigenvalue in the array eigenvalues.                                                        
// Argument         : double *A					Pointer to the first element of the symmetric n x n matrix A. 
//												The input matrix A is modified during the process.                      
// Argument         : int n						The dimension of the array eigenvalues, number of columns and rows of the matrices 
//												eigenvectors and A.                   
void CICP::Jacobi_Cyclic_Method(double eigenvalues[], double *eigenvectors, double *A, int n)
{
   int i, j, k, m;
   double *pAk, *pAm, *p_r, *p_e;
   double threshold_norm;
   double threshold;
   double tan_phi, sin_phi, cos_phi, tan2_phi, sin2_phi, cos2_phi;
   double sin_2phi, cos_2phi, cot_2phi;
   double dum1;
   double dum2;
   double dum3;
   double max;

         
   // Take care of trivial cases
   if ( n < 1) return;
   if ( n == 1) {
      eigenvalues[0] = *A;
      *eigenvectors = 1.0;
      return;
   }

     
   // Initialize the eigenvalues to the identity matrix.
   for (p_e = eigenvectors, i = 0; i < n; i++)
      for (j = 0; j < n; p_e++, j++)
         if (i == j) *p_e = 1.0; else *p_e = 0.0;

   // Calculate the threshold and threshold_norm.
   for (threshold = 0.0, pAk = A, i = 0; i < ( n - 1 ); pAk += n, i++) 
      for (j = i + 1; j < n; j++) threshold += *(pAk + j) * *(pAk + j);
   threshold = sqrt(threshold + threshold);
   threshold_norm = threshold * DBL_EPSILON;
   max = threshold + 1.0;
   while (threshold > threshold_norm) {
      threshold /= 10.0;
      if (max < threshold) continue;
      max = 0.0;
      for (pAk = A, k = 0; k < (n-1); pAk += n, k++) {
         for (pAm = pAk + n, m = k + 1; m < n; pAm += n, m++) {
            if ( fabs(*(pAk + m)) < threshold ) continue;

                 // Calculate the sin and cos of the rotation angle which
                 // annihilates A[k][m].

            cot_2phi = 0.5 * ( *(pAk + k) - *(pAm + m) ) / *(pAk + m);
            dum1 = sqrt( cot_2phi * cot_2phi + 1.0);
            if (cot_2phi < 0.0) dum1 = -dum1;
            tan_phi = -cot_2phi + dum1;
            tan2_phi = tan_phi * tan_phi;
            sin2_phi = tan2_phi / (1.0 + tan2_phi);
            cos2_phi = 1.0 - sin2_phi;
            sin_phi = sqrt(sin2_phi);
            if (tan_phi < 0.0) sin_phi = - sin_phi;
            cos_phi = sqrt(cos2_phi); 
            sin_2phi = 2.0 * sin_phi * cos_phi;
            cos_2phi = cos2_phi - sin2_phi;

                     // Rotate columns k and m for both the matrix A 
                     // and the matrix of eigenvectors.

            p_r = A;
            dum1 = *(pAk + k);
            dum2 = *(pAm + m);
            dum3 = *(pAk + m);
            *(pAk + k) = dum1 * cos2_phi + dum2 * sin2_phi + dum3 * sin_2phi;
            *(pAm + m) = dum1 * sin2_phi + dum2 * cos2_phi - dum3 * sin_2phi;
            *(pAk + m) = 0.0;
            *(pAm + k) = 0.0;
            for (i = 0; i < n; p_r += n, i++) {
               if ( (i == k) || (i == m) ) continue;
               if ( i < k ) dum1 = *(p_r + k); else dum1 = *(pAk + i);
               if ( i < m ) dum2 = *(p_r + m); else dum2 = *(pAm + i);
               dum3 = dum1 * cos_phi + dum2 * sin_phi;
               if ( i < k ) *(p_r + k) = dum3; else *(pAk + i) = dum3;
               dum3 = - dum1 * sin_phi + dum2 * cos_phi;
               if ( i < m ) *(p_r + m) = dum3; else *(pAm + i) = dum3;
            }
            for (p_e = eigenvectors, i = 0; i < n; p_e += n, i++) {
               dum1 = *(p_e + k);
               dum2 = *(p_e + m);
               *(p_e + k) = dum1 * cos_phi + dum2 * sin_phi;
               *(p_e + m) = - dum1 * sin_phi + dum2 * cos_phi;
            }
         }
         for (i = 0; i < n; i++)
            if ( i == k ) continue;
            else if ( max < fabs(*(pAk + i))) max = fabs(*(pAk + i));
      }
   }

   for (pAk = A, k = 0; k < n; pAk += n, k++) eigenvalues[k] = *(pAk + k); 

}
