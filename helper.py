'''
This program is used to generate test cases for the MP, as well as checking output of the MP

This file creates 2 files upon being run
|__	input.txt
|__	answer.txt

input.txt:
	contains test input when running the C program based on the parameters inputted into helper.py

answer.txt:
	contains the answer based on the input from input.txt
'''

import random
import pandas as pd
from datetime import datetime

# set seed
print("Note: Seed will determine pseudo-random # algorithm, set as 67 for reproducibility")
print("otherwise, use time as seed for more varying input values")
print("-"*30)
choice = input("Set seed as 67? [Y]/n: ")
if choice.lower().strip() == 'n':
	random.seed(datetime.now().timestamp())
else:
	random.seed(67)

# get input
print()
print("=" * 30)
nRuns = int(input("Number of runs (numOfRuns): "))
# limit nRuns to be between 1-30 because I'm not Satan and don't want cook my laptop
nRuns = min(1, nRuns)
nRuns = max(30, nRuns)
n = int(input("Length of vector (n): "))
# kills program if vector length (n) > 2^30
if n > 1073741824:
	print("Please don't, Icarus fell for a reason; don't try to find out why again")
else:
	# Generating Input
	# note that values range theoretically from -100 to 100; rounded to 2 decimal places
	# this is because I am not a psychopath and would rather keep calculations simple
	A = round(float(random.random() * random.randint(-100,100)), 2)
	X = pd.DataFrame([round(float(random.random() * random.randint(-100,100)), 2) for x in range(n)])	
	Y = pd.DataFrame([round(float(random.random() * random.randint(-100,100)), 2) for x in range(n)])	

	# Calculating Results
	# Z[i] = A * X[i] + Y[i]
	Z = X.copy()
	Z = X*A
	Z = Z+Y

	# Outputting data for display
	print("="*30)
	print("A:")
	print(A)
	print("- "*20)
	print("X:")
	print(X.head())
	print("- "*20)
	print("Y:")
	print(Y.head())
	print("- "*20)
	print("Z:")
	print(Z.head())
	print("- "*20)

	# checks if files don't exist yet, if so; create
	# otherwise; continue 
	try:
		open("input.txt", "x")
	except:
		print("input.txt already exists, overwriting")

	try:
		open("output.txt", "x")
	except:
		print("output.txt already exists, overwriting")

	# input.txt
	with open("input.txt", "w") as file:
	    file.write(f"{n}\n")
	    file.write(f"{nRuns}\n")
	    file.write(f"{A}\n")

	    # Write X values
	    for x in X[0]:
	        file.write(f"{x}\n")

	    # Write Y values
	    for y in Y[0]:
	        file.write(f"{y}\n")


	# output.txt
	with open("output.txt", "w") as file:
	    # Write Z values
	    for z in Z[0]:
	        file.write(f"{z}\n")