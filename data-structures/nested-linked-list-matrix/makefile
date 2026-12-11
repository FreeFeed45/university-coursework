.PHONY: hepsi derle calistir temizle clean

hepsi: derle calistir

derle:
	@if not exist lib mkdir lib
	@if not exist bin mkdir bin
	g++ -I ./include/ -o ./lib/MainNode.o -c ./src/MainNode.cpp
	g++ -I ./include/ -o ./lib/MainDoublyLinkedList.o -c ./src/MainDoublyLinkedList.cpp
	g++ -I ./include/ -o ./lib/MatrixNode.o -c ./src/MatrixNode.cpp
	g++ -I ./include/ -o ./lib/MatrixDoublyLinkedList.o -c ./src/MatrixDoublyLinkedList.cpp
	g++ -I ./include/ -o ./lib/Menu.o -c ./src/Menu.cpp
	g++ -I ./include/ -o ./lib/main.o -c ./src/main.cpp
	g++ ./lib/MainNode.o ./lib/MainDoublyLinkedList.o ./lib/MatrixNode.o ./lib/MatrixDoublyLinkedList.o ./lib/Menu.o ./lib/main.o -o ./bin/program.exe

calistir:
	.\bin\program.exe

temizle:
	@if exist lib\*.o del /Q lib\*.o
	@if exist bin\*.exe del /Q bin\*.exe

clean: temizle