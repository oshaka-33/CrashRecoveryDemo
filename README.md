# Crash Recovery Demo

## Project Overview

Crash Recovery Demo is an Operating Systems project that demonstrates
how a system can recover data after an unexpected crash.

The project uses a simple file-based key-value storage system and
Write-Ahead Logging (WAL).

## Features

- SET: Store a key-value pair.
- GET: Retrieve a stored value.
- UPDATE: Change an existing value.
- DELETE: Remove a stored key.
- WAL: Record operations before applying them to storage.
- COMMIT: Mark a transaction as committed.
- Crash Simulation: Simulate committed and incomplete transactions.
- Recovery: Replay committed operations and ignore incomplete ones.

## Technologies

- C++
- MinGW GCC compiler
- Visual Studio Code
- File handling
- Operating Systems concepts

## Project Structure

- main.cpp: Main menu and program execution.
- storage.cpp / storage.h: Key-value storage operations.
- wal.cpp / wal.h: Write-Ahead Log implementation.
- recovery.cpp / recovery.h: Crash recovery implementation.
- data/: Stores storage and log files.
- tests/: Contains manual test cases.

## Compilation

Open the project folder in VS Code and run:

g++ -std=c++11 -Wall main.cpp storage.cpp wal.cpp recovery.cpp -o main.exe

## Execution

Run:

.\main.exe

## Recovery Process

1. An operation is recorded in the WAL.
2. A COMMIT record marks the transaction as committed.
3. The operation is applied to the storage file.
4. If the program crashes before applying a committed operation,
   recovery replays it when the program starts.
5. Operations without a COMMIT record are ignored.

## Limitations

This is an educational crash recovery simulation. It does not provide
the same disk durability guarantees as a production database system.