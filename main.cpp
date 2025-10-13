/*
 * PROJECT TITLE: Single Investment Time Value of Money (TVM) Calculator
 *
 * PROJECT DESCRIPTION:
 * This C++ console application is designed to solve common time value of money
 * problems for a single, lump-sum investment (not annuities). It provides
 * four core financial functions based on the principles taught in Study Unit 2,
 * enabling the user to determine:
 *
 * 1. Future Value (FV): The accumulated amount after a specified period.
 * 2. Present Value (PV): The initial capital required to reach a future goal.
 * 3. Required Nominal Rate (i^(p)): The interest rate needed for growth.
 * 4. Required Time (t): The duration needed for the investment to grow.
 *
 * Additionally, the program features an integrated **ASCII Line Graph Generator**
 * (Option 5) to visualize the exponential growth of the investment over time
 * directly within the console, providing a clear visual component for the
 * creative project.
 *
 * ----------------------------------------------------------------------------
 * INSTRUCTIONS: How to Compile and Run
 * ----------------------------------------------------------------------------
 * This program requires the <cmath> library for functions like pow() and log().
 *
 * STEP 1: Save the code
 * Save this entire code block as a file named: single_investment_tvm_calculator.cpp
 *
 * STEP 2: Compile the code
 * Open your terminal or command prompt (cmd/PowerShell/Linux/Mac).
 * Navigate to the directory where you saved the file.
 * Use the g++ compiler with the '-o' flag to create an executable:
 *
 * g++ single_investment_tvm_calculator.cpp -o tvm_calculator -lm
 *
 * (Note: The '-lm' flag explicitly links the math library, which is
 * sometimes necessary on Linux/macOS systems.)
 *
 * STEP 3: Run the program
 * Execute the compiled program from the terminal:
 *
 * ./tvm_calculator
 *
 * STEP 4: Interact
 * Follow the on-screen menu instructions (1-5) to select a calculation
 * and input the required values (PV, Rate, Periods/Year, Years).
 *
 * ----------------------------------------------------------------------------
 */

#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
#include <limits>
#include <stdexcept>
#include <algorithm> // For std::max

using namespace std;

// ============================================================================
// I. FUNCTION PROTOTYPES
// ============================================================================

// Utility functions
double getValidDoubleInput(const string& prompt);
int getValidIntInput(const string& prompt);
void printCurrency(double amount);

// Core TVM Calculation functions
double calculateFV(double pv, double rate_per_period, int total_periods);
double calculatePV(double fv, double rate_per_period, int total_periods);
double calculateRequiredNominalRate(double pv, double fv, int total_periods, int p);
double calculateRequiredTimeInYears(double pv, double fv, double rate_per_period, int p);

// New Graphical Function
void generateGrowthGraph(double pv, double nominal_rate, int p, int t);

// ============================================================================
// II. MAIN APPLICATION ENTRY POINT
// ============================================================================
int main() {
    int choice;

    // Set global currency formatting once at the start
    cout << fixed << setprecision(2);

    cout << "\n--- Single Investment TVM Calculator ---\n";
    cout << "A C++ tool for determining Future Value, Present Value, Rate, or Time.\n";

    do {
        cout << "\n==============================================\n";
        cout << "1. Calculate Future Value (FV)\n";
        cout << "2. Calculate Present Value (PV)\n";
        cout << "3. Calculate Required Nominal Rate (i^(p))\n";
        cout << "4. Calculate Required Time (t)\n";
        cout << "5. View Growth Graph (FV over Time) [NEW]\n"; // Added new option
        cout << "0. Exit\n";
        cout << "----------------------------------------------\n";
        cout << "Enter choice: ";

        // Basic input check to prevent stream corruption
        if (!(cin >> choice)) {
            cout << "\n*** Invalid input. Please enter a number (0-5). ***\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
            continue;
        }

        try {
            double amount1, amount2, rate;
            int p, t;
            double rate_per_period;
            int total_periods;

            switch (choice) {
                case 1: { // Calculate Future Value (FV)
                    cout << "\n--- Future Value (FV) ---\n";
                    amount1 = getValidDoubleInput("Enter Present Value (PV) R: ");
                    rate = getValidDoubleInput("Enter Nominal Annual Rate (e.g., 0.08): ");
                    p = getValidIntInput("Enter Compounding Periods per Year (p): ");
                    t = getValidIntInput("Enter Number of Years (t): ");

                    if (p <= 0 || t < 0) throw runtime_error("Invalid period or time input.");

                    rate_per_period = rate / p;
                    total_periods = t * p;
                    double result = calculateFV(amount1, rate_per_period, total_periods);

                    cout << "\nResult: Future Value (FV) is ";
                    printCurrency(result);
                    cout << "\n";
                    break;
                }

                case 2: { // Calculate Present Value (PV)
                    cout << "\n--- Present Value (PV) ---\n";
                    amount2 = getValidDoubleInput("Enter Future Value (FV) R: ");
                    rate = getValidDoubleInput("Enter Nominal Annual Rate (e.g., 0.08): ");
                    p = getValidIntInput("Enter Compounding Periods per Year (p): ");
                    t = getValidIntInput("Enter Number of Years (t): ");

                    if (p <= 0 || t < 0) throw runtime_error("Invalid period or time input.");

                    rate_per_period = rate / p;
                    total_periods = t * p;
                    double result = calculatePV(amount2, rate_per_period, total_periods);

                    cout << "\nResult: Present Value (PV) is ";
                    printCurrency(result);
                    cout << "\n";
                    break;
                }

                case 3: { // Calculate Required Nominal Rate (i^(p))
                    cout << "\n--- Required Nominal Rate ---\n";
                    amount1 = getValidDoubleInput("Enter Present Value (PV) R: ");
                    amount2 = getValidDoubleInput("Enter Future Value (FV) R: ");
                    p = getValidIntInput("Enter Compounding Periods per Year (p): ");
                    t = getValidIntInput("Enter Number of Years (t): ");

                    if (p <= 0 || t <= 0) throw runtime_error("Periods and years must be positive.");
                    if (amount1 <= 0 || amount2 <= 0) throw runtime_error("PV and FV must be positive.");

                    total_periods = t * p;
                    double nominal_rate = calculateRequiredNominalRate(amount1, amount2, total_periods, p);

                    // Temporarily use higher precision for rate output
                    cout << "\nResult: Required Nominal Annual Rate (i^(" << p << ")) is "
                         << fixed << setprecision(4) << (nominal_rate * 100.0) << "%"
                         << setprecision(2) << "\n";
                    break;
                }

                case 4: { // Calculate Required Time (t)
                    cout << "\n--- Required Time (t) ---\n";
                    amount1 = getValidDoubleInput("Enter Present Value (PV) R: ");
                    amount2 = getValidDoubleInput("Enter Future Value (FV) R: ");
                    rate = getValidDoubleInput("Enter Nominal Annual Rate (e.g., 0.08): ");
                    p = getValidIntInput("Enter Compounding Periods per Year (p): ");

                    if (p <= 0) throw runtime_error("Periods per year must be positive.");
                    if (amount1 <= 0 || amount2 <= 0) throw runtime_error("PV and FV must be positive.");
                    if (rate <= 0) throw runtime_error("Rate must be positive for growth.");
                    if (amount1 >= amount2) throw runtime_error("FV must be greater than PV to calculate positive time.");

                    rate_per_period = rate / p;
                    double years = calculateRequiredTimeInYears(amount1, amount2, rate_per_period, p);

                    // Temporarily use higher precision for time output
                    cout << "\nResult: Required Time (t) is "
                         << fixed << setprecision(4) << years << " years"
                         << setprecision(2) << "\n";
                    break;
                }

                case 5: { // View Growth Graph
                    cout << "\n--- Investment Growth Graph (FV) ---\n";
                    double pv = getValidDoubleInput("Enter Initial Investment (PV) R: ");
                    double rate = getValidDoubleInput("Enter Nominal Annual Rate (e.g., 0.08): ");
                    int p = getValidIntInput("Enter Compounding Periods per Year (p): ");
                    int t = getValidIntInput("Enter Number of Years (t): ");

                    if (p <= 0 || t <= 0) throw runtime_error("Periods per year and years must be positive.");
                    if (pv <= 0 || rate <= 0) throw runtime_error("PV and Rate must be positive for meaningful growth.");

                    // Call the new graph generation function
                    generateGrowthGraph(pv, rate, p, t);
                    break;
                }

                case 0:
                    cout << "Exiting program. Goodbye!\n";
                    break;

                default:
                    cout << "Invalid option. Try again.\n";
            }
        } catch (const runtime_error& e) {
            cout << "\nError: " << e.what() << "\n";
            // Clear input buffer just in case
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

    } while (choice != 0);

    return 0;
}

// ============================================================================
// III. FUNCTION DEFINITIONS (TVM Logic)
// ============================================================================

/**
 * @brief Future Value (FV) Calculation for a single investment.
 * Formula: FV = PV * (1 + i/p)^(n*p)
 */
double calculateFV(double pv, double rate_per_period, int total_periods) {
    if (total_periods < 0) return 0.0;
    // FV = PV * (1 + i)^n
    return pv * pow((1.0 + rate_per_period), total_periods);
}

/**
 * @brief Present Value (PV) Calculation for a single investment.
 * Formula: PV = FV * (1 + i/p)^-(n*p)
 */
double calculatePV(double fv, double rate_per_period, int total_periods) {
    if (total_periods < 0) return 0.0;
    // PV = FV * (1 + i)^-n
    return fv * pow((1.0 + rate_per_period), -total_periods);
}

/**
 * @brief Calculates the Nominal Annual Rate i^(p) required for an investment.
 * Formula derivation: i = (FV/PV)^(1/n) - 1 => i^(p) = i * p
 */
double calculateRequiredNominalRate(double pv, double fv, int total_periods, int p) {
    if (total_periods <= 0 || p <= 0) return 0.0;

    // 1. Calculate rate per period (i)
    // i = (FV/PV)^(1/n) - 1
    double rate_per_period = pow((fv / pv), (1.0 / total_periods)) - 1.0;

    // 2. Convert to Nominal Annual Rate i^(p) = i * p
    return rate_per_period * p;
}

/**
 * @brief Calculates the time in years (t) required for an investment.
 * Formula derivation: n = ln(FV/PV) / ln(1 + i) => t = n / p
 */
double calculateRequiredTimeInYears(double pv, double fv, double rate_per_period, int p) {
    if (p <= 0 || rate_per_period <= 0) return 0.0;

    // 1. Calculate total periods (n)
    // n = log(FV/PV) / log(1 + i)
    double total_periods = log(fv / pv) / log(1.0 + rate_per_period);

    // 2. Convert to Time in Years (t)
    // t = n / p
    return total_periods / p;
}

/**
 * @brief Generates and prints an ASCII line graph showing investment growth.
 */
void generateGrowthGraph(double pv, double nominal_rate, int p, int t) {
    const int MAX_GRAPH_WIDTH = 60; // Max number of hash symbols for the bar

    // Calculate parameters
    double rate_per_period = nominal_rate / p;
    int total_periods = t * p;

    // Calculate the final FV, which will be the maximum value for scaling (Y-axis max)
    double final_fv = calculateFV(pv, rate_per_period, total_periods);

    cout << "\nInvestment Growth Graph\n";
    cout << "PV: R" << pv << " | Rate: " << (nominal_rate * 100) << "% compounded " << p << " times/yr\n";
    cout << "Term: " << t << " years | Final FV: R" << final_fv << "\n";
    cout << "--------------------------------------------------------------------------------\n";

    // Print header
    cout << left << setw(8) << "Year"
         << right << setw(15) << "Balance (R)"
         << " | " << left << "Growth Plot\n";
    cout << "--------------------------------------------------------------------------------\n";

    // Loop through years
    for (int current_year = 0; current_year <= t; ++current_year) {
        int periods_elapsed = current_year * p;
        double current_fv;

        if (current_year == 0) {
            current_fv = pv;
        } else {
            // Calculate FV after the current number of periods
            current_fv = calculateFV(pv, rate_per_period, periods_elapsed);
        }

        // Calculate the length of the bar (scale factor)
        // Ensure scale is not zero if initial PV is the only amount
        double scale_factor = final_fv > 0 ? current_fv / final_fv : 0;
        int bar_length = static_cast<int>(scale_factor * MAX_GRAPH_WIDTH);

        // Print Year and Balance
        cout << left << setw(8) << current_year;
        cout << right << setw(15);
        printCurrency(current_fv);

        // Print the graph bar
        cout << " | " << string(bar_length, '#') << "\n";
    }
    cout << "--------------------------------------------------------------------------------\n";
}

// ============================================================================
// IV. UTILITY FUNCTIONS
// ============================================================================

/**
 * @brief Safely gets a non-negative double input from the user.
 */
double getValidDoubleInput(const string& prompt) {
    double value;
    cout << prompt;
    // Loop until valid input is received
    while (!(cin >> value) || value < 0) {
        cout << "Invalid or negative input. Please enter a positive number: ";
        cin.clear(); // Clear error flags
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
    }
    return value;
}

/**
 * @brief Safely gets a non-negative integer input from the user.
 */
int getValidIntInput(const string& prompt) {
    int value;
    cout << prompt;
    // Loop until valid input is received
    while (!(cin >> value) || value < 0) {
        cout << "Invalid or negative input. Please enter a positive integer: ";
        cin.clear(); // Clear error flags
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
    }
    return value;
}

/**
 * @brief Prints a double value with the 'R' prefix and fixed currency precision.
 */
void printCurrency(double amount) {
    cout << "R" << amount;
}

