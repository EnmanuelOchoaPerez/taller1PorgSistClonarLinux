programa: main.o usuario.o log.o 
	-gcc -o programa main.o usuario.o log.o

main.o: main.c usuario.h log.h
	gcc -c main.c

usuario.o: usuario.c usuario.h
	gcc -c usuario.c

log.o: log.c log.h
	-gcc -c log.c 

clean: 
	rm -f programa *.o




