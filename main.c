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

// Kernel Calls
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
double singleASMRun(size_t n, double A, double* X, double* Y, double* Z)
{
	printf("\nStarting ASM run\n");
	// reset Z so running the calculation after another run won't lead to the correct results being present in advanced
	for(size_t i=0; i<n; i++) Z[i]=0;

	// used for getting the run time
	LARGE_INTEGER frequency;
	LARGE_INTEGER start;
	LARGE_INTEGER end;
	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&start);

	// ASM call
	daxpy_asm(n, A, X, Y, Z);

	// calculate run time
	QueryPerformanceCounter(&end);
	double runTime = (double) (end.QuadPart - start.QuadPart) / frequency.QuadPart;
	printf("\nFinishing ASM run\n");
	return runTime;
}

// singleCRun() returns the time it took to calculate results
// uses the C implementation
double singleCRun(size_t n, double A, double* X, double* Y, double* Z)
{
	// reset Z so running the calculation after another run won't lead to the correct results being present in advanced
	for(size_t i=0; i<n; i++) Z[i]=0;

	// used for getting the run time
	LARGE_INTEGER frequency;
	LARGE_INTEGER start;
	LARGE_INTEGER end;
	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&start);

	// run the algo here

	// calculate run time
	QueryPerformanceCounter(&end);
	double runTime = (double) (end.QuadPart - start.QuadPart) / frequency.QuadPart;
	return runTime;
}


void printLine() {printf("====================");}

int main(int argc, char const *argv[])
{
	// initialize
	int numOfRuns;
	size_t n;
	double A;
	float *CRunTimes, *ASMRunTimes; // stores each individual run for C and ASM
	double *X, *Y, *Z;

	// =================== Input ===================
	// get input of n
	printf("Input the vector length (n): ");
	scanf("%zu", &n);
	// end program if invalid input
	if(n == 0 || n>MAX2_20) {
		printf("Invalid input");
		return 0;
	// valid input; allocate memory for le vectors
	} else {
		X = (double*)malloc(n * sizeof(double));
		Y = (double*)malloc(n * sizeof(double));
		Z = (double*)malloc(n * sizeof(double));

		if (X==NULL || Y==NULL || Z==NULL){
			printf("Memory allocation failed!\n");

			free(X);
			free(Y);
			free(Z);

			return 1;
		}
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
	// ------------------- Populate X -------------------
	for(size_t i=0; i<n; i++){
		scanf("%lf", &X[i]);
	}
	// ------------------- Populate Y -------------------
	for(size_t i=0; i<n; i++){
		scanf("%lf", &Y[i]);
	}

	// output X, Y, Z for DEBUG
	printLine();
	printf("\nThis is A: %lf\n", A);
	printf("\n");
	for(size_t i=0; i<n; i++) printf("%l\n", X[i]);
	printf("\n");
	for(size_t i=0; i<n; i++) printf("%lf\n", Y[i]);

	double runTime = singleASMRun(n, A, X, Y, Z);

	printf("Runtime is: %lf\n", runTime);
	printf("RESULTS (Z):\n");
	printLine();
	for(size_t i=0; i<n; i++) printf("%lf\n", Z[i]);
	printLine();

	// =================== Run tests ===================


	// =================== End Program ===================
	// free memory, or else my CCPROG profs will crucify me :<
	free(X);
	free(Y);
	free(Z);
	free(CRunTimes);
	free(ASMRunTimes);
	return 0;
}
