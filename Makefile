.PHONY: all
all: main.exe

main.exe: main.o rows.o input.o
	gcc main.o rows.o input.o -o main.exe
main.o: main.c rows.h input.h finish_codes.h
	gcc -c main.c -o main.o
rows.o: rows.c rows.h finish_codes.h
	gcc -c rows.c -o rows.o
input.o: input.c input.h rows.h finish_codes.h
	gcc -c input.c -o input.o
