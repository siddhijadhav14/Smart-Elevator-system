all:
	gcc main.c -o main
	gcc request_generator.c -o request_generator
	gcc elevator.c -o elevator -lpthread

run: all
	./main

clean:
	rm -f main request_generator elevator elevator.log
	ipcrm -a
