#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>
#include <time.h>

#define MAX2_30 1073741824 	// 2^30 
#define MAX2_29 536870912 	// 2^29
#define MAX2_28 268435456 	// 2^28
#define MAX2_24 16777216 	// 2^24
#define MAX2_20 1048576 	// 2^20

#define MAX_RUNS 30

// Kernel Calls
// for the assembly
extern void daxpy_asm(size_t n, double A, double* X, double* Y, double* Z);

// c func of daxpy
void daxpy_c(size_t n, double A, double* X, double* Y, double* Z) {
    for (size_t i = 0; i < n; i++) {
        Z[i] = A * X[i] + Y[i];
    }
}

// helper functions
// verifyResults() returns whether the calculation is accurate (do NOT use the output.txt file to verify; just use it as reference)
bool verifyResults(size_t n, double* Z_c, double* Z_asm)
{
	for (size_t i = 0; i < n; i++) {
        if (Z_c[i] != Z_asm[i]) {
			printf("Error: Output not equal.");
			return false;
		}
		
    }

	return true;
}

// singleASMRun() returns the time it took to calculate results
// uses the assembly implementation
double singleASMRun(size_t n, double A, double* X, double* Y, double* Z)
{
	// reset Z so running the calculation after another run won't lead to the correct results being present in advanced
	for(size_t i=0; i<n; i++) Z[i]=0;

	// used for getting the run time
	LARGE_INTEGER freq, start, end;
	QueryPerformanceFrequency(&freq);
	QueryPerformanceCounter(&start);

	// ASM call
	daxpy_asm(n, A, X, Y, Z);

	// calculate run time
	QueryPerformanceCounter(&end);
	double runTime = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
	return runTime;
}

// singleCRun() returns the time it took to calculate results
// uses the C implementation
double singleCRun(size_t n, double A, double* X, double* Y, double* Z)
{
	// reset Z so running the calculation after another run won't lead to the correct results being present in advanced
	for(size_t i=0; i<n; i++) Z[i]=0;

	// used for getting the run time
	LARGE_INTEGER freq, start, end;
	QueryPerformanceFrequency(&freq);
	QueryPerformanceCounter(&start);

	daxpy_c(n, A, X, Y, Z);

	QueryPerformanceCounter(&end);
	double runTime = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
	return runTime;

}

void printLine() {printf("====================\n");}

int main(int argc, char const *argv[])
{
	// initialize
	int numOfRuns;
	size_t n;
	double A;
	double *CRunTimes, *ASMRunTimes; // stores each individual run for C and ASM
	double *X, *Y, *Z_c, *Z_asm;

	// =================== Input ===================
	// get input of n
	printf("Input the vector length (n): ");
	scanf("%zu", &n);
	// end program if invalid input
	if(n == 0 || n>MAX2_29) {
		printf("Invalid input");
		return 0;
	// valid input; allocate memory for le vectors
	} else {
		X = (double*)malloc(n * sizeof(double));
		Y = (double*)malloc(n * sizeof(double));
		Z_c = (double*)malloc(n * sizeof(double));
		Z_asm = (double*)malloc(n * sizeof(double));

		if (X==NULL || Y==NULL || 
			Z_c==NULL || Z_asm==NULL){
			printf("Memory allocation failed!\n");

			free(X);
			free(Y);
			free(Z_c);
			free(Z_asm);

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
	// valid input; allocate memory for the  vectors
	} else {
		CRunTimes = (double*)malloc(numOfRuns*sizeof(double));
		ASMRunTimes = (double*)malloc(numOfRuns*sizeof(double));
	}

	// =================== Populate A and Vectors ===================

	srand((double)time(NULL));
	// ------------------- Get A -------------------
	printf("Input A (double): ");
	scanf("%lf", &A);

	// switch this to use user input for X and Y
	bool useUserInputForVectors = false;
	// ------------------- Populate X -------------------
	for(size_t i=0; i<n; i++){
		if(useUserInputForVectors)
			scanf("%lf", &X[i]);
		else
			X[i] = (rand() % 50) + 1;
	}
	
	// ------------------- Populate Y -------------------

	for(size_t i=0; i<n; i++){
		if(useUserInputForVectors)
			scanf("%lf", &Y[i]);
		else
			Y[i] = (rand() % 50) + 1;
	}

	// =================== Run tests ===================

	bool verified = true;
	double totalCRunTimes = 0.0, totalASMRunTimes = 0.0;

	printLine();
	printf("C                          ASM\n");
	for (int i = 0; i < numOfRuns; i++) {
		CRunTimes[i] = singleCRun(n, A, X, Y, Z_c);
		ASMRunTimes[i] = singleASMRun(n, A, X, Y, Z_asm);

		totalCRunTimes += CRunTimes[i];
		totalASMRunTimes += ASMRunTimes[i];

		if (!verifyResults(n, Z_c, Z_asm)) {
			verified = false;
		}
		printf("Run %2d: %.9f s ----- ", i+1, CRunTimes[i]);
		printf("Run %2d: %.9f s\n", i+1, ASMRunTimes[i]);
	}
	printLine();
	printf("Average C Time:   %.9f s\n", totalCRunTimes / numOfRuns);
	printf("Average ASM Time: %.9f s\n", totalASMRunTimes / numOfRuns);
	printLine();
	printf("\n\n");

	printf("First 10 values of Z\n");
	printLine();
	printf("\tC                       ASM\n");
	for(int x=0; x<10; x++)
		printf("Z[%0.2d]: %8.2f ----- %8.2f\n", x+1, Z_c[x], Z_asm[x]);
	printLine();
	
	// outputs if results are correct (uses C implementation as the basis)
	if(verified)
		printf("Results are verified, no mistakes detected!\n");
	else
		printf("Mismatch detected\n!");

	printLine();
	// =================== End Program ===================
	// free memory, or else my CCPROG profs will crucify me :<
	free(X);
	free(Y);
	free(Z_c);
	free(Z_asm);
	free(CRunTimes);
	free(ASMRunTimes);

	return 0;
}
