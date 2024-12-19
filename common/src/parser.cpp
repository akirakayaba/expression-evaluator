/*!	\file	parser.cpp
	\brief	Parser class implementation.
	\author	Garth Santor
	\date	2021-10-29
	\copyright	Garth Santor, Trinh Han
=============================================================
Revision History
-------------------------------------------------------------

Version 2021.11.01
	C++ 20 validated
	Changed to GATS_TEST

Version 2014.10.31
	Visual C++ 2013

Version 2012.11.13
	C++ 11 cleanup

Version 2009.12.02
	Alpha release.


=============================================================

Copyright Garth Santor/Trinh Han

The copyright to the computer program(s) herein
is the property of Garth Santor/Trinh Han, Canada.
The program(s) may be used and/or copied only with
the written permission of Garth Santor/Trinh Han
or in accordance with the terms and conditions
stipulated in the agreement/contract under which
the program(s) have been supplied.
=============================================================*/

#include <ee/parser.hpp>
#include <ee/function.hpp>
#include <ee/operand.hpp>
#include <ee/operator.hpp>
#include <ee/pseudo_operation.hpp>
#include <stack>

/**
 * @brief Converts a list of tokens from infix notation to Reverse Polish Notation (RPN).
 * Implements the Shunting-Yard algorithm to handle operators, functions, and parentheses.
 *
 * @param infixTokens A list of tokens representing an expression in infix notation.
 * @return TokenList containing the expression in RPN.
 */
[[nodiscard]] TokenList Parser::parse(TokenList const& infixTokens) {
    TokenList result_list;// List to store the resulting RPN expression.
    TokenStack operator_stack;// Stack to manage operators and parentheses.
    // Iterate through each token in the input infix expression.
    for (auto const& token : infixTokens) {
        // Case 1: If the token is an operand (e.g., number, variable), add it directly to the result list.
        if (is<Operand>(token)) {
            result_list.push_back(token);
        }
        // Case 2: If the token is a function, push it onto the operator stack.
        else if (is<Function>(token)) {
            operator_stack.push(token);
        }
        // Case 3: If the token is an argument separator (e.g., ',' in function calls).
        else if (is<ArgumentSeparator>(token)) {
            // Pop operators from the stack until a left parenthesis is found.
            while (!operator_stack.empty() && !is<LeftParenthesis>(operator_stack.top())) {
                result_list.push_back(operator_stack.top());
                operator_stack.pop();
            }
            if (operator_stack.empty()) continue;  // If no left parenthesis is found, continue processing.
        }
        // Case 4: If the token is a left parenthesis, push it onto the operator stack.
        else if (is<LeftParenthesis>(token)) {
            operator_stack.push(token);
        }
        // Case 5: If the token is a right parenthesis.
        else if (is<RightParenthesis>(token)) {
            // If the stack is empty, skip processing this token.
            if (operator_stack.empty())continue;
            // Pop operators from the stack until a left parenthesis is found.
            while (!operator_stack.empty() && !is<LeftParenthesis>(operator_stack.top())) {
                result_list.push_back(operator_stack.top());
                operator_stack.pop();
            }
            // Remove the left parenthesis from the stack.
            if (!operator_stack.empty() && is<LeftParenthesis>(operator_stack.top())) {
                operator_stack.pop();
                // If a function is on top of the stack, add it to the result list.
                if (!operator_stack.empty() && is<Function>(operator_stack.top())) {
                    result_list.push_back(operator_stack.top());
                    operator_stack.pop();
                }
            }
        }
        // Case 6: If the token is a postfix operator, add it directly to the result list.
        else if (is<PostfixOperator>(token)) {
            result_list.push_back(token);
        }
        // Case 7: If the token is an operator (e.g., binary or unary operator).
        else if (is<Operator>(token)) {
            auto op1 = convert<Operator>(token);
            // If the operator is unary, push it onto the stack and continue.
            if (is<UnaryOperator>(token)) {
                operator_stack.push(token);
                continue;
            }
            // Handle binary operators based on precedence and associativity.
            while (!operator_stack.empty() && is<Operator>(operator_stack.top())) {
                auto op2 = convert<Operator>(operator_stack.top());
                // For right-associative operators.
                if (is<RAssocOperator>(token)) {
                    if (op2->precedence() > op1->precedence()) {
                        result_list.push_back(operator_stack.top());
                        operator_stack.pop();
                    }
                    else break;
                }
                // For left-associative operators.
                else {
                    if (op2->precedence() >= op1->precedence()) {
                        result_list.push_back(operator_stack.top());
                        operator_stack.pop();
                    }
                    else break;
                }
            }
            // Push the current operator onto the stack.
            operator_stack.push(token);
        }
    }
    /* 
     *After all tokens are processed, pop any remaining operators from the stack.
     *Ensure there are no unmatched left parentheses.
    */
    while (!operator_stack.empty()) {
        if (!is<LeftParenthesis>(operator_stack.top())) {
            result_list.push_back(operator_stack.top());
        }
        operator_stack.pop();
    }
    // Return the resulting RPN expression.
    return result_list;
}
