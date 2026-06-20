all: main

main: main.o eco.o
	g++ -std=c++20 -Wall -Wextra -g -fsanitize=address -o main main.o eco.o

main.o: main.cpp
	g++ -std=c++20 -Wall -Wextra -g -fsanitize=address -c main.cpp

eco.o: eco.cpp
	g++ -std=c++20 -Wall -Wextra -g -fsanitize=address -c eco.cpp

clean:
	rm -f *.o main