# Expression Evaluator

This is a small compiler-style calculator written in C with Flex and Bison. It reads one line at a time, prints the tokens, evaluates the expression, and remembers variable values for later lines.

## Current Project Layout

Everything important is now in the project root so it looks simpler:

- `lexer.l`
- `parser.y`
- `symtab.c`
- `symtab.h`
- `main.c`
- `sample_input.txt`
- `expected_output.txt`
- `test_cases.sh`
- `Makefile`

Generated files such as `lex.yy.c`, `parser.tab.c`, `parser.tab.h`, and `evaluator` are created by `make` and do not need to stay in the folder.

## What The Program Does

1. Flex reads the text and turns it into tokens like numbers, identifiers, and operators.
2. Bison uses the grammar to understand the expression.
3. The semantic actions calculate the result and store variables like `x = 10`.

## How To Build It

Open a terminal in the `expression-evaluator` folder and run:

```bash
make
```

That builds the `evaluator` program.

## How To Run It

Run the sample file:

```bash
make run
```

Run your own file:

```bash
make run INPUT=your_file.txt
```

You can also run the binary directly:

```bash
./evaluator
./evaluator your_file.txt
```

## How To Test It

Run the built-in test script:

```bash
make test
```

or:

```bash
bash test_cases.sh
```

The test script checks the sample input and a few error cases.

## Example Output

```text
Expression: 3 + 4 * 2
Tokens: [NUMBER:3, PLUS, NUMBER:4, MULTIPLY, NUMBER:2]
Result: 11
```

## Grammar

The parser uses this grammar:

```text
expr    : expr '+' term
        | expr '-' term
        | term
        ;

term    : term '*' factor
        | term '/' factor
        | factor
        ;

factor  : '(' expr ')'
        | NUMBER
        | IDENTIFIER
        ;

statement : IDENTIFIER '=' expr
          | expr
          ;
```

`*` and `/` have higher precedence than `+` and `-`, and parentheses control grouping.

## Symbol Table

Variables are saved in memory while the program is running. If you assign `x = 10`, later lines can use `x` in new expressions.

## Limitations

- No unary minus, such as `-5`.
- No exponent operator.
- One expression per line.
- Invalid input prints a clean `Error:` message.

## If Something Does Not Work

If `make` fails, check that Flex, Bison, GCC, and Make are installed and available in your terminal. On Windows, use an MSYS2 terminal.
