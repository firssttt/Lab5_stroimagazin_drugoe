all: app

app: main.o store.o
	gcc -o app main.o store.o

main.o: main.c store.h
	gcc -c main.c

store.o: store.c store.h
	gcc -c store.c

run: app
	./app

clean:
	rm -f main.o store.o app