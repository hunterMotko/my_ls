# Welcome to My Ls
***

## Task

The task was to recreate the system command ls in C. The challenge lies in interacting directly with the filesystem using system calls, managing memory for unknown numbers of files, and implementing a sorting algorithm that can handle different data types like strings and custom structs.

## Description

I solved this by building a modular program that:

- Parses command-line flags like -a and -t.

- Uses opendir and readdir to retrieve directory contents.

- Stores file information in an array of f_info structs to handle dir/file names and st_mtim.

- Use a generic Quick Sort algorithm with void pointers and function pointers. This allows the same sorting logic to handle both directory names (char **) and file metadata (f_info structs) by comparing timestamps or names.

## Installation

To build project.
```bash
make build
```

To debug project.
```bash
make debug 
```

To clean executable.
```bash
make fclean 
```

## Usage

```bash
 ./my_ls || ./my_ls .
```
- It prints the content of the current directory

```bash
 ./my_ls /tmp
```
- It prints the content of the tmp directory

```bash
 ./my_ls -a
```
- It prints the content of the current directory including hidden files

```bash
 ./my_ls /tmp / 
```
- It prints the content of the tmp directory and root directory

```bash
 ./my_ls -ta
```
- It prints the content of the current directory including hidden files (SORTED BY TIME)

### The Core Team

Hunter Motko

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
