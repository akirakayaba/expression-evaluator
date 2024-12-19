# C++ Expression Evaluator

An advanced mathematical expression parser and evaluator built in C++23 that processes complex mathematical expressions with support for multiple data types, operations, and functions.

## Features

### Core Operations
- Integer and floating-point arithmetic (`+`, `-`, `*`, `/`, `%`, `**`)
- Parenthetical expressions and operator precedence
- Unary operators (`+`, `-`, `!`)
- Boolean operations (`AND`, `OR`, `NOT`, `XOR`, `NAND`, `NOR`, `XNOR`)
- Relational operators (`==`, `!=`, `<`, `>`, `<=`, `>=`)

### Mathematical Functions
- Trigonometric: `sin`, `cos`, `tan`, `arcsin`, `arccos`, `arctan`, `arctan2`
- Logarithmic: `log`, `ln`, `lb`
- Others: `abs`, `ceil`, `floor`, `exp`, `sqrt`, `min`, `max`, `pow`

### Advanced Features
- Variable support with assignment
- Mixed-type operations (integers with reals)
- Previous result storage and retrieval
- Error handling and reporting
- Constants (`pi`, `e`)

## Project Structure

```
src/
├── ee/                    # Core expression evaluator components
│   ├── tokenizer.hpp      # Expression tokenization
│   ├── parser.hpp         # Infix to RPN conversion
│   ├── RPNEvaluator.hpp   # RPN evaluation engine
│   └── expression_evaluator.hpp  # Main interface
├── types/                 # Data type implementations
│   ├── boolean.hpp        # Boolean operations
│   ├── integer.hpp        # Integer operations
│   ├── real.hpp          # Real number operations
│   └── variable.hpp      # Variable handling
└── operations/           # Operation implementations
    ├── operator.hpp      # Basic operators
    ├── function.hpp      # Mathematical functions
    └── pseudo_operation.hpp  # Special operations
```

## Usage Examples

```cpp
ExpressionEvaluator ee;

// Basic arithmetic
auto result = ee.evaluate("2 + 3 * 4");  // Returns 14

// Functions and constants
result = ee.evaluate("sin(pi/2)");  // Returns 1.0

// Boolean operations
result = ee.evaluate("true and not false");  // Returns true

// Variables
result = ee.evaluate("x = 5");
result = ee.evaluate("x * 2");  // Returns 10

// Mixed operations
result = ee.evaluate("1 + 3.3");  // Returns 4.3

// Complex expressions
result = ee.evaluate("(5+6*7)*(4+3)/(1+(5+6*7))");  // Returns 6
```

## Implementation Strategies

The project offers five different RPN implementation approaches:
1. Big If-Statement
2. Operand Polymorph
3. Operator Polymorph
4. Double Dispatch
5. Lookup Table

## Requirements

- C++23 compatible compiler
- Boost Multiprecision Library
- CMake 3.12 or higher

## Building

```bash
mkdir build
cd build
cmake ..
make
```

## Running Tests

```bash
cd build
ctest
```

## Error Handling

The evaluator handles various error conditions:
- Invalid syntax
- Undefined variables
- Type mismatches
- Division by zero
- Invalid function arguments

## Documentation

Detailed documentation can be found in the `docs` directory:
- [Architecture Overview](docs/architecture.md)
- [Grammar Specification](docs/grammar.md)
- [API Reference](docs/api.md)

## License

This project is copyright of Garth Santor/Trinh Han. All rights reserved.

## Contributing

This is an educational project and is not open for contributions. Feel free to fork and modify for your own use following the license terms.

## Acknowledgments

This project was developed as part of the INFO-3140 Object-Oriented Analysis and Modeling course at Fanshawe College.
