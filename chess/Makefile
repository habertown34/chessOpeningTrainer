chess.exe: *.o
	g++ *.o -o chess.exe
coordinate.o: coordinate.cpp coordinate.h 
	g++ -c coordinate.cpp -o coordinate.o -std=c++20
main.o: main.cpp position.h move.h pieces.h
	g++ -c main.cpp -o main.o -std=c++20
move.o: move.cpp move.h piece.h coordinate.h
	g++ -c move.cpp -o move.o -std=c++20
piece.o: piece.cpp piece.h coordinate.h
	g++ -c piece.cpp -o piece.o -std=c++20
pieces.o: pieces.cpp pieces.h piece.h move.h
	g++ -c pieces.cpp -o pieces.o -std=c++20
position.o: position.cpp position.h coordinate.h pieces.h piece.h move.h coordinate.h
	g++ -c position.cpp -o position.o -std=c++20