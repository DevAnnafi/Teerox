# Language Specification

## 1. Scope

This document defines the initial lexical specification for an
indentation-sensitive programming language.

Parser, type system, memory management, and runtime semantics
are outside the scope of this revision.

## 2. Lexer

The lexer converts source text into an ordered sequence of tokens.
Tokens represent identifiers, keywords, literals, operators,
delimiters, and program structure.

### 2.1 Tokenization Rules

1. Every token stream must end with exactly one `EOF` token.

2. Every nonblank statement-ending line produces a `NEWLINE`
   token, including the final line if it has no physical line break.

3. A `STRING` token stores the string contents without the
   surrounding quotation marks.

4. When multiple indentation blocks end simultaneously, the
   lexer emits one `DEDENT` token per closed block before
   processing the next statement.

5. The lexer uses a stack to track established indentation levels.

6. The indentation stack initially contains `[0]`.

7. If a nonblank line's indentation exceeds the top of the
   stack, the lexer pushes the new level and emits an `INDENT`
   token.

8. If a nonblank line's indentation is less than the top of
   the stack, the lexer pops levels and emits one `DEDENT`
   token per pop until the current indentation matches an
   established level.

9. A transition from eight spaces to zero with a stack of
   `[0, 4, 8]` emits two `DEDENT` tokens.

10. If a decreased indentation level does not match an
    established level, the lexer raises an indentation error.

11. At the end of the file, the lexer pops all remaining
    indentation levels except zero, emits one `DEDENT` token
    per pop, and emits `EOF`.

12. Blank lines and whitespace-only lines are ignored without
    emitting `NEWLINE`, `INDENT`, or `DEDENT` tokens.

13. Tabs in the leading indentation of nonblank lines raise
    an indentation error. Only spaces are supported for
    indentation.

14. A string that reaches a physical newline or the end of
    the file without a closing quotation mark raises an
    unterminated string error. Only single-line, double-quoted
    strings are supported. Triple-quoted strings are not
    supported.

## 3. Token Types

The following token inventory covers the syntax used in the
three Version 1 example programs. Additional operators are
provisional.

| Category | Token Type | Example |
| --- | --- | --- |
| Identifier | `IDENTIFIER` | `x`, `print` |
| Keyword | `KEYWORD` | `if`, `else`, `for`, `in` |
| Literal | `NUMBER` | `1` |
| Literal | `STRING` | `"Hello, World!"` |
| Arithmetic | `PLUS` | `+` |
| Arithmetic | `MINUS` | `-` |
| Arithmetic | `STAR` | `*` |
| Arithmetic | `SLASH` | `/` |
| Arithmetic | `MODULO` | `%` |
| Assignment | `ASSIGN` | `=` |
| Comparison | `EQ` | `==` |
| Comparison | `NEQ` | `!=` |
| Comparison | `LT` | `<` |
| Comparison | `GT` | `>` |
| Comparison | `LTE` | `<=` |
| Comparison | `GTE` | `>=` |
| Delimiter | `LPAREN` | `(` |
| Delimiter | `RPAREN` | `)` |
| Delimiter | `LBRACKET` | `[` |
| Delimiter | `RBRACKET` | `]` |
| Punctuation | `COLON` | `:` |
| Punctuation | `COMMA` | `,` |
| Punctuation | `DOT` | `.` |
| Structure | `NEWLINE` | End of statement-ending line |
| Structure | `INDENT` | Increased indentation |
| Structure | `DEDENT` | Decreased indentation |
| Structure | `EOF` | End of source |

### 3.1 Reserved Keywords

The following words are reserved keywords:

| Keyword | Purpose |
| --- | --- |
| `if` | Begins a conditional statement |
| `else` | Defines an alternative conditional block |
| `for` | Begins a loop |
| `in` | Specifies the iterable in a for loop |

Each reserved keyword produces a `KEYWORD` token.

Reserved keywords cannot be used as variable names.

### 3.2 Built-in Functions

The following names represent built-in functions:

- `print`
- `int`
- `input`
- `range`

Built-in function names produce `IDENTIFIER` tokens rather
than `KEYWORD` tokens.

Their behavior is resolved after lexical analysis.

### 3.3 Variable and Method Names

Variable names such as `seed`, `result`, `i`, `a`, and `b`
produce `IDENTIFIER` tokens.

Method names such as `append` also produce `IDENTIFIER` tokens.

## 4. Example Programs and Token Streams

Tokens with values are represented using `TYPE(value)`.
Structural tokens are represented using `TYPE`.

### 4.1 Program 1: Hello World

Source:

```trx
print("Hello, World!")
```

Expected tokens:

```text
IDENTIFIER("print")
LPAREN("(")
STRING("Hello, World!")
RPAREN(")")
NEWLINE
EOF
```

The string token preserves the comma, space, and exclamation
mark. The surrounding quotation marks are not part of the
stored string value.

### 4.2 Program 2: Benchmark

Source:

```trx
seed = int(input())
result = seed

for i in range(1000000000):
    if result % 2 == 0:
        result = result * 3 + i
    else:
        result = result * 5 - i

print(result)
```

#### Reserved Keywords

- `for`
- `in`
- `if`
- `else`

#### Built-in Identifiers

- `int`
- `input`
- `range`
- `print`

#### Variable Identifiers

- `seed`
- `result`
- `i`

#### Operators

- `=` produces `ASSIGN`.
- `%` produces `MODULO`.
- `==` produces `EQ`.
- `*` produces `STAR`.
- `+` produces `PLUS`.
- `-` produces `MINUS`.

#### Delimiters and Punctuation

- `(` produces `LPAREN`.
- `)` produces `RPAREN`.
- `:` produces `COLON`.

All syntax used in this program is covered by the token
inventory in Section 3.

### 4.3 Program 3: Shared List

Source:

```trx
a = [1, 2, 3]
b = a
b.append(4)

print(a)
print(b)
```

#### Identifiers

- `a`
- `b`
- `append`
- `print`

#### Additional Delimiters and Punctuation

- `[` produces `LBRACKET`.
- `]` produces `RBRACKET`.
- `,` produces `COMMA`.
- `.` produces `DOT`.

This program contains no reserved keywords.

Whether assigning `a` to `b` creates a copy or a shared
reference is a runtime and memory management decision,
not a lexer decision.

## 5. Indentation Handling

### 5.1 Indentation Stack

The lexer maintains a stack containing established
indentation levels.

The stack initially contains:

```text
[0]
```

When indentation increases, the lexer pushes the new
indentation level and emits an `INDENT` token.

When indentation decreases, the lexer pops indentation
levels and emits one `DEDENT` token for each popped level.

When indentation remains unchanged, the lexer emits neither
an `INDENT` nor a `DEDENT` token.

### 5.2 Nested Indentation Example

Source:

```trx
if x:
    if y:
        print(y)
print(1)
```

Stack trace:

| Line | Stack | Indentation Tokens |
| --- | --- | --- |
| Initial state | `[0]` | None |
| `if x:` | `[0]` | None |
| `if y:` | `[0, 4]` | `INDENT` |
| `print(y)` | `[0, 4, 8]` | `INDENT` |
| `print(1)` | `[0]` | `DEDENT`, `DEDENT` |
| End of file | `[0]` | `EOF` |

Expected tokens:

```text
KEYWORD("if")
IDENTIFIER("x")
COLON(":")
NEWLINE
INDENT
KEYWORD("if")
IDENTIFIER("y")
COLON(":")
NEWLINE
INDENT
IDENTIFIER("print")
LPAREN("(")
IDENTIFIER("y")
RPAREN(")")
NEWLINE
DEDENT
DEDENT
IDENTIFIER("print")
LPAREN("(")
NUMBER(1)
RPAREN(")")
NEWLINE
EOF
```

### 5.3 Blank Lines

Source:

```trx
if x:
    print(x)

    print(1)
```

The blank line does not change the indentation stack and
does not produce any tokens.

### 5.4 Invalid Indentation

Source:

```trx
if x:
    if y:
        print(y)
      print(1)
```

The established indentation levels are `[0, 4, 8]`.

An indentation level of six spaces does not match any
established level.

The lexer must raise an indentation error.

### 5.5 End-of-File Handling

Source:

```trx
if x:
    if y:
        print(y)
```

At the end of the file, the indentation stack contains:

```text
[0, 4, 8]
```

The lexer must close both remaining indentation blocks.

The final tokens must be:

```text
NEWLINE
DEDENT
DEDENT
EOF
```

## 6. Error Handling

### 6.1 Indentation Error

An indentation error occurs when:

- A nonblank line uses tabs in its leading indentation.
- A line dedents to an indentation level that was never
  established.

### 6.2 Unterminated String Error

An unterminated string error occurs when a string begins
with a double quotation mark but reaches a physical newline
or the end of the file without a closing quotation mark.

Invalid source:

```trx
print("Hello, World!)
```

### 6.3 Unsupported String Syntax

Triple-quoted strings and multiline strings are not
supported in this version.

Invalid source:

```trx
print("""Hello, World!""")
```

The lexer must reject this syntax.

## 7. Lexer Acceptance Tests

The lexer implementation must satisfy the following tests:

- [ ] Empty source produces only `EOF`.
- [ ] Whitespace-only source produces only `EOF`.
- [ ] Identifiers are recognized correctly.
- [ ] Reserved keywords are recognized correctly.
- [ ] Built-in function names produce `IDENTIFIER` tokens.
- [ ] Method names produce `IDENTIFIER` tokens.
- [ ] Numeric literals are recognized correctly.
- [ ] String literals preserve their contents exactly.
- [ ] String values exclude surrounding quotation marks.
- [ ] Arithmetic operators are recognized correctly.
- [ ] Assignment operators are recognized correctly.
- [ ] Comparison operators are recognized correctly.
- [ ] Delimiters and punctuation are recognized correctly.
- [ ] Nonblank statement-ending lines produce `NEWLINE`.
- [ ] A final statement without a physical newline produces
      `NEWLINE`.
- [ ] Increased indentation produces `INDENT`.
- [ ] Decreased indentation produces `DEDENT`.
- [ ] Unchanged indentation produces neither indentation token.
- [ ] Blank lines do not affect the indentation stack.
- [ ] Whitespace-only lines do not affect the indentation stack.
- [ ] Multiple nested blocks can close simultaneously.
- [ ] EOF closes all remaining indentation blocks.
- [ ] Invalid dedentation raises an indentation error.
- [ ] Tabs in nonblank line indentation raise an indentation error.
- [ ] Unterminated strings raise an error.
- [ ] Triple-quoted strings are rejected.
- [ ] Every valid token stream ends with exactly one `EOF`.
- [ ] Program 1 produces the exact expected token stream.
- [ ] Program 2 can be tokenized successfully.
- [ ] Program 3 can be tokenized successfully.

## 8. Open Design Decisions

The following decisions remain unresolved and require future
specification revisions.

### 8.1 Lexical Design

- Identifier naming rules.
- Supported numeric literal formats.
- String escape sequences.
- Comment syntax.
- Multi-character operator matching.
- Multiline expressions.
- Fixed or variable indentation width.
- Additional reserved keywords.
- Token line and column information.
- Error diagnostic formatting.

### 8.2 Type System

- Static or dynamic typing.
- Compile-time type inference.
- Supported primitive types.
- Implicit and explicit type conversions.
- Integer overflow behavior.

### 8.3 Memory Management

- Ownership and borrowing.
- Garbage collection.
- Reference counting.
- List assignment and aliasing behavior.
- Object lifetime.

### 8.4 Runtime and Compilation

- Compilation target.
- Intermediate representation.
- Optimization strategy.
- Runtime architecture.
- Built-in function implementation.

## 9. Revision History

| Version | Changes |
| --- | --- |
| 0.1 | Initial lexer rules and proposed token inventory |
| 0.2 | Corrected string examples, defined reserved keywords, classified built-in identifiers, and documented the three example programs |