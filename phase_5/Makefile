all: bison flex symbol quad tcode binary AVM
	gcc -g -o compiler parser.c scanner.c symbol.o quad.o tcode.o binary.o 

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

tcode:
	gcc -g -c tcode.c -o tcode.o

binary: 
	gcc -g -c tcode_to_bin.c -o binary.o 

AVM:
	gcc -g  -o avm AVM.c AVM_main.c  AVM_exec.c AVM_tables.c  AVM_lib.c AVM_tostring.c -lm

clean:
	rm -f compiler avm parser.c parser.h scanner.c parser.output *.o *.txt *.ab

	