<h1 align="center">🐚 minishell</h1>

<p align="center">
  <img src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white">
  <img src="https://img.shields.io/badge/GNU_Readline-333333?style=for-the-badge&logo=gnu&logoColor=white">
  <img src="https://img.shields.io/badge/AST-parser-orange?style=for-the-badge">
  <img src="https://img.shields.io/badge/42_mark-125%2F100-success?style=for-the-badge">
</p>

<p align="center">
A small <b>bash-like shell</b> written in C: a real tokenizer, syntax checker, variable expansion, an <b>abstract syntax tree</b>, pipes, redirections, heredocs, <code>&amp;&amp;</code> / <code>||</code>, parentheses, wildcards and builtins.
</p>

---

## 📑 Table of contents

- [Overview](#-overview)
- [Features](#-features)
- [Architecture](#-architecture)
- [1. Tokenizer](#1-tokenizer)
- [2. Syntax check](#2-syntax-check)
- [3. Expansion](#3-expansion)
- [4. AST](#4-abstract-syntax-tree)
- [5. Execution](#5-execution)
- [Builtins](#-builtins)
- [Signals](#-signals)
- [Environment](#-environment)
- [Memory](#-memory-management)
- [Project structure](#-project-structure)
- [Getting started](#-getting-started)
- [What I learned](#-what-i-learned)

---

## 🔎 Overview

`minishell` reads a command line, understands it the way bash does, and runs it. It was validated at **125/100** (mandatory + bonus).

```console
MiniShell-$ export NAME=1337
MiniShell-$ echo "hello $NAME" | tr a-z A-Z > out.txt && cat out.txt
HELLO 1337
MiniShell-$ (ls *.c || echo "no C files") && echo $?
```

---

## ✨ Features

| Category | Supported |
|:--|:--|
| Prompt & history | `readline` prompt `MiniShell-$ `, history with ↑ / ↓ |
| Quotes | `'single'` (no expansion), `"double"` (expands `$`) |
| Variables | `$VAR`, `$?` (last exit status) |
| Pipes | `cmd1 \| cmd2 \| cmd3` |
| Redirections | `<` input, `>` output, `>>` append, `<<` heredoc |
| Logical operators *(bonus)* | `&&`, `\|\|` |
| Grouping *(bonus)* | `( … )` for priorities |
| Wildcards *(bonus)* | `*` in the current directory, also in redirections |
| Builtins | `echo -n`, `cd`, `pwd`, `export`, `unset`, `env`, `exit` |
| Errors | `syntax error near unexpected token`, `ambiguous redirect`, `numeric argument required`, `command not found` |
| Signals | `Ctrl-C`, `Ctrl-D`, `Ctrl-\` like bash |

---

## 🏗️ Architecture

```
 input line
     │  readline + add_history                      prompt.c / input.c
     ▼
 ┌──────────────┐   tokens   ┌──────────────┐  valid  ┌──────────────┐
 │  Tokenizer   │──────────▶│ Syntax check │───────▶│  Expansion   │
 └──────────────┘            └──────────────┘         └──────┬───────┘
                                                             │ words without quotes, $VAR replaced
                                                             ▼
                                                     ┌──────────────┐
                                                     │  Build AST   │
                                                     └──────┬───────┘
                                                            ▼
                    ┌───────────────────── execute_tree ──────────────────────┐
                    │  &&  /  ||  → run left, then right depending on status   │
                    │  |         → fork both sides, connect with pipe()        │
                    │  ( )       → run the grouped sub-tree as one unit         │
                    │  CMD       → redirections → builtin or fork + execve     │
                    └──────────────────────────────────────────────────────────┘
                                                            │
                                                            ▼
                                                    exit status → $?
```

---

### 1. Tokenizer

`parcing/tokenazation.c` scans the line character by character and produces a doubly linked list of tokens with a type:

`WORD`, `SINGLE_QUOTE`, `DOUBLE_QUOTE`, `VARIABLE`, `PIPE`, `REDIRECT_IN`, `REDIRECT_OUT`, `APPEND`, `HEREDOC`, `AND_IF`, `OR_IF`, `LEFT_PAREN`, `RIGHT_PAREN`.

Quotes are kept together so `echo "a | b"` is one word, not a pipe.

### 2. Syntax check

`parcing/syntax_error.c` rejects invalid lines **before** anything runs:

```console
MiniShell-$ ls | | wc
Minishell: syntax error near unexpected token `|'
MiniShell-$ echo "unclosed
Minishell: syntax error unexpected end of file
```

### 3. Expansion

`parcing/expanding.c`, `var_expand.c`, `expand_str.c`:

- `$VAR` → value from the environment list, `$?` → last exit status
- Nothing is expanded inside `'single quotes'`
- Quotes are removed after expansion (`remove_qoutes.c`)
- Special handling for `export` arguments so `export A="x y"` keeps one value
- A redirection that expands to zero or several words gives `ambiguous redirect`

### 4. Abstract syntax tree

`parcing/build_ast.c` and `build_ast_redirect.c` turn the tokens into a binary tree (`t_tree`). Operators with the lowest priority become the root:

```
  (ls *.c || echo none) && cat < in.txt | wc -l

                 &&
               /    \
           BLOCK     |
             |      / \
            ||    CMD  CMD
           /  \   cat   wc -l
         CMD  CMD  < in.txt
        ls *.c echo none
```

Each `CMD` node holds its arguments and a list of redirections (`t_redirect`).

### 5. Execution

`execution/execute_tree.c` walks the tree recursively:

| Node | Behaviour |
|:--|:--|
| `AND_IF` | run left; run right only if left returned 0 |
| `OR_IF` | run left; run right only if left failed |
| `PIPE` | `pipe()`, fork the left side with stdout → pipe, fork the right side with stdin ← pipe, wait both (`execute_pipe.c`) |
| `BLOCK` ( … ) | run the grouped sub-tree first, as one unit, so `( a \|\| b ) && c` keeps the right priority |
| `CMD` | apply redirections, expand wildcards, then run a builtin in the shell process, or find the binary in `PATH` and `fork` + `execve` (`external_command/`) |

**Heredocs** (`redirection/heredoc.c`) are read in a child process before execution, with their own signal handling, so `Ctrl-C` cancels only the heredoc.

---

## 🔧 Builtins

| Builtin | Behaviour |
|:--|:--|
| `echo [-n]` | Print arguments; `-n` (also `-nnn`) removes the newline |
| `cd [dir]` | Change directory, update `PWD` / `OLDPWD` |
| `pwd` | Print the current directory |
| `export [KEY[=VALUE]]` | Add or update variables; without arguments prints `declare -x …` sorted list |
| `unset KEY…` | Remove variables |
| `env` | Print exported variables |
| `exit [n]` | Exit with status `n`; `numeric argument required` for non-numbers |

---

## 📶 Signals

| Key | At the prompt | While a command runs |
|:--|:--|:--|
| `Ctrl-C` | New empty prompt | Interrupts the child |
| `Ctrl-D` | Exits the shell | — |
| `Ctrl-\` | Ignored | Quits the child and prints `Quit: 3` |

---

## 🌱 Environment

The environment is copied into a linked list (`t_env`). If minishell is started with an empty environment (`env -i ./minishell`), a minimal one is created with `PWD`, `SHLVL=1` and `OLDPWD`.

---

## 🧠 Memory management

Parsing allocations go through a **garbage collector** (`gc_malloc`, `gc_strdup`, `gc_substr`, `gc_split`…). Every pointer is stored in a list and `gc_free_all` frees everything after each command, so a long session does not leak.

---

## 📂 Project structure

```
minishell/
├── Makefile
├── minishell.h               # token types, structs (token, tree, redirect, env), prototypes
├── minishell.c / prompt.c / input.c   # main loop, readline, history
├── parcing/                  # tokenizer, syntax_error, expansion, quotes, AST, garbage collector
├── execution/
│   ├── execute_tree.c        # walks the AST
│   ├── execute_pipe.c        # pipes
│   ├── builtings/            # echo, cd, pwd, export, unset, env, exit
│   ├── external_command/     # PATH lookup, fork + execve
│   ├── redirection/          # <, >, >>, heredoc + heredoc signals
│   ├── willdcard/            # * expansion
│   ├── enverment/            # env list, minimal env
│   └── static_variable/      # shared state (exit status, heredoc fds…)
└── libft/                    # string helpers + gc versions
```

---

## 🚀 Getting started

Requires the `readline` library (`sudo apt install libreadline-dev` on Debian/Ubuntu).

```bash
git clone git@github.com:YoussefTalai/minishell.git
cd minishell
make
./minishell
```

Try it:

```console
MiniShell-$ cat << EOF | grep 42
> hello
> 42 network
> EOF
42 network
MiniShell-$ ls nothing || echo "failed with $?"
MiniShell-$ exit 42
```

---

## 💡 What I learned

- How a shell really works: lexing, parsing, expansion, execution
- Building and walking an abstract syntax tree
- Processes and file descriptors: `fork`, `execve`, `pipe`, `dup2`, `waitpid`
- Signal handling in parent, child and heredoc processes
- Matching bash behaviour on many edge cases

---

## 👤 Author

**Youssef Talai** — [`ytalai`](https://profile.intra.42.fr/users/ytalai) · 1337 Khouribga
