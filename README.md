# LBYARCH Pair Project
## By: Kristina Neyra & Jan Tacubao

### How to use helper.py
'helper.py' is used to generate test cases and results easily to visually check the calculation as well as quickly copy paste input.

Usage is done through cmd with:
```
python helper.py
```

which will generate `input.txt` which cotains input to copy paste into the main program; and `output.txt` which contains the results of the calculation if the generated input was used

### How to use the main program
the main program consists of 'kernel.asm' and 'main.c'; 'main.c' contains the main TUI and logic for the C implementation; while 'kernel.asm' contains only the assembly implementation

Usage is done through cmd with:
```
run.bat
```

Internally there is a variable in line `143` called 'useUserInputForVectors' which toggles user input for the vectors X and Y


### Recorded Runtimse
Runtimes were recorded in seconds using the 'windows.h' library implementation to record the time; all the results were checked using the C implementation as the basis

Test 1: n=1000; A=6.7 (Both Successful)

| Run #  | ASM (seconds) | C (seconds)  |
| ------ | ------------- | ------------ |
| Run  1 | 0.000003100 s | 0.000001200 s|
| Run  2 | 0.000002500 s | 0.000001000 s|
| Run  3 | 0.000002600 s | 0.000001000 s|
| Run  4 | 0.000002500 s | 0.000001000 s|
| Run  5 | 0.000002700 s | 0.000001100 s|
| Run  6 | 0.000002600 s | 0.000001000 s|
| Run  7 | 0.000003100 s | 0.000001000 s|
| Run  8 | 0.000002600 s | 0.000001000 s|
| Run  9 | 0.000002500 s | 0.000001000 s|
| Run 10 | 0.000002500 s | 0.000001000 s|
| Run 11 | 0.000002600 s | 0.000001000 s|
| Run 12 | 0.000002500 s | 0.000001000 s|
| Run 13 | 0.000002600 s | 0.000001000 s|
| Run 14 | 0.000002500 s | 0.000001100 s|
| Run 15 | 0.000002500 s | 0.000001000 s|
| Run 16 | 0.000002500 s | 0.000001000 s|
| Run 17 | 0.000002500 s | 0.000001000 s|
| Run 18 | 0.000002900 s | 0.000001000 s|
| Run 19 | 0.000002500 s | 0.000001000 s|
| Run 20 | 0.000002700 s | 0.000001000 s|
| Run 21 | 0.000002600 s | 0.000001000 s|
| Run 22 | 0.000002700 s | 0.000001000 s|
| Run 23 | 0.000002600 s | 0.000001000 s|
| Run 24 | 0.000004200 s | 0.000001400 s|
| Run 25 | 0.000004100 s | 0.000001100 s|
| Run 26 | 0.000002500 s | 0.000001000 s|
| Run 27 | 0.000002700 s | 0.000001000 s|
| Run 28 | 0.000002700 s | 0.000001100 s|
| Run 29 | 0.000003300 s | 0.000001000 s|
| Run 30 | 0.000003100 s | 0.000001000 s|
| ------ | ------------- | ------------ |
| Avg    | 0.000001033 s | 0.000002767 s|

Test 2: n=268435456 (2^28); A=2.0 (Both Successful)

| Run #  | ASM (seconds) | C (seconds)  |
| ------ | ------------- | ------------ |
| Run  1 | 0.854454200 s | 0.711626300 s|
| Run  2 | 0.866173100 s | 0.436348500 s|
| Run  3 | 0.619775400 s | 0.438959100 s|
| Run  4 | 0.615573400 s | 0.441103300 s|
| Run  5 | 0.629895300 s | 0.438732300 s|
| Run  6 | 0.631454600 s | 0.436288300 s|
| Run  7 | 0.630095800 s | 0.439245600 s|
| Run  8 | 0.609827299 s | 0.419120400 s|
| Run  9 | 0.717721200 s | 0.522362000 s|
| Run 10 | 0.620813100 s | 0.425685200 s|
| Run 11 | 0.756512000 s | 0.554033000 s|
| Run 12 | 0.665666800 s | 0.456954600 s|
| Run 13 | 0.633714600 s | 0.472311100 s|
| Run 14 | 0.631057500 s | 0.479978800 s|
| Run 15 | 0.634957500 s | 0.505717600 s|
| Run 16 | 0.654575900 s | 0.451846900 s|
| Run 17 | 0.636131400 s | 0.455974800 s|
| Run 18 | 0.765807700 s | 0.601607900 s|
| Run 19 | 0.616224900 s | 0.455130700 s|
| Run 20 | 0.668795700 s | 0.433880400 s|
| Run 21 | 0.608230500 s | 0.425055800 s|
| Run 22 | 0.717536600 s | 0.432012100 s|
| Run 23 | 0.643562800 s | 0.438133700 s|
| Run 24 | 0.625881700 s | 0.472698100 s|
| Run 25 | 0.612148200 s | 0.421339900 s|
| Run 26 | 0.601739200 s | 0.426126100 s|
| Run 27 | 0.601155600 s | 0.429561300 s|
| Run 28 | 0.606925100 s | 0.415622900 s|
| Run 29 | 0.730284000 s | 0.421680200 s|
| Run 30 | 0.601594100 s | 0.415934600 s|
| ------ | ------------- | ------------ |
| Avg    | 0.462502383 s | 0.656942837 s|

### Analysis
Our group used 2^28 rather than the original 2^30 due to our hardware being unable to handle the larger size; both tests (n=1000) and (n=2^28) were handled by the computer as is and the output was verified both programatically as well as a small portion of the results being outputted to check visually

The C imlpementation was used as the sanity check for both kernels; and the Assembly version was faster in both cases even at the higher numbers likely due to overhead that C has internally

The tests only used randomized values using C's `srand()` implementation; for more consistent tests, using helper.py's input.txt would guarantee more consistency in each run which can be set by toggling `useUserInputForVectors` in `main.c` to 'true' so as to enable input for the vectors X and Y