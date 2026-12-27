#Simple Win32 Calculator Programm


Build Yourself:
 - Clone Repository
 - Navigate to the directory
 - Paste folowing commands:
'''
windres background.rc -o background.o
gcc calculator.c background.o -o calculator.exe -lgdi32 -mwindows
'''
 - Open the Calculator.EXE Programm