all: compile run

compile:
	g++ -o lab2 LAB2_Toro_Camilo.cpp

run:
	./lab2

clean:
	rm lab2