# Lexical Analyzer Using C

## 1. Project Overview

A Lexical Analyzer is the first phase of a compiler, also known as a Scanner. It reads the source code character by character, groups characters into meaningful sequences called lexemes, and classifies them into different token categories.

This project implements a simple Lexical Analyzer using C programming. It reads a C source code file, identifies various tokens, classifies them, and displays the results in a structured tabular format.

## 2. Objectives

- Understand the working principle of the lexical analysis phase of a compiler.
- Identify and classify different types of tokens.
- Implement file handling and character processing in C.
- Recognize valid and invalid constants.
- Understand how source code is converted into tokens.

## 3. Features

- **Keyword Identification:** Recognizes C reserved keywords such as `int`, `float`, `if`, `else`, and `return`.
- **Identifier Identification:** Detects variable and function names.
- **Constant Identification:** Recognizes integer, floating-point, and scientific notation constants.
- **Operator Identification:** Detects arithmetic, relational, logical, assignment, increment, and decrement operators.
- **Special Symbol Identification:** Recognizes brackets, braces, parentheses, commas, and semicolons.
- **String and Character Recognition:** Identifies string literals and character constants.
- **Comment Handling:** Skips single-line and multiline comments.
- **Preprocessor Recognition:** Identifies directives such as `#include` and `#define`.
- **Error Detection:** Identifies certain invalid constants and malformed tokens.
- **Formatted Output:** Displays identified tokens and their corresponding types in a table.

## 4. Technologies Used

- Programming Language: C
- Compiler: GCC
- Operating System: Linux
- Concepts: File Handling, Pointers, Strings, Functions, and Character Classification.

## 5. Project Structure

```text
Lexical-Analyzer/
│
├── main.c
├── keyword.c
├── keyword.h
├── input.c
└── README.md
```

- `main.c` – Reads the input file and performs token identification.
- `keyword.c` – Implements functions for checking and classifying tokens.
- `keyword.h` – Contains function declarations.
- `input.c` – Provides sample C source code for lexical analysis.
- `README.md` – Project documentation.

## 6. Token Categories

| Token Type | Examples |
|---|---|
| Keywords | `int`, `char`, `if`, `return` |
| Identifiers | `main`, `count`, `result` |
| Integer Constants | `10`, `100`, `250` |
| Float Constants | `12.5`, `3.14` |
| Operators | `+`, `-`, `*`, `/`, `==`, `!=` |
| Special Symbols | `()`, `{}`, `[]`, `;`, `,` |
| String Literals | `"Hello World"` |
| Character Constants | `'A'`, `'\n'` |
| Preprocessor Directives | `#include`, `#define` |

## 7. Working Procedure

1. Open the C source code file using file handling functions.
2. Read the source code character by character using `fgetc()`.
3. Group characters to form individual lexemes.
4. Check and classify each lexeme using separate checking functions.
5. Identify and skip comments and process preprocessor directives.
6. Display each token with its corresponding token type.

## 8. Compilation and Execution

Compile the project using GCC:

```bash
gcc -Wall -Wextra main.c keyword.c -o lexer
```

Run the executable:

```bash
./lexer
```

## 9. Sample Input

```c
int main()
{
    int a = 10;
    int b = 20;

    if(a != b)
    {
        printf("Hello World");
    }

    return 0;
}
```

## 10. Sample Output

```text
+----------------------+----------------------+
| Token                | Token Type           |
+----------------------+----------------------+
| int                  | Keyword              |
| main                 | Identifier           |
| (                    | Special Symbol       |
| )                    | Special Symbol       |
| {                    | Special Symbol       |
| int                  | Keyword              |
| a                    | Identifier           |
| =                    | Operator             |
| 10                   | Integer Constant     |
| ;                    | Special Symbol       |
+----------------------+----------------------+
```

*Note: The output above is a shortened illustration.*

## 11. Concepts Learned

- Basics of Compiler Design.
- Lexical Analysis and Tokenization.
- C File Handling.
- String Manipulation.
- Character Classification using `ctype.h`.
- Functions and Modular Programming.
- Operator and Constant Recognition.

## 12. Future Enhancements

- Add line number tracking for each token.
- Improve error detection and reporting.
- Support additional numeric formats such as hexadecimal and octal constants.
- Improve handling of complex escape sequences.
- Extend support for more C language constructs.

## 13. Author

**Sandhiya Selvaraj**

Developed as a C Programming project to understand the first phase of compiler design.
