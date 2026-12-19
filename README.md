# Mini-Git

A tiny, beginner-friendly version of Git written in C for a Data Structures & Algorithms course. It runs in the terminal and keeps everything in memory.

## Features

- Stage and unstage files
- Commit snapshots with a message
- Undo the latest commit
- Create, list and switch branches
- View commit history
- Compare any two commits

## Data structures

| Concept | Data structure | How it works |
|---|---|---|
| Staging area | Queue (FIFO) as an array | `add` puts a file at the end, `commit` processes files from first to last (`unstage` can remove from any position) |
| Commit history | Stack (LIFO) linked by commit IDs | `commit` pushes a new commit, `undo` moves back to its parent |
| Branches | Array of structs | Each branch stores its name and the ID of its newest commit |

## Project structure

```
.
├── Makefile     # Build rules
├── minigit.h    # Structs, constants, function declarations
├── main.c       # Reads and dispatches commands
├── staging.c    # Staging area, init, status
├── commit.c     # Commit, undo, log, diff
└── branch.c     # Create, list, checkout branches
```

## Build and run

You need GCC and Make.

**Windows (MinGW)**

```bash
mingw32-make        # build
mingw32-make run    # build and run
mingw32-make clean  # delete the executable
```

**Linux / macOS**

```bash
make TARGET=minigit
./minigit
make clean TARGET=minigit
```

## Commands

| Command | Description |
|---|---|
| `init` | Create the repository on branch `main` (run this first) |
| `add <file> <content>` | Stage a file with the given text |
| `unstage <file>` | Remove a file from staging |
| `status` | Show the branch, HEAD and staged files |
| `commit -m <message>` | Save the staged files as a new commit |
| `undo` | Move the current branch back one commit |
| `branch <name>` | Create a branch from the current commit |
| `branches` | List branches (`*` marks the active one) |
| `checkout <name>` | Switch to a branch |
| `log` | Show the current branch's history |
| `diff <id1> <id2>` | Compare two commits |
| `help` | Show all commands |
| `exit` | Quit |

## Example

```text
minigit > init
Initialized repository on branch 'main'.
minigit > add notes.txt hello
Added 'notes.txt' to staging.
minigit > commit -m first commit
[main #1] first commit
minigit > add notes.txt hello world
Added 'notes.txt' to staging.
```

## Limitations

This is an educational project, not a replacement for Git.

- "Files" are names with text typed into the program. Nothing is read from or written to disk.
- All data is lost when the program exits.
- One staging area is shared by all branches.
- No merging.
- Up to 10 files per commit, 10 branches and 50 commits.
- Each input line must be under 99 characters.
