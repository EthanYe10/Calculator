# CLAUDE.md — AI Assistant Guide for Calculator

## Project Overview

A C++17 command-line calculator that parses and evaluates mathematical expressions using a recursive descent parser and Abstract Syntax Tree (AST). Written by Ethan Ye (MIT License).

## Repository Structure

```
Calculator/
├── CMakeLists.txt        # CMake build configuration (C++17, requires CMake 3.10+)
├── LICENSE               # MIT License
├── README.md             # User-facing documentation
├── .gitignore            # Ignores build/, *.exe, *.o, IDE dirs, .DS_Store
├── include/              # Header files (all components declared here)
│   ├── Node.h            # Abstract base class for all AST nodes
│   ├── NumberNode.h      # Numeric literal nodes (long double)
│   ├── VariableNode.h    # Variable reference nodes
│   ├── BinaryOpNode.h    # Add, Subtract, Multiply, Divide, Power nodes
│   ├── UnaryOpNode.h     # Negate, Abs, Factorial nodes
│   ├── FuncNode.h        # Sin, Cos, Tan, ArcSin, ArcCos, ArcTan, Exp, Ln, LogTen, Log, Sqrt nodes
│   ├── Lexicography.h    # Tokenizer declarations
│   ├── Parser.h          # Parser declarations
│   └── Calculator.h      # Calculator engine declarations
└── src/                  # Implementation files
    ├── main.cpp          # Interactive CLI entry point
    ├── Calculator.cpp    # Calculator engine (variable storage, evaluation, formatting)
    ├── Lexicography.cpp  # Tokenizer (string → token stream)
    └── Parser.cpp        # Recursive descent parser (tokens → AST)
```

## Architecture

### Data Flow

```
User Input (string)
    → Lexicography::tokenize()  → std::vector<Token>
    → Parser::parse()           → std::unique_ptr<Node> (AST)
    → Node::evaluate(varMap)    → long double
    → Calculator::formatNumber() → string output
```

### AST Node Hierarchy

All nodes inherit from `Node` (abstract) and implement:
- `evaluate(const std::map<std::string, long double>&) const` — computes value
- `clone() const` — deep copy (used for storing variable ASTs)

Node types:
- **Leaf nodes**: `NumberNode`, `VariableNode`
- **Unary nodes**: `NegateNode`, `AbsNode`, `FactorialNode`
- **Binary nodes**: `AddNode`, `SubtractNode`, `MultiplyNode`, `DivideNode`, `PowerNode`
- **Function nodes**: `SinNode`, `CosNode`, `TanNode`, `ArcSinNode`, `ArcCosNode`, `ArcTanNode`, `ExpNode`, `LnNode`, `LogTenNode`, `LogNode`, `SqrtNode`

### Parser Precedence (lowest to highest)

1. Assignment (`=`)
2. Addition/Subtraction (`+`, `-`)
3. Multiplication/Division (`*`, `/`)
4. Exponentiation (`^`) — right-associative
5. Unary prefix (`-`)
6. Postfix factorial (`!`)
7. Primary: numbers, variables, function calls, parentheses `()`, absolute value `|x|`

### Calculator Engine (Calculator.cpp)

- Stores variables as `std::map<std::string, long double>` and corresponding AST nodes
- Predefined constants: `pi`, `e`, `deg2rad`, `rad2deg` (all preserved by default)
- **Preserved variables**: survive `clear()` — tracked in a separate set
- `evaluate(expr)`: tokenizes → parses → evaluates; stores result in `ans`
- `formatNumber()`: strips trailing zeros for clean output

### Tokenizer (Lexicography.cpp)

Token types: `NUMBER`, `VARIABLE`, `FUNCTION`, `PLUS`, `MINUS`, `MULTIPLY`, `DIVIDE`, `POWER`, `FACTORIAL`, `LPAREN`, `RPAREN`, `ABS`, `ASSIGN`, `COMMA`, `PRESERVE`, `REMOVE`, `END`

Recognized function keywords: `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `exp`, `ln`, `log10`, `log`, `sqrt`, `abs`, `pow`, `fact`

### CLI Commands (main.cpp)

| Command | Effect |
|---------|--------|
| `help` | Print usage and available functions |
| `vars` | List all current variables and their values |
| `clear` | Delete all non-preserved variables |
| `preserve <var>` | Mark variable as preserved across `clear()` |
| `remove <var>` | Unmark variable from preserved set |
| `exit` / `quit` | Exit the program |

## Build System

### Building

```bash
mkdir build && cd build
cmake ..
make
```

Produces executable: `build/calculator`

### Running

```bash
./build/calculator
```

Interactive prompt `>` accepts expressions and commands.

### Requirements

- CMake >= 3.10
- C++17-compatible compiler (GCC, Clang, MSVC)
- No external dependencies

## Development Conventions

### Code Style

- **No** `using namespace std;` at file/global scope — always qualify (`std::string`, etc.)
- `std::unique_ptr` for all AST node ownership (RAII, no raw `new`/`delete` in logic)
- Doxygen-style comments on all public declarations
- `const`-correctness enforced throughout
- Error conditions throw `std::runtime_error` (caught in main loop)

### Error Handling

Errors are thrown from the AST evaluation layer and caught in `Calculator::evaluate()` or `main()`. Common cases:
- Division by zero → `DivideNode::evaluate()`
- Negative base with non-integer exponent → `PowerNode::evaluate()`
- Factorial of negative/non-integer → `FactorialNode::evaluate()`
- Undefined variable → `VariableNode::evaluate()`
- Parse errors → `Parser` methods

### Adding a New Function

1. Add a new node class to `include/FuncNode.h` inheriting from `Node`
2. Implement `evaluate()` and `clone()` in the header (or in a new `.cpp`)
3. Register the function keyword in `Lexicography.cpp` (tokenizer keyword list)
4. Add a parsing case in `Parser::parsePrimary()` in `Parser.cpp`

### Adding a New Binary Operator

1. Add node class to `include/BinaryOpNode.h`
2. Add token type to `Lexicography.h` and tokenizer logic in `Lexicography.cpp`
3. Insert at the appropriate precedence level in `Parser.cpp`

## Key Files for Common Tasks

| Task | Files |
|------|-------|
| Change operator precedence | `src/Parser.cpp` |
| Add math function | `include/FuncNode.h`, `src/Lexicography.cpp`, `src/Parser.cpp` |
| Change variable behavior | `src/Calculator.cpp`, `include/Calculator.h` |
| Modify output formatting | `src/Calculator.cpp` (`formatNumber`) |
| Add CLI command | `src/main.cpp` |
| Change token types | `include/Lexicography.h`, `src/Lexicography.cpp` |

## Git Workflow

- Default development branch: `claude/add-claude-documentation-McJUc`
- Remote: `origin` → `EthanYe10/Calculator`
- Commit messages should be descriptive and reference the component changed
