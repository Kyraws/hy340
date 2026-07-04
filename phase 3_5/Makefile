all: bison flex symbol quad 
	gcc -g -o compiler parser.c scanner.c symbol.o quad.o 

debug: error flex
	gcc  -o compiler parser.c scanner.c

error:
	bison --yacc --defines --output=parser.c  -v -d parser.y 
symbol:
	gcc -g -c symbol.c
bison:
	bison --yacc --defines  --output=parser.c  parser.y 

flex: 
	flex --outfile=scanner.c scanner.l

quad:
	gcc -g -c quad.c -o quad.o


clean:
	rm -f compiler parser.c parser.h scanner.c parser.output *.o *.txt

	