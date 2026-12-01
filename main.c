#include <stdio.h>
#include <limits.h>
#include <stdlib.h>

#define MAX2_30 1073741824 	// 2^30 
#define MAX2_29 536870912 	// 2^29
#define MAX2_28 268435456 	// 2^28
#define MAX2_24 16777216 	// 2^24
#define MAX2_20 1048576 	// 2^20

#define MAX_RUNS 30


// helper functions
void singleRun()
{

}

bool checkResults()
{

}

void printLine()
{
	printf("====================");
}

int main(int argc, char const *argv[])
{
	// initialize
	int n, numOfRuns;
	double A;
	double *X, *Y, *Z;

	// =================== Input ===================
	// get input of n
	printf("Input the vector length (n): ");
	scanf("%d", &n);
	// end program if invalid input
	if(n <= 0 || n>MAX2_20) {
		printf("Invalid input");
		return 0;
	// valid input; allocat memory for X, Y
	} else {
		X = (double*)malloc(n * sizeof(double));
		Y = (double*)malloc(n * sizeof(double));
	}

	// get how many runs should be ran
	printf("How many times should the tests be run?: ");
	scanf("%d", &numOfRuns);
	// end program if invalid input
	if(numOfRuns <= 0 || numOfRuns>MAX_RUNS) {
		printf("Invalid input");
		return 0;
	}

	// =================== Populate Input ===================
	// ------------------- Get A -------------------
	printf("Input A (double): ");
	scanf("%lf", &A);
	printf("\nThis is A: %lf\n", A);
	// ------------------- Populate X -------------------
	for(int i=0; i<n; i++){
		X[i] = (double)i;
	}
	// ------------------- Populate Y -------------------
	for(int i=0; i<n; i++){
		Y[i] = (double)i;
	}

	printLine();
	printf("\n");
	for(int i=0; i<n; i++) printf("%lf ", X[i]);


	// free memory, or else my CCPROG profs will crucify me :<
	free(X);
	free(Y);
	free(Z);
	return 0;
}
