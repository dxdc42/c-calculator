# Calculator++ — Simple Win32 Calculator

A lightweight anime themed calculator written in C using the Win32 API.

## Tools Used
- GCC
- 

## Build Yourself
1. Clone the repository
2. Navigate to the directory
3. Run:

```sh
windres background.rc -o background.o
gcc calculator.c background.o -o calculator++.exe -lgdi32 -lmsimg32 -mwindows