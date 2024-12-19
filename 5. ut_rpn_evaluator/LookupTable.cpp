#include <ee/RPNEvaluator.hpp>
#include <ee/operator.hpp>
#include <ee/integer.hpp>
#include <ee/boolean.hpp>
#include <ee/variable.hpp>
#include <ee/function.hpp>
#include <ee/operand.hpp>
#include <cmath>
#include <cstdlib>
#include <algorithm>


void RPNEvaluator::initialize() {
	/*Unary Operator*/
	/*Negation*/
	lookupTable.emplace(std::type_index(typeid(Negation)), 
		[](Operand::pointer_type a, Operand::pointer_type)->Operand::pointer_type {
			if (is<Integer>(a)) return make_operand<Integer>(-value_of<Integer>(a));
			else return make_operand<Real>(-value_of<Real>(a));
		}
	);
	/*Factorial*/
	lookupTable.emplace(std::type_index(typeid(Factorial)),
		[](Operand::pointer_type a, Operand::pointer_type)->Operand::pointer_type {
				boost::multiprecision::cpp_int val = value_of<Integer>(a);
				boost::multiprecision::cpp_int factorial{1};
				for (;val > 0; val--) { factorial *= val; }
				return make_operand<Integer>(factorial);	
		}
	);
	/*Boolean*/
	lookupTable.emplace(std::type_index(typeid(Not)),
		[](Operand::pointer_type a, Operand::pointer_type)->Operand::pointer_type {
			if (value_of<Boolean>(a) == true) { return make_operand<Boolean>(false); }
			else if (value_of<Boolean>(a) == false) { return make_operand<Boolean>(true); }
		}
	);

	/*Binary Operator - funcs*/
	/*Multiplication*/
	lookupTable.emplace(std::type_index(typeid(Multiplication)),
		[](Operand::pointer_type a, Operand::pointer_type b){
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Real>(val_b * val_a);
				}
				return make_operand<Integer>(value_of<Integer>(b) * value_of<Integer>(a));
		}
	);
	/*Division*/
	lookupTable.emplace(std::type_index(typeid(Division)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Real>(val_b / val_a);
			}
			return make_operand<Integer>(value_of<Integer>(b) / value_of<Integer>(a));
		}
	);
	/*Addition*/
	lookupTable.emplace(std::type_index(typeid(Addition)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Real>(val_b + val_a);
			}
			return make_operand<Integer>(value_of<Integer>(b) + value_of<Integer>(a));
		}
	);
	/*Subtraction*/
	lookupTable.emplace(std::type_index(typeid(Subtraction)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Real>(val_b - val_a);
			}
			return make_operand<Integer>(value_of<Integer>(b) - value_of<Integer>(a));
		}
	);
	/*Modules*/
	lookupTable.emplace(std::type_index(typeid(Modulus)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			return make_operand<Integer>(value_of<Integer>(b) % value_of<Integer>(a));
		}
	);
	/*power*/
	lookupTable.emplace(std::type_index(typeid(Power)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			// If either operand is Real or we have a negative exponent, perform Real calculation
			if (is<Real>(a) || is<Real>(b) ||
				(is<Integer>(a) && value_of<Integer>(a) < 0)) {
				auto base = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				auto exp = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				return make_operand<Real>(boost::multiprecision::pow(base, exp));
			}
			// Both are Integer and exponent is non-negative
			auto val = std::pow(static_cast<int>(value_of<Integer>(b)), static_cast<int>(value_of<Integer>(a)));
			return make_operand<Integer>(static_cast<int>(val));
		}
	);

	/*Assingment* to do assingment*/
	lookupTable.emplace(std::type_index(typeid(Assignment)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (!is<Variable>(b)) 
				throw std::exception("Error: assignment to a non-variable.");
			
			auto var = convert<Variable>(b);
			var->set(a);
			return var;  // Return the variable after assignment
		}
	);
	
	/*And*/
	lookupTable.emplace(std::type_index(typeid(And)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			return make_operand<Boolean>(value_of<Boolean>(b) && value_of<Boolean>(a));
		}
	);
	/*Nand*/
	lookupTable.emplace(std::type_index(typeid(Nand)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			return make_operand<Boolean>(!(value_of<Boolean>(b) && value_of<Boolean>(a)));
		}
	);
	/*Nor*/
	lookupTable.emplace(std::type_index(typeid(Nor)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			return make_operand<Boolean>(!(value_of<Boolean>(b) || value_of<Boolean>(a)));
		}
	);
	/*Or*/
	lookupTable.emplace(std::type_index(typeid(Or)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			return make_operand<Boolean>(value_of<Boolean>(b) || value_of<Boolean>(a));
		}
	);
	/*Xor*/
	lookupTable.emplace(std::type_index(typeid(Xor)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			return make_operand<Boolean>(value_of<Boolean>(b) ^ value_of<Boolean>(a));
		}
	);
	/*Equality*/
	lookupTable.emplace(std::type_index(typeid(Equality)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Boolean>(val_b == val_a);
			}
			if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) == value_of<Boolean>(a)); }
			else if(is<Integer>(a) && is<Integer>(b)) { return make_operand<Boolean>(value_of<Integer>(b) == value_of<Integer>(a)); }
		}
	);
	/*Inequality*/
	lookupTable.emplace(std::type_index(typeid(Inequality)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Boolean>(val_b != val_a);
			}
			if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) != value_of<Boolean>(a)); }
			else if (is<Integer>(a) && is<Integer>(b)) { return make_operand<Boolean>(value_of<Integer>(b) != value_of<Integer>(a)); }
		}
	);
	/*Greator*/
	lookupTable.emplace(std::type_index(typeid(Greater)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Boolean>(val_b > val_a);
			}
			if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) > value_of<Boolean>(a)); }
			else if (is<Integer>(a) && is<Integer>(b)) { return make_operand<Boolean>(value_of<Integer>(b) > value_of<Integer>(a)); }
		}
	);
	/*GreatorEqual*/
	lookupTable.emplace(std::type_index(typeid(GreaterEqual)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Boolean>(val_b >= val_a);
			}
			if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) >= value_of<Boolean>(a)); }
			else if (is<Integer>(a) && is<Integer>(b)) { return make_operand<Boolean>(value_of<Integer>(b) >= value_of<Integer>(a)); }
		}
	);
	/*Less*/
	lookupTable.emplace(std::type_index(typeid(Less)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Boolean>(val_b < val_a);
			}
			if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) < value_of<Boolean>(a)); }
			else if (is<Integer>(a) && is<Integer>(b)) { return make_operand<Boolean>(value_of<Integer>(b) < value_of<Integer>(a)); }
		}
	);
	/*LessEqual*/
	lookupTable.emplace(std::type_index(typeid(LessEqual)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Boolean>(val_b <= val_a);
			}
			if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) <= value_of<Boolean>(a)); }
			else if (is<Integer>(a) && is<Integer>(b)) { return make_operand<Boolean>(value_of<Integer>(b) <= value_of<Integer>(a)); }
		}
	);
	/************************************************************************************/
	/*Abs*/
	lookupTable.emplace(std::type_index(typeid(Abs)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			if(is<Real>(a)){ return make_operand<Real>(abs(value_of<Real>(a))); }
			return make_operand<Integer>(abs(value_of<Integer>(a)));
		}
	);
	/*Arccos*/
	lookupTable.emplace(std::type_index(typeid(Arccos)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			 return make_operand<Real>(acos(value_of<Real>(a))); 
		}
	);
	/*Arcsin*/
	lookupTable.emplace(std::type_index(typeid(Arcsin)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(asin(value_of<Real>(a)));
		}
	);
	/*Arctan*/
	lookupTable.emplace(std::type_index(typeid(Arctan)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(atan(value_of<Real>(a)));
		}
	);
	/*Ciel*/
	lookupTable.emplace(std::type_index(typeid(Ceil)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(ceil(value_of<Real>(a)));
		}
	);
	/*Cos*/
	lookupTable.emplace(std::type_index(typeid(Cos)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(cos(value_of<Real>(a)));
		}
	);
	/*Exponent*/
	lookupTable.emplace(std::type_index(typeid(Exp)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(exp(value_of<Real>(a)));
		}
	);
	/*Floor*/
	lookupTable.emplace(std::type_index(typeid(Floor)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(floor(value_of<Real>(a)));
		}
	);
	/*LB*/
	lookupTable.emplace(std::type_index(typeid(Lb)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(log(value_of<Real>(a)) / log(Real::value_type(2.0)));
		}
	);
	/*LN*/
	lookupTable.emplace(std::type_index(typeid(Ln)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(log(value_of<Real>(a)));
		}
	);
	/*Sin*/
	lookupTable.emplace(std::type_index(typeid(Sin)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(sin(value_of<Real>(a)));
		}
	);
	/*Sqrt*/
	lookupTable.emplace(std::type_index(typeid(Sqrt)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(sqrt(value_of<Real>(a)));
		}
	);
	/*Tan*/
	lookupTable.emplace(std::type_index(typeid(Tan)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			return make_operand<Real>(tan(value_of<Real>(a)));
		}
	);

	/*2-ARG*/
	/*Max*/
	lookupTable.emplace(std::type_index(typeid(Max)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				Real::value_type val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				Real::value_type val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				return make_operand<Real>(std::max(val_a, val_b));
			}
			return make_operand<Integer>(std::max(value_of<Integer>(a), value_of<Integer>(b)));
		}
	);
	/*Min*/
	lookupTable.emplace(std::type_index(typeid(Min)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				Real::value_type val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				Real::value_type val_b = is<Real>(b) ? value_of<Real>(b): Real::value_type(value_of<Integer>(b));
				return make_operand<Real>(std::min(val_a, val_b));
			}
			return make_operand<Integer>(std::min(value_of<Integer>(a), value_of<Integer>(b)));
		}
	);

	// Pow implementation for Real and Integer combinations
	lookupTable.emplace(std::type_index(typeid(Pow)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			if (is<Real>(a) || is<Real>(b)) {
				Real::value_type base = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
				Real::value_type exponent = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
				return make_operand<Real>(boost::multiprecision::pow(base, exponent));
			}

			auto base = value_of<Integer>(b);
			auto exponent = value_of<Integer>(a);
			Integer::value_type result = 1;
			for (Integer::value_type i = 0; i < exponent; i++) { result *= base; }
			return make_operand<Integer>(result);
		}
	);
	/*Arctan2*/
	lookupTable.emplace(std::type_index(typeid(Arctan2)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			return make_operand<Real>(atan2(value_of<Real>(b), value_of<Real>(a)));
		}
	);
}