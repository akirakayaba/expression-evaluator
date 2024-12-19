#include <ee/RPNEvaluator.hpp>
#include <ee/expression_evaluator.hpp>
#include <ee/operator.hpp>
#include <ee/integer.hpp>
#include <ee/boolean.hpp>
#include <ee/variable.hpp>
#include <ee/function.hpp>
#include <ee/operand.hpp>
#include <cmath>
#include <cstdlib>
#include <algorithm>

/**
 * @brief Initializes the lookup table with all supported operations
 *
 * This function populates the lookup table with lambda functions that implement
 * various operations including:
 * - Unary operators (negation, factorial, logical not)
 * - Binary arithmetic operators (+, -, *, /, %, **)
 * - Boolean operators (and, or, xor, etc.)
 * - Comparison operators (==, !=, <, >, etc.)
 * - Mathematical functions (abs, sin, cos, etc.)
 * - Two-argument functions (max, min, pow, etc.)
 */
void RPNEvaluator::initialize() {
	/*=============================================
	 * Unary Operators
	 *=============================================*/

	 /* Negation (-): Handles both Integer and Real numbers
	  * For integers: returns -n
	  * For reals: returns -x
	  */
	lookupTable.emplace(std::type_index(typeid(Negation)), 
		[](Operand::pointer_type a, Operand::pointer_type)->Operand::pointer_type {
			try {
				if (is<Integer>(a)) return make_operand<Integer>(-value_of<Integer>(a));
				else return make_operand<Real>(-value_of<Real>(a));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/* Factorial (!): Computes n! for integer values
	 * Uses boost::multiprecision for handling large numbers
	 * Only works with positive integers
	 */
	lookupTable.emplace(std::type_index(typeid(Factorial)),
		[](Operand::pointer_type a, Operand::pointer_type)->Operand::pointer_type {
			try {
				boost::multiprecision::cpp_int val = value_of<Integer>(a);
				boost::multiprecision::cpp_int factorial{ 1 };
				for (; val > 0; val--) { factorial *= val; }
				return make_operand<Integer>(factorial);
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/* Logical NOT: Inverts boolean values
	 * true -> false
	 * false -> true
	 */
	lookupTable.emplace(std::type_index(typeid(Not)),
		[](Operand::pointer_type a, Operand::pointer_type)->Operand::pointer_type {
			try {
				bool val = value_of<Boolean>(a);
				return make_operand<Boolean>(!val);
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/*=============================================
	 * Binary Arithmetic Operators
	 *=============================================*/

	 /* Multiplication (*): Handles Integer and Real numbers
	  * Performs type promotion if either operand is Real
	  */
	lookupTable.emplace(std::type_index(typeid(Multiplication)),
		[](Operand::pointer_type a, Operand::pointer_type b){
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Real>(val_b * val_a);
				}
				else return make_operand<Integer>(value_of<Integer>(b) * value_of<Integer>(a));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/* Division (/): Handles Integer and Real numbers
	 * Performs type promotion if either operand is Real
	 * Note: Does not check for division by zero
	 */
	lookupTable.emplace(std::type_index(typeid(Division)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Real>(val_b / val_a);
				}
				else return make_operand<Integer>(value_of<Integer>(b) / value_of<Integer>(a));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/* Addition (+): Handles Integer and Real numbers
	 * Performs type promotion if either operand is Real
	 */
	lookupTable.emplace(std::type_index(typeid(Addition)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Real>(val_b + val_a);
				}
				else return make_operand<Integer>(value_of<Integer>(b) + value_of<Integer>(a));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/**
	*Subtraction operation
	*@brief Subtracts two numeric operands (b - a)
	*@param a Second operand (subtrahend)
	*@param b First operand (minuend)
	*@return Numeric operand containing the result of subtraction
	*@note If either operand is Real, performs Real subtraction. Otherwise, performs Integer subtraction.
	*@throws std::exception if a computation error occurs
	*/
	lookupTable.emplace(std::type_index(typeid(Subtraction)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Real>(val_b - val_a);
				}
				else return make_operand<Integer>(value_of<Integer>(b) - value_of<Integer>(a));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/**
	*Modulus operation
	*@brief Computes the remainder of integer division(b% a)
	*@param a Second operand(divisor)
	*@param b First operand(dividend)
	*@return Integer operand containing the remainder
	*@throws std::exception if operands are not Integer type
	*/
	lookupTable.emplace(std::type_index(typeid(Modulus)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try { return make_operand<Integer>(value_of<Integer>(b) % value_of<Integer>(a)); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/**
	*Power operation
	*@brief Raises a numeric base to the power of an exponent (b^a)
	*@param a Second operand (exponent)
	*@param b First operand (base)
	*@return Numeric operand containing the result of exponentiation
	*@note If either operand is Real, performs Real exponentiation.
	*If both are Integer but exponent is negative, converts to Real and computes.
	*Otherwise, computes Integer power.
	*@throws std::exception if a computation error occurs
	*/
	lookupTable.emplace(std::type_index(typeid(Power)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				// If either operand is Real or we have a negative exponent, perform Real calculation
				if (is<Real>(a) || is<Real>(b)) {
					auto base = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					auto exp = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					return make_operand<Real>(boost::multiprecision::pow(base, exp));
				}
				// Both are Integer 
				else if (is<Integer>(a) && is<Integer>(b)) {
					auto base = value_of<Integer>(b);
					auto exponent = value_of<Integer>(a);
					Integer::value_type result = 1;

					// Handle negative exponents by converting to Real
					if (exponent < 0) {
						Real::value_type realBase = Real::value_type(base);
						Real::value_type realExp = Real::value_type(exponent);
						return make_operand<Real>(boost::multiprecision::pow(realBase, realExp));
					}

					// Calculate positive integer powers
					for (Integer::value_type i = 0; i < exponent; ++i) {
						result *= base;
					}
					return make_operand<Integer>(result);
				}
				else {
					throw std::exception("Error: Invalid Operand Type");
				}
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/*=============================================
	* Variable Assignment
	*=============================================*/

	/* Assignment (=): Assigns a value to a variable
	 * Throws exception if target is not a variable
	 */
	lookupTable.emplace(std::type_index(typeid(Assignment)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (!is<Variable>(b))
					throw std::exception("Error: assignment to a non-variable.");

				auto var = convert<Variable>(b);
				var->set(a);
				return var;
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	
	/** Logical AND operation
	* @brief Performs boolean AND between two operands (a && b)
	* @param a First boolean operand
	* @param b Second boolean operand
	* @return Boolean operand containing the result of AND operation
	* @throws std::exception if operands cannot be converted to Boolean type
	*/
	lookupTable.emplace(std::type_index(typeid(And)),
		[](Operand::pointer_type a, Operand::pointer_type b)->Operand::pointer_type {
			try {
				bool val_a = value_of<Boolean>(a);
				bool val_b = value_of<Boolean>(b);
				return make_operand<Boolean>(val_b && val_a);
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Logical NAND operation
	* @brief Performs boolean NAND between two operands (!(a && b))
	* @param a First boolean operand
	* @param b Second boolean operand
	* @return Boolean operand containing the negation of AND operation
	* @throws std::exception if operands cannot be converted to Boolean type
	*/
	lookupTable.emplace(std::type_index(typeid(Nand)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try { return make_operand<Boolean>(!(value_of<Boolean>(b) && value_of<Boolean>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Logical NOR operation
	* @brief Performs boolean NOR between two operands (!(a || b))
	* @param a First boolean operand
	* @param b Second boolean operand
	* @return Boolean operand containing the negation of OR operation
	* @throws std::exception if operands cannot be converted to Boolean type
	*/
	lookupTable.emplace(std::type_index(typeid(Nor)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try { return make_operand<Boolean>(!(value_of<Boolean>(b) || value_of<Boolean>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Logical OR operation
	* @brief Performs boolean OR between two operands (a || b)
	* @param a First boolean operand
	* @param b Second boolean operand
	* @return Boolean operand containing the result of OR operation
	* @throws std::exception if operands cannot be converted to Boolean type
	*/
	lookupTable.emplace(std::type_index(typeid(Or)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				bool val_a = value_of<Boolean>(a);
				bool val_b = value_of<Boolean>(b);
				return make_operand<Boolean>(val_b || val_a);
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/** Logical XOR operation
	 * @brief Performs boolean exclusive OR between two operands (a ^ b)
	 * @param a First boolean operand
	 * @param b Second boolean operand
	 * @return Boolean operand true if operands are different, false if same
	 * @throws std::exception if operands cannot be converted to Boolean type
	 */
	lookupTable.emplace(std::type_index(typeid(Xor)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try { return make_operand<Boolean>(value_of<Boolean>(b) ^ value_of<Boolean>(a)); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Logical XNOR operation
	* @brief Performs boolean XNOR between two operands (!(a ^ b))
	* @param a First boolean operand
	* @param b Second boolean operand
	* @return Boolean operand true if operands are same, false if different
	* @throws std::exception if operands cannot be converted to Boolean type
	*/
	lookupTable.emplace(std::type_index(typeid(Xnor)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				bool val_a = value_of<Boolean>(a);
				bool val_b = value_of<Boolean>(b);
				return make_operand<Boolean>(!(val_b ^ val_a));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Equality comparison
	* @brief Compares two operands for equality
	* @param a First operand (Boolean, Integer, or Real)
	* @param b Second operand (Boolean, Integer, or Real)
	* @return Boolean operand containing true if equal, false otherwise
	* @note Performs type promotion if mixing Integer and Real
	* @throws std::exception if operands are of incompatible types
	*/
	lookupTable.emplace(std::type_index(typeid(Equality)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Boolean>(val_b == val_a);
				}
				if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) == value_of<Boolean>(a)); }
				else return make_operand<Boolean>(value_of<Integer>(b) == value_of<Integer>(a)); 
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
			
		}
	);
	/** Inequality comparison
	* @brief Compares two operands for inequality
	* @param a First operand (Boolean, Integer, or Real)
	* @param b Second operand (Boolean, Integer, or Real)
	* @return Boolean operand containing true if not equal, false otherwise
	* @note Performs type promotion if mixing Integer and Real
	* @throws std::exception if operands are of incompatible types
	*/
	lookupTable.emplace(std::type_index(typeid(Inequality)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Boolean>(val_b != val_a);
				}
				if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) != value_of<Boolean>(a)); }
				else return make_operand<Boolean>(value_of<Integer>(b) != value_of<Integer>(a)); 
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/** Greater than comparison
	 * @brief Compares if first operand is greater than second
	 * @param a First operand (Boolean, Integer, or Real)
	 * @param b Second operand (Boolean, Integer, or Real)
	 * @return Boolean operand containing true if b > a, false otherwise
	 * @note Performs type promotion if mixing Integer and Real
	 * @throws std::exception if operands are of incompatible types
	 */
	lookupTable.emplace(std::type_index(typeid(Greater)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Boolean>(val_b > val_a);
				}
				if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) > value_of<Boolean>(a)); }
				else return make_operand<Boolean>(value_of<Integer>(b) > value_of<Integer>(a));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Greater than or equal comparison
	* @brief Compares if first operand is greater than or equal to second
	* @param a First operand (Boolean, Integer, or Real)
	* @param b Second operand (Boolean, Integer, or Real)
	* @return Boolean operand containing true if b >= a, false otherwise
	* @note Performs type promotion if mixing Integer and Real
	* @throws std::exception if operands are of incompatible types
	*/
	lookupTable.emplace(std::type_index(typeid(GreaterEqual)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Boolean>(val_b >= val_a);
				}
				if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) >= value_of<Boolean>(a)); }
				else  return make_operand<Boolean>(value_of<Integer>(b) >= value_of<Integer>(a));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Less than comparison
	* @brief Compares if first operand is less than second
	* @param a First operand (Boolean, Integer, or Real)
	* @param b Second operand (Boolean, Integer, or Real)
	* @return Boolean operand containing true if b < a, false otherwise
	* @note Performs type promotion if mixing Integer and Real
	* @throws std::exception if operands are of incompatible types
	*/
	lookupTable.emplace(std::type_index(typeid(Less)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Boolean>(val_b < val_a);
				}
				if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) < value_of<Boolean>(a)); }
				else  return make_operand<Boolean>(value_of<Integer>(b) < value_of<Integer>(a)); 
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/** Less than or equal comparison
	 * @brief Compares if first operand is less than or equal to second
	 * @param a First operand (Boolean, Integer, or Real)
	 * @param b Second operand (Boolean, Integer, or Real)
	 * @return Boolean operand containing true if b <= a, false otherwise
	 * @note Performs type promotion if mixing Integer and Real
	 * @throws std::exception if operands are of incompatible types
	 */
	lookupTable.emplace(std::type_index(typeid(LessEqual)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					auto val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					auto val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Boolean>(val_b <= val_a);
				}
				if (is<Boolean>(a) && is<Boolean>(b)) { return make_operand<Boolean>(value_of<Boolean>(b) <= value_of<Boolean>(a)); }
				else return make_operand<Boolean>(value_of<Integer>(b) <= value_of<Integer>(a)); 
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/*=============================================
	 * Mathematical Functions
	 *=============================================*/

	 /* Absolute Value (abs): Returns absolute value
	  * Handles both Integer and Real numbers
	  */
	lookupTable.emplace(std::type_index(typeid(Abs)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try {
				if (is<Real>(a)) { return make_operand<Real>(abs(value_of<Real>(a))); }
				return make_operand<Integer>(abs(value_of<Integer>(a)));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	 /* Arccos Value (acos): Returns acos value
	  * Handles both Integer and Real numbers
	  */
	lookupTable.emplace(std::type_index(typeid(Arccos)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(acos(value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Inverse sine (arcsin) function
	* @brief Calculates the inverse sine of a value in radians
	 * @param a Operand containing a Real value between -1 and 1
	* @return Real value containing the angle in radians between -pi/2 and pi/2
	* @throws std::exception if input is outside [-1,1] or not convertible to Real
	*/
	lookupTable.emplace(std::type_index(typeid(Arcsin)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(asin(value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Inverse tangent (arctan) function
	* @brief Calculates the inverse tangent of a value
	* @param a Operand containing a Real value
	* @return Real value containing the angle in radians between -pi/2 and pi/2
	* @throws std::exception if value cannot be converted to Real
	*/
	lookupTable.emplace(std::type_index(typeid(Arctan)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(atan(value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Ceiling function
	* @brief Returns the smallest integer greater than or equal to a number
	* @param a Operand containing a Real value
	* @return Real value rounded up to the nearest integer
	* @throws std::exception if value cannot be converted to Real
	*/
	lookupTable.emplace(std::type_index(typeid(Ceil)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(ceil(value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Cosine function
	* @brief Calculates the cosine of an angle in radians
	* @param a Operand containing a Real value representing angle in radians
	* @return Real value containing the cosine result between -1 and 1
	* @throws std::exception if value cannot be converted to Real
	*/
	lookupTable.emplace(std::type_index(typeid(Cos)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(cos(value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/** Exponential function
	 * @brief Calculates e raised to the power of x (e^x)
	 * @param a Operand containing a Real value
	 * @return Real value containing e^x
	 * @throws std::exception if value cannot be converted to Real
	 */
	lookupTable.emplace(std::type_index(typeid(Exp)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(exp(value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Floor function
	* @brief Returns the largest integer less than or equal to a number
	* @param a Operand containing a Real value
	* @return Real value rounded down to the nearest integer
	* @throws std::exception if value cannot be converted to Real
	*/
	lookupTable.emplace(std::type_index(typeid(Floor)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(floor(value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/** Binary logarithm function
	 * @brief Calculates the logarithm base 2 of a value
	 * @param a Operand containing a positive Real value
	 * @return Real value containing log2(x)
	 * @throws std::exception if input is <= 0 or not convertible to Real
	 */
	lookupTable.emplace(std::type_index(typeid(Lb)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(log(value_of<Real>(a)) / log(Real::value_type(2.0))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Natural logarithm function	
	* @brief Calculates the natural logarithm (base e) of a value
	* @param a Operand containing a positive Real value
	* @return Real value containing ln(x)
	* @throws std::exception if input is <= 0 or not convertible to Real
	*/
	lookupTable.emplace(std::type_index(typeid(Ln)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(log(value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Sine function
	* @brief Calculates the sine of an angle in radians
	* @param a Operand containing a Real value representing angle in radians
	* @return Real value containing the sine result between -1 and 1
	* @throws std::exception if value cannot be converted to Real
	*/
	lookupTable.emplace(std::type_index(typeid(Sin)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(sin(value_of<Real>(a)));}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Square root function
	* @brief Calculates the square root of a value
	* @param a Operand containing a non-negative Real value
	* @return Real value containing root x
	* @throws std::exception if input is < 0 or not convertible to Real
	*/
	lookupTable.emplace(std::type_index(typeid(Sqrt)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(sqrt(value_of<Real>(a)));}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Tangent function
	* @brief Calculates the tangent of an angle in radians
	* @param a Operand containing a Real value representing angle in radians
	* @return Real value containing tan(x)
	* @throws std::exception if value cannot be converted to Real or angle is pi/2 + pi n
	*/
	lookupTable.emplace(std::type_index(typeid(Tan)),
		[](Operand::pointer_type a, Operand::pointer_type) {
			try { return make_operand<Real>(tan(value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/*2-ARG*/
	/** Maximum function
	* @brief Returns the larger of two values
	* @param a First operand (Integer or Real)
	* @param b Second operand (Integer or Real)
	* @return Real if either input is Real, Integer otherwise
	* @throws std::exception if values cannot be converted to numeric types
	*/
	lookupTable.emplace(std::type_index(typeid(Max)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					Real::value_type val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					Real::value_type val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Real>(std::max(val_a, val_b));
				}
				return make_operand<Integer>(std::max(value_of<Integer>(a), value_of<Integer>(b)));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
	/** Minimum function
	* @brief Returns the smaller of two values
	* @param a First operand (Integer or Real)
	* @param b Second operand (Integer or Real)
	* @return Real if either input is Real, Integer otherwise
	* @throws std::exception if values cannot be converted to numeric types
	*/
	lookupTable.emplace(std::type_index(typeid(Min)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
				if (is<Real>(a) || is<Real>(b)) {
					Real::value_type val_a = is<Real>(a) ? value_of<Real>(a) : Real::value_type(value_of<Integer>(a));
					Real::value_type val_b = is<Real>(b) ? value_of<Real>(b) : Real::value_type(value_of<Integer>(b));
					return make_operand<Real>(std::min(val_a, val_b));
				}
				return make_operand<Integer>(std::min(value_of<Integer>(a), value_of<Integer>(b)));
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/** Power function
	* @brief Raises a number to the specified power
	* @param a Exponent operand (Integer or Real)
	* @param b Base operand (Integer or Real)
	* @return Real if either input is Real or exponent is negative, Integer otherwise
	* @throws std::exception if values cannot be converted to numeric types
	*/
	lookupTable.emplace(std::type_index(typeid(Pow)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try {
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
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);

	/** Two-argument inverse tangent
	 * @brief Calculates inverse tangent using two parameters to determine quadrant
	 * @param a Y-coordinate (Real value)
	 * @param b X-coordinate (Real value)
	 * @return Real value containing the angle in radians from -pi to pi
	 * @throws std::exception if values cannot be converted to Real type
	 */
	lookupTable.emplace(std::type_index(typeid(Arctan2)),
		[](Operand::pointer_type a, Operand::pointer_type b) {
			try { return make_operand<Real>(atan2(value_of<Real>(b), value_of<Real>(a))); }
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	); 

	/*=============================================
	 * Result Storage
	 *=============================================*/

	 /* Result retrieval: Accesses previously computed results
	  * Throws out_of_range if index is invalid
	  * Index is 1-based (result(1) is first result)
	  */
	lookupTable.emplace(std::type_index(typeid(Result)),
		[this](Operand::pointer_type a, Operand::pointer_type) -> Operand::pointer_type {
			try {
				int index = static_cast<int>(value_of<Integer>(a));
				if (index <= 0 || index > this->previous_results.size()) throw std::out_of_range("Invalid result index");
				return convert<Operand>(this->previous_results[index - 1]);
			}
			catch (std::exception& e) { throw std::exception(e.what()); }
		}
	);
}