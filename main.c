#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <windows.h>

#define MAX2_30 1073741824 	// 2^30 
#define MAX2_29 536870912 	// 2^29
#define MAX2_28 268435456 	// 2^28
#define MAX2_24 16777216 	// 2^24
#define MAX2_20 1048576 	// 2^20

#define MAX_RUNS 30

// for the assmebly
extern void daxpy_asm(size_t n, double A, double* X, double* Y, double* Z);

// c func of daxpy
void daxpy_c(size_t n, double A, double* X, double* Y, double* Z) {
    for (size_t i = 0; i < n; i++) {
        Z[i] = A * X[i] + Y[i];
    }
}


// helper functions
// verifyResults() returns whether the calculation is accurate (do NOT use the output.txt file to verify; just use it as reference)
bool verifyResults()
{}

// singleASMRun() returns the time it took to calculate results
// uses the assembly implementation
float singleASMRun()
{}

// singleCRun() returns the time it took to calculate results
// uses the C implementation
float singleCRun()
{}

void printLine() {printf("====================");}

int main(int argc, char const *argv[])
{
	// initialize
	int n, numOfRuns;
	double A;
	float *CRunTimes, *ASMRunTimes; // stores each individual run for C and ASM
	double *X, *Y, *Z;

	// =================== Input ===================
	// get input of n
	printf("Input the vector length (n): ");
	scanf("%d", &n);
	// end program if invalid input
	if(n <= 0 || n>MAX2_20) {
		printf("Invalid input");
		return 0;
	// valid input; allocate memory for le vectors
	} else {
		X = (double*)malloc(n * sizeof(double));
		Y = (double*)malloc(n * sizeof(double));
		Z = (double*)malloc(n * sizeof(double));
	}

	// get how many runs should be ran
	printf("How many times should the tests be run?: ");
	scanf("%d", &numOfRuns);
	// end program if invalid input
	if(numOfRuns <= 0 || numOfRuns>MAX_RUNS) {
		printf("Invalid input");
		return 0;
	// valid input; allocate memory for le vectors
	} else {
		CRunTimes = (float*)malloc(numOfRuns*sizeof(float));
		ASMRunTimes = (float*)malloc(numOfRuns*sizeof(float));
	}

	// =================== Populate A and Vectors ===================
	// ------------------- Get A -------------------
	printf("Input A (double): ");
	scanf("%lf", &A);
	printf("\nThis is A: %lf\n", A);
	// ------------------- Populate X -------------------
	for(int i=0; i<n; i++){
		scanf("%lf", &X[i]);
	}
	// ------------------- Populate Y -------------------
	for(int i=0; i<n; i++){
		scanf("%lf", &Y[i]);
	}

	printLine();
	printf("\n");
	for(int i=0; i<n; i++) printf("%lf ", X[i]);
	printf("\n");
	for(int i=0; i<n; i++) printf("%lf ", Y[i]);


	// free memory, or else my CCPROG profs will crucify me :<
	free(X);
	free(Y);
	free(Z);
	return 0;
}
