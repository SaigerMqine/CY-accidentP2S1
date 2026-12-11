all: crashTech

fcommunes.o: fcommunes.c fcommunes.h
	gcc -c fcommunes.c -o fcommunes.o

AVL.o: AVL.c AVL.h
	gcc -c AVL.c -o AVL.o

Age.o: Age.c Age.h
	gcc -c Age.c -o Age.o

Annee.o: Annee.c Annee.h
	gcc -c Annee.c -o Annee.o

main.o: main.c Annee.h Age.h AVL.h fcommunes.h
	gcc -c main.c -o main.o

crashTech: main.o Annee.o Age.o AVL.o fcommunes.o
	gcc main.o Annee.o Age.o AVL.o fcommunes.o -o crashTech

clean:
	rm crashTech
	rm *.o
