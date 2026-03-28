main.exe: main.o quaternion.o
	g++ main.o quaternion.o -o main.exe

main.o: main.cpp
	g++ main.cpp -c

quaternion.o: quaternion.cpp
	g++ quaternion.cpp -c