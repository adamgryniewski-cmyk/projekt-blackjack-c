all:
	gcc main.c funkcje.c -o kasyno

run:
	./kasyno baza.txt

clean:
	rm -f kasyno