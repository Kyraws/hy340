all: flex
	gcc -o scanner lex.yy.c
flex:
	flex scanner.l
clean:
	rm -f scanner lex.yy.c
tests:all
	@echo "Test for all symbols"
	./scanner tests/all.al
	@echo "Test for comments"
	./scanner tests/comments.al
	@echo "Test for a c like program"
	./scanner tests/main.al
	@echo "Test for strings"
	./scanner tests/string.al