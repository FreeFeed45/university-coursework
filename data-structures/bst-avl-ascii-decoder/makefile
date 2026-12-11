.PHONY: all derle calistir temizle clean

all: derle calistir

derle:
	@if not exist lib mkdir lib
	@if not exist bin mkdir bin
	g++ -I ./include/ -o ./lib/AVLNode.o -c ./src/AVLNode.cpp
	g++ -I ./include/ -o ./lib/AVLTree.o -c ./src/AVLTree.cpp
	g++ -I ./include/ -o ./lib/BSTNode.o -c ./src/BSTNode.cpp
	g++ -I ./include/ -o ./lib/BSTTree.o -c ./src/BSTTree.cpp
	g++ -I ./include/ -o ./lib/CreationProcess.o -c ./src/CreationProcess.cpp
	g++ -I ./include/ -o ./lib/main.o -c ./src/main.cpp
	g++ ./lib/AVLNode.o ./lib/AVLTree.o ./lib/BSTNode.o ./lib/BSTTree.o ./lib/CreationProcess.o ./lib/main.o -o ./bin/program.exe

calistir:
	.\bin\program.exe

temizle:
	@if exist lib\*.o del /Q lib\*.o
	@if exist bin\*.exe del /Q bin\*.exe

clean: temizle