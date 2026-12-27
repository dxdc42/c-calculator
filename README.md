simple c based cli claculator

build yourself:
windres background.rc -o background.o
gcc calculator.c background.o -o calculator.exe -lgdi32 -mwindows