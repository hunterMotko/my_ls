# Welcome to My Ls
***

## Task

The task was to recreate the system command ls in C. The challenge lies in interacting directly with the filesystem using system calls, managing memory for unknown numbers of files, and implementing a sorting algorithm that can handle different data types like strings and custom structs.

## Description

I solved this by building a modular program that:

- Parses command-line flags like -a and -t.

- Uses opendir and readdir to retrieve directory contents.

- Stores file information in an array of f_info structs to handle dir/file names and st_mtim.

- todo : Use a generic Quick Sort algorithm with void pointers and function pointers. This allows the same sorting logic to handle both directory names (char **) and file metadata (f_info structs) by comparing timestamps or names.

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
 MY LS CAN YOU RUN  /MY LS AND   
  IT PRINTS THE CONTENT OF THE           
       CURRENT DIRECTORY?                



  MY LS CAN YOU RUN  /MY LS .   
  AND IT PRINTS THE CONTENT OF           
     THE CURRENT DIRECTORY?              



   MY LS CAN YOU RUN  /MY LS   
    /TMP/ AND IT PRINTS THE              
   CONTENT OF THE DIRECTORY?             



  MY LS CAN YOU RUN  /MY LS -A
  AND IT PRINTS THE CONTENT OF           
  THE CURRENT DIRECTORY WITH .           
             FILES?                      



 MY LS CAN YOU RUN  /MY LS DIR1  
 DIR2 AND IT PRINTS THE CONTENT          
    OF THE TWO DIRECTORIES?              



  MY LS CAN YOU RUN  /MY LS -T 
  AND IT PRINTS THE CONTENT OF  
 THE CURRENT DIRECTORY (SORTED           
           BY TIME)?                     



 MY LS CAN YOU RUN  /MY LS -TA
  AND IT PRINTS THE CONTENT OF           
  THE MARVEL DIRECTORY (SORTED           
    BY TIME) + HIDDEN FILES?             



  MY LS CAN YOU RUN  /MY LS -T 
  -A AND IT PRINTS THE CONTENT           
    OF THE MARVEL DIRECTORY              
  (SORTED BY TIME SEC + NSEC +           
   ALPHANUM ) + HIDDEN FILES?  
### The Core Team

Hunter Motko

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
