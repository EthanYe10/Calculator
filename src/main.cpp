/**
 * @file main.cpp
 * @brief Main loop for calculator application
 * @author Ethan Ye
 * @date 2025-8-18
 *
 * This file contains the main loop for the calculator application.
 * It handles user input, and calls on the lexer, parser, and evaluator to process expressions.
 * It also provides a help message and handles special commands like "vars" and "clear".
 * Using a try-catch block, it handles errors and provides error info to the user.
 *
 */
#include "Calculator.h"
#include "Lexicography.h"
#include "Parser.h"

#include <iostream>
#include <vector>
#include <string>
#include <memory>

// Help message, courtesy of ChatGPT
const std::string HELP_MESSAGE =
    "=== Calculator Help ===\n"
    "\n"
    "BASIC OPERATIONS:\n"
    "  +, -, *, /          Basic arithmetic\n"
    "  ^                   Exponentiation (2^3 = 8)\n"
    "  ( )                 Parentheses for grouping\n"
    "  | |                 Absolute value\n"
    "\n"
    "VARIABLES:\n"
    "  x = 5               Assign value to variable\n"
    "  y = x * 2 + 3       Use variables in expressions\n"
    "  vars                Show all variables\n"
    "\n"
    "FUNCTIONS:\n"
    "  sin(x), cos(x), tan(x)     Trigonometric functions\n"
    "  asin(x), acos(x), atan(x)  Inverse trig functions\n"
    "  exp(x)              e^x\n"
    "  ln(x)               Natural logarithm\n"
    "  log10(x)            Base-10 logarithm\n"
    "  log(x,y)            Logarithm base y of x\n"
    "  sqrt(x)             Square root\n"
    "  abs(x)              Absolute value\n"
    "\n"
    "EXAMPLES:\n"
    "  > 2 + 3 * 4\n"
    "  2 + 3 * 4 = 14\n"
    "  > x = 5\n"
    "  x = 5\n"
    "  > sin(3.14159/2)\n"
    "  sin(3.14159/2) = 1\n"
    "  > area = 3.14159 * 5^2\n"
    "  area = 78.5398\n"
    "\n"
    "COMMANDS:\n"
    "  help                Show this help message\n"
    "  vars                Display all variables\n"
    "  clear               Clear all variables\n"
	"  preserve [var]     Preserve variable when clearing (e.g. preserve x)\n"
	"  remove [var]       Remove variable from preserved list (e.g. remove x)\n"
    "  exit                Quit calculator\n"
    "\n"
    "PREDEFINED VARIABLES: \n"
    "  pi                   The ratio of circumference to diameter\n"
    "  e                    The base of natural logarithms\n"
    "  deg2rad              Degrees to radians conversion factor\n"
    "  rad2deg              Radians to degrees conversion factor\n"
    "NOTE: Angles for trig functions are in radians.\n"
    "      Use deg2rad to convert degrees to radians.";

int main() {

    using std::cout;
    using std::cin;
    using std::endl;
    using std::string;
    using std::vector;

    // Initialize calculator and input string
    Calculator calc;
    string input;

    cout << "Calculator (in development)" << endl;
    cout << "Type 'help' for assistance." << endl;

    // Main loop
    while (true) {
        cout << "> ";
        getline(cin, input);
        if (input.empty()) continue; // Skip empty input

        // Handle special commands
        if (input == "exit" || input == "quit") break; // Exit loop
        if (input == "help") { cout << HELP_MESSAGE << endl; continue; } // Print help message
        if (input == "vars") { calc.printVars(); continue; } // Print variables
        if (input == "clear") { calc.clear(); cout << "Variables cleared." << endl; continue; } // Clear variables

        // Process input
        try {

            // Tokenize input
            const vector<Token> tokens = tokenize(input);

            // Initialize parser with the tokens
            Parser parser(tokens);

            // Handle preserve and remove commands
            if (parser.parsePreserve()) {
				calc.addPreservedValue(parser.getAssignVar());
				cout << "Variable " << parser.getAssignVar() << " has been preserved." << endl;
                continue;
            }

            if (parser.parseRemove()) {
				calc.removePreservedValue(parser.getAssignVar());
				cout << "Variable " << parser.getAssignVar() << " has been removed from preserved variables." << endl;
                continue;
            }

            // Parse the expression into the tree
            std::unique_ptr<Node> expression = parser.parse();

            // If the input was an assigment then assign the variable
            if (parser.isAssignment()) {
                string varName = parser.getAssignVar();
                const long double result = calc.evaluate(std::move(expression));
                calc.assign(varName, result);

                cout << varName << " = " << result << endl;
            }

            // Otherwise evaluate the expression and print the result
            else {
                const long double result = calc.evaluate(std::move(expression));
                cout << calc.printTokens(tokens) << "= " << result << endl;
            }
        // error handling
        } catch (const std::exception& e) {
            cout << "Error: " << e.what() << endl; // print error message
        }
    }

    return 0;
}
