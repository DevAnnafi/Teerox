# Velox

A compiled programming language that aims for Python-like syntax and native execution speed, with its compiler written in C++.

> **Status:** early development. The design below describes goals for version 1, not working features.

## Goals

- **Readable syntax:** indentation-based blocks, no semicolons or braces
- **No type declarations:** static types, inferred by the compiler
- **Native speed:** ahead-of-time compilation
- **No manual memory management:** reference counting

## Example

Planned syntax:

```python
print("Hello, World!")
```

## Version 1 design

| Area      | Decision                                       |
| --------- | ---------------------------------------------- |
| Execution | Ahead-of-time compilation                      |
| Types     | Static, inferred                               |
| Integers  | Signed 64-bit, wrapping on overflow            |
| Memory    | Reference counting (provisional)               |
| Lists     | Assignment shares a reference, it does not copy |

### Not in version 1

- Ownership and borrow checking
- Cyclic garbage collection
- Classes and inheritance
- Generics
- Dynamic typing
- Multithreading and async
- Exceptions
- Arbitrary-precision integers
- External package management
- Just-in-time compilation

## Roadmap

- [ ] Project builds and reads a source file
- [ ] Lexer
- [ ] Parser and syntax tree
- [ ] Type inference and checking
- [ ] Code generation
- [ ] Runtime: lists and reference counting
- [ ] Benchmarks against Python, C++ and Rust

## Project layout

```text
src/        compiler source
tests/      test programs and expected output
examples/   sample programs
docs/       language specification
```

## Building

Build instructions will be added once the build system is in place.