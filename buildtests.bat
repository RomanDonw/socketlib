@echo off

gcc test.c -o test.exe -L. -I. -lsocket
gcc test2.c dynamicbytearray.c -o test2.exe -L. -I. -lsocket