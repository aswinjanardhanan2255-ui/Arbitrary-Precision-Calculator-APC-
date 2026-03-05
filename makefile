apc.exe:main.o add.o sub.o mul.o div.o my_fun.o
	gcc -o apc.exe main.o add.o sub.o mul.o div.o my_fun.o

main.o :main.c apc.h
	gcc -c main.c

add.o  :add.c apc.h
	gcc -c add.c

sub.o  :sub.c apc.h
	gcc -c sub.c

mul.o  :mul.c apc.h
	gcc -c mul.c

div.o  :div.c apc.h
	gcc -c div.c

my_fun.o:my_fun.c apc.h
	gcc -c my_fun.c

clean   :
	rm *.exe *.o



