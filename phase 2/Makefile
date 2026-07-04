all: bison flex symbol
	gcc -o compiler parser.c scanner.c symbol.o

debug: error flex
	gcc  -o compiler parser.c scanner.c

error:
	bison --yacc --defines --output=parser.c  -v -d parser.y 
symbol:
	gcc -c symbol.c
bison:
	bison --yacc --defines --output=parser.c  parser.y 

flex: 
	flex --outfile=scanner.c scanner.l

clean:
	rm -f compiler parser.c parser.h  parser.output *.o

	