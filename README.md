instructions on how it runs Single Investment TVM Calculator Documentation
This document explains the purpose, features, and execution instructions for the Single Investment TVM Calculator C++ console application.

Program Description
This C++ console application is designed to solve common Time Value of Money (TVM) problems for single, lump-sum investments (it does not calculate annuities).

Based on the formulas found in Study Unit 2, the program enables the user to quickly determine the missing variable in four core financial scenarios:

Future Value (FV): How much the initial investment (PV) will grow to after a specific term.

Present Value (PV): How much money must be invested today to reach a specific future goal (FV).

Required Nominal Rate (i^(p)): The annual interest rate needed to grow PV to FV over a certain period.

Required Time (t): The exact number of years needed for the investment to grow from PV to FV.

Creative Component: ASCII Line Graph
The program includes an integrated ASCII Line Graph Generator (Option 5). This feature visualizes the exponential growth of the investment over time, using text characters to plot the curve directly in the console window.

Instructions: How to Compile and Run
This program is a standard C++ application that requires a command-line compiler, such as g++.

Step 1: Save the Code
Save the entire source code block as a file named: single_investment_tvm_calculator.cpp

Step 2: Compile the Code
Open your terminal or command prompt (PowerShell, Windows Command Prompt, macOS Terminal, or Linux Bash).

Navigate to the directory where you saved the .cpp file.

Use the g++ compiler to create an executable file (we will call it tvm_calculator):

g++ single_investment_tvm_calculator.cpp -o tvm_calculator -lm

(The -lm flag ensures the math library, needed for pow() and log(), is linked correctly.)

Step 3: Run the Program
Execute the compiled program from the terminal:

./tvm_calculator

Step 4: Interact
The program will display a menu of options (1 through 5).

Follow the on-screen prompts to select a calculation and input the required values (e.g., PV, Nominal Rate as a decimal like 0.08, Periods per Year, and Years).
