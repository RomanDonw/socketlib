@echo off

gcc -shared socket.c -o socket.dll -lWs2_32 -Wno-attributes