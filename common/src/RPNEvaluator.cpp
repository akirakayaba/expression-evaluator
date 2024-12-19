/*!	\file	RPNEvaluator.cpp
	\brief	RPN Evaluator class implementation.
	\author	Garth Santor
	\date	2021-10-29
	\copyright	Garth Santor, Trinh Han

=============================================================
Revision History
-------------------------------------------------------------

Version 2021.11.01
	C++ 20 validated
	Changed to GATS_TEST

Version 2012.11.13
	C++ 11 cleanup

Version 2009.12.10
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

#include <ee/RPNEvaluator.hpp>
#include <ee/integer.hpp>
#include <ee/operation.hpp>
#include <ee/variable.hpp>
#include <ee/operator.hpp>
#include <ee/function.hpp>
#include <typeindex>
#include <cassert>
#include <stack>

/**
 * @brief Evaluates a Reverse Polish Notation (RPN) expression and returns the resulting operand.
 * @param rpnExpression A list of tokens representing the RPN expression.
 * @return Operand::pointer_type containing the result of the evaluation.
 * @throws std::exception if the RPN expression is invalid (e.g., insufficient operands, too many operands).
 */
[[nodiscard]] Operand::pointer_type RPNEvaluator::evaluate( TokenList const& rpnExpression ) {
	initialize();// Reset or initialize state before starting evaluation.
	TokenStack _operandStack;// Stack used to manage operands during evaluation.
	// Check if the RPN expression is empty. Throw an exception if no tokens are present.
	if (rpnExpression.empty()) throw std::exception("Error: insufficient operands");
	// Iterate through each token in the RPN expression.
	for (auto const& token : rpnExpression) {
		// Case 1: If the token is an operand (e.g., variable, constant).
		if (is<Operand>(token)) {
			if (auto var = convert<Variable>(token)) {
				// Check if the operand is a variable.
				if (var->value() == nullptr) {  
					// If the variable is uninitialized (value is nullptr).
					if (rpnExpression.size() == 1) { _operandStack.push(token); continue; }
					// If the expression consists of only this variable, push it onto the stack and continue.
					auto it = std::find(rpnExpression.begin(), rpnExpression.end(), token);
					bool hasAssignment = false;
					for (auto checkIt = it; checkIt != rpnExpression.end(); ++checkIt) {
						if (is<Assignment>(*checkIt)) {
							hasAssignment = true;
							break;
						}
					}
					// If no assignment is found, throw an exception for uninitialized variable.
					if (!hasAssignment) { throw std::exception("Error: variable not initialized"); }
					_operandStack.push(token);
				}
				// Variable is initialized; push its value onto the stack.
				else { _operandStack.push(var->value());  }
			}
			// Variable is initialized; push its value onto the stack.
			else {_operandStack.push(token);}
		}
		// Case 2: If the token is a function (unary or binary).
		else if (is<Function>(token)) {
			auto it = lookupTable.find(std::type_index(typeid(*token)));
			if (it == lookupTable.end()) continue;
			// If the function takes two arguments (binary function).
			if (is<TwoArgFunction>(token)) {
				auto op_ = convert<Operand>(_operandStack.top()); _operandStack.pop();/*a*/
				auto op_a_ = convert<Operand>(_operandStack.top()); _operandStack.pop();/*b*/
				_operandStack.push(it->second(op_, op_a_));
			}
			// If the function takes one argument (unary function).
			else if (is<OneArgFunction>(token)) {
				auto op_ = convert<Operand>(_operandStack.top());
				_operandStack.pop();
				_operandStack.push(it->second(op_, nullptr));
			}
		}
		// Case 3: If the token is an operator (unary or binary).
		else if (is<Operator>(token)) {
			auto it = lookupTable.find(std::type_index(typeid(*token)));
			if (it == lookupTable.end()) continue;/*this is for identity operator*/
			// If the operator is unary.
			else if (is<UnaryOperator>(token)) {
				auto op_ = convert<Operand>(_operandStack.top()); _operandStack.pop();
				_operandStack.push(it->second(op_, nullptr));
			}
			// If the operator is binary.
			else if (is<BinaryOperator>(token)) {
				auto op_ = convert<Operand>(_operandStack.top()); _operandStack.pop();/*a*/
				auto op_a_ = convert<Operand>(_operandStack.top()); _operandStack.pop();/*b*/
				_operandStack.push(it->second(op_, op_a_));
			}
		}
			
	}
	/** 
	 *After processing all tokens, there should be exactly one operand left in the stack.
	 *Throw an exception if there are too many operands remaining.
	 *Return the final result of the evaluation.
	*/
	if (_operandStack.size() > 1)throw std::exception("Error: too many operands");
	return convert<Operand>(_operandStack.top());
}


