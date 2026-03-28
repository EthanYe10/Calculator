/**
 * @file Lexicography.cpp
 * @brief Implementation for Lexicography class
 * @author Ethan Ye
 * @date 2025-8-18
 *
 * This file implements the Lexicography class which provides the functions to
 * tokenize input into a vector of tokens. It recognizes all the tokens in the
 * TokenType enum, including numbers, variables, functions, operators,
 * parentheses, and special commands like preserve and remove.
 *
 */

#include "Lexicography.h"

#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

std::vector<Token> tokenize(const std::string& input) {
    std::vector<Token> tokens;
    for (size_t i = 0; i < input.size(); ++i) {
        char c = input[i];
        if (isspace(c)) { continue; }// skip whitespace
        if (isdigit(c) || c == '.'){ // parse number, including . 
            std::string num;
            while (isdigit(c) || c == '.') {
                num += c;
                c = input[++i];
            }
            i--;
            tokens.emplace_back(TokenType::NUMBER, num);
        }

        else if (isalpha(c)){ //parse variable or function
            std::string word; // we don't know yet if it's a variable or a function so just name it word
            while (isalpha(c) || isdigit(c) || c == '_') {
                word += c;
                c = input[++i];
            }
            i--;

            // if the word is a recognized function name then it's a function token
            if (word == "sin" ||
                word == "cos" ||
                word == "tan" ||
                word == "asin" ||
                word == "acos" ||
                word == "atan" ||
                word == "exp" ||
                word == "log" ||
                word == "sqrt" ||
                word == "log10" ||
                word == "ln" ||
                word == "abs" ||
                word == "pow" ||
                word == "fact"
            ){
                tokens.emplace_back(TokenType::FUNCTION, word);
            }

            // if the word is "preserve" or "remove" then it's a special command token
            else if (word == "preserve") { tokens.emplace_back(TokenType::PRESERVE, word); }
            else if (word == "remove") { tokens.emplace_back(TokenType::REMOVE, word); }

            // otherwise it's a variable token
            else { tokens.emplace_back(TokenType::VARIABLE, word); }
        }
        else { // parse operators and punctuation, and throw runtime error when not recognized, using switch case for easier editing, clarity, and adding new operators
            switch (c) {
                case '+': tokens.emplace_back(TokenType::PLUS, "+"); break;
                case '-': tokens.emplace_back(TokenType::MINUS, "-"); break;
                case '*': tokens.emplace_back(TokenType::MULTIPLY, "*"); break;
                case '/': tokens.emplace_back(TokenType::DIVIDE, "/"); break;
                case '^': tokens.emplace_back(TokenType::POWER, "^"); break;
                case '(': tokens.emplace_back(TokenType::LEFTPAREN, "("); break;
                case ')': tokens.emplace_back(TokenType::RIGHTPAREN, ")"); break;
                case '=': tokens.emplace_back(TokenType::ASSIGN, "="); break;
                case ',': tokens.emplace_back(TokenType::COMMA, ","); break;
                case '|': tokens.emplace_back(TokenType::ABS, "|"); break;
                case '!': tokens.emplace_back(TokenType::FACTORIAL, "!"); break;
                default: throw std::runtime_error(std::string(1, c) + " is not recognized as a variable, function, or operation");
            }
        }
    }
    tokens.emplace_back(TokenType::END, " "); // end token
    return tokens;
}

