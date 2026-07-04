%{
#include <stdio.h>
#include <stdlib.h>
#include "symbol.h"


extern int yylex();
extern SymTableEntry * SymError;
extern char * yytext;
extern int yylineno;
extern FILE * yyin;
extern FILE* file;
extern void purple();
extern void red();
extern void reset();
extern int is_library(const char * name);
void yyerror(const char *yaccerror);
void print(int scope, int line);
char * generate_unnamed_func();
// extern SymTableEntry ;

int max_scope=0;
int scope = 0;
int func_scope = 0;
int loop_scope=0;
int unnamedFunc=0;

%}
//Errors -1= exists   2= lib func


%union{
	int intVal;
	float realVal;
	char* stringVal;
	struct SymTableEntry * symVal;
}

//keywords
%token<stringVal>IF           
%token<stringVal>ELSE         
%token<stringVal>WHILE        
%token<stringVal>FOR          
%token<stringVal>FUNCTION    
%token<stringVal>RETURN       
%token<stringVal>BREAK        
%token<stringVal>CONTINUE     
%token<stringVal>AND          
%token<stringVal>NOT          
%token<stringVal>OR           
%token<stringVal>LOCAL        
%token<stringVal>TRUE         
%token<stringVal>FALSE        
%token<stringVal>NIL          

//operators
%token<stringVal>ASSIGN       
%token<stringVal>PLUS         
%token<stringVal>MINUS        
%token<stringVal>MULTIPLY     
%token<stringVal>DIVIDE       
%token<stringVal>MODULO       
%token<stringVal>EQUALS       
%token<stringVal>NOT_EQUALS   
%token<stringVal>PLUS_PLUS    
%token<stringVal>MINUS_MINUS  
%token<stringVal>GREATER_THAN 
%token<stringVal>GREATER_EQUAL 
%token<stringVal>LESS_THAN    
%token<stringVal>LESS_EQUAL   

%token <intVal> INTEGER      
%token <realVal> REAL      
%token<stringVal> ID  
%token <stringVal>STRING   

    
%token SPACE        
%token NEWLINE      

//panctuation
%token<stringVal>LEFT_BRACE    
%token<stringVal>RIGHT_BRACE  
%token<stringVal>LEFT_BRACKET 
%token<stringVal>RIGHT_BRACKET 
%token<stringVal>LEFT_PARENTHESIS 
%token<stringVal>RIGHT_PARENTHESIS 
%token<stringVal>SEMICOLON    
%token<stringVal>COMMA        
%token<stringVal>FULLSTOP     
%token<stringVal>COLON        
%token<stringVal>DOUBLE_FULLSTOP 
%token<stringVal>DOUBLE_COLON 
%token<stringVal>UMINUS

         
%token BLOCK_COMMENT
%token LINE_COMMENT

%token UNKNOWN      


%right ASSIGN
%left OR 
%left AND
%nonassoc EQUALS NOT_EQUALS
%nonassoc GREATER_THAN GREATER_EQUAL LESS_THAN LESS_EQUAL
%left PLUS MINUS
%left MULTIPLY DIVIDE MODULO
%right NOT PLUS_PLUS MINUS_MINUS UMINUS
%left FULLSTOP DOUBLE_FULLSTOP
%left LEFT_BRACKET RIGHT_BRACKET 
%left LEFT_PARENTHESIS RIGHT_PARENTHESIS 



%type <stringVal> stmt assignexpr 
%type <intVal> expr term
%type <stringVal> ifstmt whilestmt forstmt returnstmt block funcdef
%type <stringVal> primary 
%type <stringVal> call callsufix normcall methodcall
%type <stringVal> elist elist_expressions
%type <stringVal> objectdef objectdef_expressions
%type <stringVal> indexed  indexedelem
%type <stringVal> block_expressions
%type <stringVal> const number idlist 
%type <stringVal> member
%type <symVal> lvalue funcdef_expressions

%start program


%%
program: 		stmt program 
				|{}
				;
				

stmt: 			expr SEMICOLON				{  }
				|ifstmt						{  }
				|whilestmt					{  }
				|forstmt					{  }
				|returnstmt					{  }
				|BREAK SEMICOLON            {if(loop_scope <1) yyerror("You cannot BREAK while not in a loop") ; }
                |CONTINUE SEMICOLON         {if(loop_scope <1) yyerror("You cannot CONTINUE while not in a loop") ;  }
				|block						{ }
				|funcdef					{  }
				|SEMICOLON					{  }
				;
				

expr: 			assignexpr					{  }
				|expr PLUS expr				{ $$ = $1 + $3;		printf("expr + expr %d + %d = %d\n", $1, $3,$$); }
				|expr MINUS expr			{ $$ = $1 - $3;		printf("expr - expr %d - %d = %d\n", $1, $3,$$); }
				|expr MULTIPLY expr			{ $$ = $1 * $3;		printf("expr * expr %d * %d = %d\n", $1, $3,$$); }
				|expr DIVIDE expr			{ $$ = $1 / $3;		printf("expr / expr %d / %d = %d\n", $1, $3,$$); }
				|expr MODULO expr			{ $$ = $1 % $3;		printf("expr mod expr %d %% %d = %d\n", $1, $3,$$); }
				|expr GREATER_THAN expr		{ $$ = $1 > $3;		printf("expr > expr %d > %d = %d\n", $1, $3,$$); }
				|expr GREATER_EQUAL expr	{ $$ = $1 >= $3;	printf("expr >= expr %d >= %d = %d\n", $1, $3,$$); }
				|expr LESS_THAN expr		{ $$ = $1 < $3;		printf("expr < expr %d < %d = %d\n", $1, $3,$$); }
				|expr LESS_EQUAL expr		{ $$ = $1 <= $3;	printf("expr: expr <= expr %d <= %d = %d\n", $1, $3,$$); }
				|expr EQUALS expr			{ $$ = $1 == $3;	printf("expr: expr == expr %d == %d = %d\n", $1, $3,$$); }
				|expr NOT_EQUALS expr		{ $$ = $1 != $3;	printf("expr: expr != expr %d != %d = %d\n", $1, $3,$$); }
				|expr AND expr				{ $$ = $1 && $3;	printf("expr: expr && expr %d && %d = %d\n", $1, $3,$$); }
				|expr OR expr				{ $$ = $1 || $3;	printf("expr: expr || expr %d || %d = %d\n", $1, $3,$$); }
				|term			
				;


term:			 LEFT_PARENTHESIS expr RIGHT_PARENTHESIS		{ }
				|UMINUS expr									{  }
				|NOT expr										{  }
				|PLUS_PLUS lvalue								{if($2 != NULL){if( ($2->type == LIBFUNC) || ($2->type == USERFUNC) ) yyerror("Cannot use function as lvalue (++lvalue)");}}
				|lvalue PLUS_PLUS 								{if($1 != NULL){if( ($1->type == LIBFUNC) || ($1->type == USERFUNC) ) yyerror("Cannot use function as lvalue (lvalue++)");}}
				|MINUS_MINUS lvalue								{if($2 != NULL){if( ($2->type == LIBFUNC) || ($2->type == USERFUNC) ) yyerror("Cannot use function as lvalue (--lvalue)");} }
				|lvalue MINUS_MINUS								{if($1 != NULL){if( ($1->type == LIBFUNC) || ($1->type == USERFUNC) ) yyerror("Cannot use function as lvalue (lvalue--)");}}
				|primary										{  }
				;

assignexpr:		lvalue ASSIGN expr			{if($1 != NULL){if( ($1->type == LIBFUNC) || ($1->type == USERFUNC) ) yyerror("Cannot assign to a function \"=\" ");} }	
				;

primary:		lvalue					{  }
				|call					{  }
				|objectdef				{  }
				|LEFT_PARENTHESIS funcdef RIGHT_PARENTHESIS		{ }
				|const					{ }
				;

lvalue:			ID				{ 
									
									$$ = SymTable_lookup_all($1,func_scope,scope);
										if($$ == NULL)
										{
											
											SymTable_insert(yytext, scope, yylineno, LOCALVAR, 1);
											$$ = SymTable_lookup_all($1,func_scope,scope);
										}
										if($$ == SymError)
										{
											char error[100]; 
											sprintf(error,"Cannot access %s from this scope:", $1);
											yyerror(error);
										}
								}
				|LOCAL ID		{ 
									$$ = SymTable_lookup_current($2,scope);
									if($$ == NULL)
									{
										if(scope == 0)
										{
											SymTable_insert(yytext, scope, yylineno, GLOBAL, 1);
										}
										else
										{
											SymTable_insert(yytext, scope, yylineno, LOCALVAR, 1);
										}
										$$ = SymTable_lookup_current($2,scope);
									}
								}

				|DOUBLE_COLON ID	{
									$$ = SymTable_lookup_current($2,0);
									if($$ == NULL)
									{
										char error[100]; 
										sprintf(error,"No global variable ::%s exists", $2);
										yyerror(error);
									}
									}
				|member		{ }
				;

member:			lvalue FULLSTOP ID							{
																		SymTable_lookup_all($3,func_scope,scope); 
															}
				|lvalue LEFT_BRACKET expr RIGHT_BRACKET		{  }
				|call FULLSTOP ID							{
																 SymTable_lookup_all($3,func_scope,scope); 
															}
				|call LEFT_BRACKET expr RIGHT_BRACKET		{  }
				;


call:			call LEFT_PARENTHESIS elist RIGHT_PARENTHESIS	{  }
				|lvalue callsufix								{  }
				|LEFT_PARENTHESIS funcdef RIGHT_PARENTHESIS LEFT_PARENTHESIS elist RIGHT_PARENTHESIS		{  }
				;

callsufix:		normcall		{  }
				|methodcall		{  }
				;

normcall:		LEFT_PARENTHESIS elist RIGHT_PARENTHESIS		{}
				;

methodcall:		DOUBLE_FULLSTOP ID LEFT_PARENTHESIS elist RIGHT_PARENTHESIS		{ SymTable_lookup_all($2,func_scope,scope);  }
				;

//todo check this
elist:			expr elist_expressions				{ }
				|{}
				;
				

elist_expressions: COMMA expr elist_expressions			{ }
					| {}
					;


objectdef:		LEFT_BRACKET objectdef_expressions RIGHT_BRACKET		{  }
				;

objectdef_expressions: 	elist								{  }
						|indexed							{  }
						;
						


indexed:		indexedelem indexed				{  }
				|COMMA indexedelem indexed		{  }
				|{}
				;
				


indexedelem:		LEFT_BRACE expr COLON expr RIGHT_BRACE		{  }
					;

block:				LEFT_BRACE{scope++;if(max_scope<scope){max_scope=scope;}} block_expressions RIGHT_BRACE{SymTable_hide(scope);scope--;}
					;


block_expressions: 	stmt block_expressions			{  }
					|{}
					;

funcdef:			FUNCTION{} 
					funcdef_expressions { }
					LEFT_PARENTHESIS
					{	
						func_scope = ++scope;
						push(func_scope);
					}
					idlist 
					RIGHT_PARENTHESIS{scope--;} 
					block  {
						pop();	//Edw me stack prepei na to kanoume
						func_scope = top();
					}
					;

funcdef_expressions: 	ID	 { 
							$$=SymTable_lookup_current($1,scope);
								 if($$==NULL){
									SymTable_insert($1, scope, yylineno,USERFUNC, 1);
									$$=SymTable_lookup_current($1,scope);
								 }else{
									if(is_library($1)){
										char error[100]; 
										sprintf(error,"User function %s', collision with library function", $1);
										yyerror(error);
									}else{
										char error[100]; 
										sprintf(error,"Collision with function named %s", $1);
										yyerror(error);
									}
								 }
								}		
						| {	SymTable_insert(generate_unnamed_func(),scope,yylineno, USERFUNC,1);
							char func_name[100]; 
							sprintf(func_name, "$func%d",unnamedFunc -1);	
							$$ = SymTable_lookup_current(func_name,scope);
							}
						;

const:				number			{  }
					|STRING			{  }
					|TRUE			{  	}
					|FALSE			{  }
					|NIL			{  }
					;

number:				INTEGER			{  }
					|REAL			{  }
					;

idlist:				ID { 	
							if(SymTable_lookup_current($1,scope)==NULL){
								SymTable_insert($1, scope, yylineno,FORMAL, 1);
							}else{
								char error[100]; 
										sprintf(error,"%s formal is already defined", $1);
										yyerror(error);
							}

//Thimisoy na kaneis insert ta variables twn function
 } idlist
					|COMMA ID {
									
									if(SymTable_lookup_current($2,scope)==NULL){
										SymTable_insert($2, scope, yylineno,FORMAL, 1);
									}else{
										char error[100]; 
										sprintf(error,"%s formal is already defined", $1);
										yyerror(error);
									}}
					
					idlist			
					| {}
					;


ifstmt:				IF LEFT_PARENTHESIS expr RIGHT_PARENTHESIS stmt {  }ifstmt_expressions		
					;
					
ifstmt_expressions:	ELSE stmt		{ }
					| {}
					;

whilestmt:            WHILE LEFT_PARENTHESIS expr RIGHT_PARENTHESIS {loop_scope++;} stmt        {loop_scope--;  }
                    ;


forstmt:            FOR LEFT_PARENTHESIS elist  SEMICOLON expr SEMICOLON elist RIGHT_PARENTHESIS{loop_scope++;} stmt            {loop_scope--; printf("for (elist; expr; elist) stmt\n"); }
                    ;
returnstmt:          RETURN expr SEMICOLON    {if (scope == 0){yyerror("You cannot return outside of function scope");}}
                    |RETURN SEMICOLON        {if (scope == 0){yyerror("You cannot return outside of function scope");}}
                    ;
					
%%


char * generate_unnamed_func(){
	char * name = malloc(1000);
	sprintf(name,"$func%d",unnamedFunc);
	unnamedFunc++;
	return name;
}

void print(int scope, int line){
	printf("scope %d on line %d \n",scope, line);
}

int main(int argc,char *argv[])
{
    if(argc > 1){
        yyin = fopen(argv[1],"r");
        if(yyin == NULL){
            perror("Error Opening file");
            return -1;
        }
    }
SymTable* table = symboltable_new();
// ScopeNode_print();
// SymTable_hide(0);

yyparse();
// ScopeNode_print();
print_sym_table(table,max_scope);

fclose(yyin);
}

void yyerror (char const *s)
{
	red();
    printf("ERROR:");
    reset();
    printf("%s Line: %d\n",s,yylineno);
}