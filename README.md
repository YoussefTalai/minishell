# minishell

> A small bash-like shell in C — tokenizer, AST, pipes, redirections, expansions and builtins. 1337/42 project.

![42](https://img.shields.io/badge/1337-42%20Network-00babc?style=flat-square) ![Language](https://img.shields.io/badge/language-C-blue?style=flat-square) ![Mark](https://img.shields.io/badge/mark-125%2F100-success?style=flat-square)

## About

A small **Unix shell** inspired by bash. Input is tokenized, checked for syntax errors, expanded and turned into an **AST** that the executor runs.

## Features

- Tokenizer, syntax-error checks and AST building
- Single and double quotes, `$VAR` and `$?` expansion
- Pipes `|` and redirections `<`, `>`, `>>`, `<<` (heredoc)
- Builtins: `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- Signal handling (`Ctrl-C`, `Ctrl-D`, `Ctrl-\`)
- Garbage-collected allocations

## Build & run

```bash
make
./minishell
```

## Author

**Youssef Talai** — [`ytalai`](https://profile.intra.42.fr/users/ytalai) at 1337 Khouribga
