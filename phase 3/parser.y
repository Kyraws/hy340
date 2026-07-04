%{
#include <stdio.h>
#include <stdlib.h>

#include "./lib/quad.h"

extern char * buffer;
int yylex(void);
extern SymTableEntry *SymError;
extern char *yytext;
extern int yylineno;
extern FILE* yyin;
extern FILE* file;
extern unsigned int currQuad;
extern expr *true_e;
extern expr *false_e;
extern expr *plusone_e;

extern char expression_type_name[12][20];
void yyerror(const char *yaccerror);
void print(int scope, int line);
char *generate_unnamed_func();
// extern SymTableEntry ;
expr *int_i;
int max_scope = 0;
int scope = 0;
int func_scope = 0;
int loop_scope = 0;
int unnamedFunc = 0;
SymTableEntry * temp_symbol;
expr *ti;
expr *t;



%}
%union
{
	int intVal;
	double realVal;
	char * stringVal;
	struct SymTableEntry *symVal;
	struct Expr *expressionVal;
	struct stmt_t *stmtVal;
	struct call *callVal;
}

//keywords
%token		<intVal>		IF           
%token		<stringVal>		ELSE         
%token		<stringVal>		WHILE        
%token		<stringVal>		FOR          
%token		<stringVal>		FUNCTION    
%token		<stringVal>		RETURN       
%token		<stmtVal>		BREAK        
%token		<stmtVal>		CONTINUE     
%token		<intVal>		AND    OR     
%token		<stringVal>		NOT                     
%token		<stringVal>		LOCAL              
%token		<stringVal>		NIL          

//operators
%token		<stringVal>		ASSIGN       
%token		<stringVal>		PLUS         
%token		<stringVal>		MINUS        
%token		<stringVal>		MULTIPLY     
%token		<stringVal>		DIVIDE       
%token		<stringVal>		MODULO       
%token		<stringVal>		EQUALS       
%token		<stringVal>		NOT_EQUALS   
%token		<stringVal>		PLUS_PLUS    
%token		<stringVal>		MINUS_MINUS  
%token		<stringVal>		GREATER_THAN 
%token		<stringVal>		GREATER_EQUAL 
%token		<stringVal>		LESS_THAN    
%token		<stringVal>		LESS_EQUAL   

%token		<intVal> 		INTEGER      
%token		<realVal> 		REAL      
%token		<stringVal> 	ID  
%token		<stringVal>		STRING   
%token		<stringVal>		TRUE         
%token		<stringVal>		FALSE  
      

    


//punctuation
%token		<stringVal>		LEFT_BRACE   
%token		<stringVal>		RIGHT_BRACE  
%token		<stringVal>		LEFT_BRACKET 
%token		<stringVal>		RIGHT_BRACKET 
%token		<stringVal>		LEFT_PARENTHESIS 
%token		<stringVal>		RIGHT_PARENTHESIS 
%token		<stringVal>		SEMICOLON    
%token		<stringVal>		COMMA        
%token		<stringVal>		FULLSTOP     
%token		<stringVal>		COLON        
%token		<stringVal>		DOUBLE_FULLSTOP 
%token		<stringVal>		DOUBLE_COLON 
         



%right ASSIGN
%left OR AND
%nonassoc EQUALS NOT_EQUALS
%nonassoc GREATER_THAN GREATER_EQUAL LESS_THAN LESS_EQUAL
%left PLUS MINUS
%left MULTIPLY DIVIDE MODULO
%right NOT PLUS_PLUS MINUS_MINUS UMINUS
%left FULLSTOP DOUBLE_FULLSTOP
%left LEFT_BRACKET RIGHT_BRACKET 
%left LEFT_PARENTHESIS RIGHT_PARENTHESIS 



%type 		<stmtVal>		stmt stmts breakstmt continuestmt stmtlist whilestmt block ifstmt 
%type 		<callVal>	   normcall methodcall callsufix

%type 		<intVal>  	func_prefix  else ifprefix whilestart	whilesecond   forstmt N M returnstmt
 
%type 		<expressionVal>	expr lvalue funcdef_expressions member objectdef objectdef_expressions term const forprefix
%type 		<expressionVal>  	funcdef primary  indexed  indexedelem elist elist_expressions	assignexpr call 

%start program


%%
program: 		stmtlist
				;

stmtlist:       stmts  {$$ = $1;}
                |{
                    $$ = malloc(sizeof(stmt_t));
					$$->breakList = 0;
					$$->continueList = 0;
					$$->returnList = 0;
				}
                ;

stmts:           stmt {if(!$1) 
						{
							$1 = malloc(sizeof(stmt_t));
							$1->breakList = 0;
							$1->continueList = 0;
							$1->returnList = 0;
						}
                        $$ = $1;
                        resettemp();
                        }
                |stmts{resettemp();} stmt{
                                if(!$$) 
								{
									$$ = malloc(sizeof(stmt_t));
									$$->breakList = 0;
									$$->continueList = 0;
									$$->returnList = 0;
								}
                                if(!$1) 
								{
									$1 = malloc(sizeof(stmt_t));
									$1->breakList = 0;
									$1->continueList = 0;
									$1->returnList = 0;
								}
                                if(!$3) 
								{
									$3 = malloc(sizeof(stmt_t));
									$3->breakList = 0;
									$3->continueList = 0;
									$3->returnList = 0;
								};
								if(!$1->returnList)
									$1->returnList = 0;
								if(!$3->returnList)
									$3->returnList = 0;
                                if($$){
                                    $$->breakList = mergelist($1->breakList, $3->breakList);
                                    $$->continueList = mergelist($1->continueList, $3->continueList);
									$$->returnList = mergelist($1->returnList, $3->returnList);
                                }
                            }
                ;
				

stmt:            expr SEMICOLON                	{ 				
													if($expr->type == const_bool_e)	
														{
															patch_list($expr->truelist, next_quad_label());
    														patch_list($expr->falselist, next_quad_label() + 2);
															emit(assign, $expr, true_e, NULL, 0,yylineno);
															emit(jump, NULL, NULL, NULL, next_quad_label() + 2,yylineno);
															emit(assign, $expr, false_e, NULL, 0,yylineno);
														}
													$$ = malloc(sizeof(stmt_t));
													$$->breakList = 0;
													$$->continueList = 0;
													$$->returnList = 0;  
													resettemp();  } //Reset ta temps meta apo kathe expression
                |ifstmt                        	{$$ = malloc(sizeof(stmt_t)); resettemp();}
                |whilestmt                    	{$$ = malloc(sizeof(stmt_t)); resettemp();}
                |forstmt                    	{ resettemp();}
                |returnstmt                    	{
													$$ = malloc(sizeof(stmt_t));
													$$->breakList = 0;
													$$->continueList = 0;
													$$->returnList = 0;  
													$$->returnList = new_list($1);
													resettemp();
												}
                |breakstmt           			{ resettemp();
												  $$ = $1;
												}
                |continuestmt					{ resettemp();
												  $$ = $1;
												}
                |block                        	{$$ = $1;resettemp();}
				|funcdef                    	{ 	$$ = malloc(sizeof(stmt_t));
													$$->breakList = 0;
													$$->continueList = 0;
													$$->returnList = 0;  
													resettemp();
													}
                |SEMICOLON                    	{ $$ = malloc(sizeof(stmt_t));
													$$->breakList = 0;
													$$->continueList = 0;
													$$->returnList = 0;  
													 resettemp();
													 }
                ;

	
					

expr: 			assignexpr					{ 
												$$ = $1;
											}
				|expr PLUS expr				{					
																
											 if(check_expression($1,$3,add))
												{
													if(check_if_temp($1)){
														$$ = $1;
														$$->type = arith_expr_e;
													}else if(check_if_temp($3)){
														$$ = $3;
														$$->type = arith_expr_e;
													}else{
														$$ = create_new_expression(arith_expr_e,newtemp(scope,yylineno),NULL,0,NULL,2);
													}
													emit(add,$$,$1,$3,0,yylineno);
												}
											}
				|expr MINUS expr			{ 
													if(check_expression($1,$3,sub))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = arith_expr_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = arith_expr_e;
															}else{
																$$ = create_new_expression(arith_expr_e,newtemp(scope,yylineno),NULL,0,NULL,2);
															}
															emit(sub,$$,$1,$3,0,yylineno);
														}
													}
				|expr MULTIPLY expr			{ 
													if(check_expression($1,$3,mul))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = arith_expr_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = arith_expr_e;
															}else{
																$$ = create_new_expression(arith_expr_e,newtemp(scope,yylineno),NULL,0,NULL,2);
															}
															emit(mul,$$,$1,$3,0,yylineno);
														}
													
											}
				|expr DIVIDE expr			{ 
													if(check_expression($1,$3,div_alpha))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = arith_expr_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = arith_expr_e;
															}else{
																$$ = create_new_expression(arith_expr_e,newtemp(scope,yylineno),NULL,0,NULL,2);
															}
															emit(div_alpha,$$,$1,$3,0,yylineno);
														}
											}
				|expr MODULO expr			{ 
													if(check_expression($1,$3,mod))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = arith_expr_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = arith_expr_e;
															}else{
																$$ = create_new_expression(arith_expr_e,newtemp(scope,yylineno),NULL,0,NULL,2);
															}
															emit(mod,$$,$1,$3,0,yylineno);
														}
											}
				|expr GREATER_THAN expr		{ 
													if(check_expression($1,$3,if_greater))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = const_bool_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = const_bool_e;
															}else{
																$$ = create_new_expression(const_bool_e,NULL,NULL,0,NULL,2);
															}
															$$->truelist = new_list(next_quad_label());
															$$->falselist = new_list(next_quad_label() + 1);
															emit(if_greater,NULL,$1,$3,0,yylineno);
															emit(jump, NULL, NULL, NULL, 0, yylineno);
														}
											}
				|expr GREATER_EQUAL expr	{ 
													if(check_expression($1,$3,if_greatereq))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = const_bool_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = const_bool_e;
															}else{
																$$ = create_new_expression(const_bool_e,NULL,NULL,0,NULL,2);
															}
															$$->truelist = new_list(next_quad_label());
															$$->falselist = new_list(next_quad_label() + 1);
															emit(if_greatereq,NULL,$1,$3,0,yylineno);
															emit(jump, NULL, NULL, NULL, 0, yylineno);
															
															
														}
											}
				|expr LESS_THAN expr		{ 
													if(check_expression($1,$3,if_less))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = const_bool_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = const_bool_e;
															}else{
																$$ = create_new_expression(const_bool_e,NULL,NULL,0,NULL,2);
															}
															$$->truelist = new_list(next_quad_label());
															$$->falselist = new_list(next_quad_label() + 1);
															emit(if_less,NULL,$1,$3,0,yylineno);
															emit(jump, NULL, NULL, NULL, 0, yylineno);
														}
											}
				|expr LESS_EQUAL expr		{ 
													if(check_expression($1,$3,if_lesseq))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = const_bool_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = const_bool_e;
															}else{
																$$ = create_new_expression(const_bool_e,NULL,NULL,0,NULL,2);
															}
															$$->truelist = new_list(next_quad_label());
															$$->falselist = new_list(next_quad_label() + 1);
															emit(if_lesseq,NULL,$1,$3,0,yylineno);
															emit(jump, NULL, NULL, NULL,0, yylineno);
															
															
															
														}
											}
				|expr EQUALS 
				expr			{		
													if(check_expression($1,$3,if_eq))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = const_bool_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = const_bool_e;
															}else{
																$$ = create_new_expression(const_bool_e,NULL,NULL,0,NULL,2);
															}
															$$->truelist = new_list(next_quad_label());
															$$->falselist = new_list(next_quad_label() + 1);
															emit(if_eq,NULL,$1,$3,0,yylineno);
															emit(jump, NULL, NULL, NULL,0, yylineno);
															
															
														}
											}
				|expr NOT_EQUALS expr		{
													if(check_expression($1,$3,if_noteq))
														{
															 if(check_if_temp($1)){
																$$ = $1;
																$$->type = const_bool_e;
															}else if(check_if_temp($3)){
																$$ = $3;
																$$->type = const_bool_e;
															}else{
																$$ = create_new_expression(const_bool_e,NULL,NULL,0,NULL,2);
															}
															$$->truelist = new_list(next_quad_label());
															$$->falselist = new_list(next_quad_label() + 1);
															emit(if_noteq,NULL,$1,$3,0,yylineno);
															emit(jump, NULL, NULL, NULL,0, yylineno);
															
														}
											}	
				| expr 	AND					{if($1->type != const_bool_e)
												{
													$1->type = const_bool_e;
													$1->truelist = new_list(next_quad_label());
													$1->falselist = new_list(next_quad_label() + 1 );;
													emit(if_eq,NULL,$1,true_e,0,yylineno);
													emit(jump, NULL, NULL, NULL,0, yylineno);
												}
											}
				 M   expr			{
											if($5->type != const_bool_e)
											{
												$5->type = const_bool_e;
												$5->truelist = new_list(next_quad_label());
												$5->falselist = new_list(next_quad_label() + 1 );;
												emit(if_eq,NULL,$5,true_e,0,yylineno);
												emit(jump, NULL, NULL, NULL,0, yylineno);
											}
											patch_list($1->truelist,$M );//spas

											$$ = create_new_expression(const_bool_e,NULL,NULL,0,NULL,2);
											$$->truelist = $5->truelist;
											$$->falselist = mergelist($1->falselist, $5->falselist);
										}
				|expr	OR				{
											if($1->type != const_bool_e)
											{
												$1->type = const_bool_e;
												$1->truelist = new_list(next_quad_label());
												$1->falselist = new_list(next_quad_label() + 1 );;
												emit(if_eq,NULL,$1,true_e,0,yylineno);
												emit(jump, NULL, NULL, NULL,0, yylineno);
											}
											
										}
				  M expr				{ 
											if($5->type != const_bool_e)
											{
												$5->type = const_bool_e;
												$5->truelist = new_list(next_quad_label());
												$5->falselist = new_list(next_quad_label() + 1 );;
												emit(if_eq,NULL,$5,true_e,0,yylineno);
												emit(jump, NULL, NULL, NULL,0, yylineno);
											}
											patch_list($1->falselist,$M);

											$$ = create_new_expression(const_bool_e,NULL,NULL,0,NULL,2);
											$$->falselist = $5->falselist;
											$$->truelist = mergelist($1->truelist, $5->truelist);

											}	
				|term		
											{
												$$ = $1;
											 	
											}
				;


term:			LEFT_PARENTHESIS expr RIGHT_PARENTHESIS		{
																 $$ = $2;
																 
															}
				|MINUS expr 	%prec UMINUS							{ 
																	if(check_expression($2,NULL,uminus)){
																	if(check_if_temp($2)){
																		$$ = $2;
																		$$->type = arith_expr_e;
																	}else{
																		$$ = create_new_expression(arith_expr_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
																	}
																	emit(uminus, $$, $2, NULL, 0, yylineno);
																}else{
																	yyerror("Non arithmetic expression to uminus operation");
																	$$ = create_new_expression(arith_expr_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
																}
				}
				|NOT expr									{ 
					 
																if($2->type != const_bool_e)
																{
																	$2->type = const_bool_e;
																	$2->truelist = new_list(next_quad_label());
																	$2->falselist = new_list(next_quad_label() + 1 );;
																	emit(if_eq,NULL,$2,true_e,0,yylineno);
																	emit(jump, NULL, NULL, NULL,0, yylineno);
																}else if($2->type == const_bool_e)
																{
																	emit(assign, $2, true_e, NULL, 0,yylineno);
																	emit(jump, NULL, NULL, NULL, next_quad_label() + 2,yylineno);
																	emit(assign, $2, false_e, NULL, 0,yylineno);
																}
																$$ = $2;
																int templist = $$->truelist;
																$$->truelist = $$->falselist;
																$$->falselist = templist;

															}
				|PLUS_PLUS lvalue								
							{
								if($lvalue != NULL)
									if(($lvalue->symbol->type == LIBFUNC) 
									|| ($lvalue->symbol->type == USERFUNC)) 
										yyerror("Cannot use function as lvalue (++lvalue)");
								else
								{
									if($lvalue->type==tableitem_e){
										$$ = create_new_expression(tableitem_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
                               			emit(tablegetelem, $$, $lvalue, $lvalue->index, 0, yylineno);
                               			emit(add, $$, $$, plusone_e, 0, yylineno);
                               			emit(tablesetelem, $lvalue, $lvalue->index, $$, 0, yylineno);
                               			ti = NULL;
									}else{
									emit(add,$lvalue,$lvalue,plusone_e,0,yylineno);
									$$ = create_new_expression(arith_expr_e,newtemp(scope,yylineno),NULL,0,NULL,2);
									emit(assign,$$,$lvalue,NULL,0,yylineno);
									}
								}
							}
				|lvalue PLUS_PLUS 								
							{
								if($lvalue != NULL)
									if(($lvalue->symbol->type == LIBFUNC)|| ($lvalue->symbol->type == USERFUNC)) 
										yyerror("Cannot use function as lvalue (lvalue++)");
								else
								{
									if($lvalue->type==tableitem_e){
										$$ = create_new_expression(tableitem_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
										ti= create_new_expression(tableitem_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
                               			emit(tablegetelem, ti, $lvalue, $lvalue->index, 0, yylineno);
										emit(assign, $$, ti, NULL, 0, yylineno);
                               			emit(add, ti,ti, plusone_e, 0, yylineno);
                               			emit(tablesetelem, $lvalue, $lvalue->index, ti, 0, yylineno);
                               			ti = NULL;
									}else{
									$$ = create_new_expression(arith_expr_e,newtemp(scope,yylineno),NULL,0,NULL,2);
									emit(assign,$$,$lvalue,NULL,0,yylineno);
									emit(add,$lvalue,$lvalue,plusone_e,0,yylineno);
									}
								}
							}
				|MINUS_MINUS lvalue								
							{
								if($lvalue != NULL)
									if(($lvalue->symbol->type == LIBFUNC) 
									|| ($lvalue->symbol->type == USERFUNC)) 
										yyerror("Cannot use function as lvalue (--lvalue)");
								else
								{
									if($lvalue->type==tableitem_e){
										$$ = create_new_expression(tableitem_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
                               			emit(tablegetelem, $$, $lvalue, $lvalue->index, 0, yylineno);
                               			emit(sub, $$, $$, plusone_e, 0, yylineno);
                               			emit(tablesetelem, $lvalue, $lvalue->index, $$, 0, yylineno);
                               			ti = NULL;
									}else{
									emit(sub,$lvalue,$lvalue,plusone_e,0,yylineno);
									$$ = create_new_expression(arith_expr_e,newtemp(scope,yylineno),NULL,0,NULL,2);
									emit(assign,$$,$lvalue,NULL,0,yylineno);
								}}
							}
				|lvalue MINUS_MINUS								
							{
								if($lvalue != NULL)
									if(($lvalue->symbol->type == LIBFUNC) 
									|| ($lvalue->symbol->type == USERFUNC)) 
										yyerror("Cannot use function as lvalue (lvalue--)");
								else
								{
									if($lvalue->type==tableitem_e){
										$$ = create_new_expression(tableitem_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
										ti= create_new_expression(tableitem_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
                               			emit(tablegetelem, ti, $lvalue, $lvalue->index, 0, yylineno);
										emit(assign, $$, ti, NULL, 0, yylineno);
                               			emit(sub, ti,ti, plusone_e, 0, yylineno);
                               			emit(tablesetelem, $lvalue, $lvalue->index, ti, 0, yylineno);
                               			ti = NULL;
									}else{
									$$ = create_new_expression(arith_expr_e,newtemp(scope,yylineno),NULL,0,NULL,2);
									emit(assign,$$,$lvalue,NULL,0,yylineno);
									emit(sub,$lvalue,$lvalue,plusone_e,0,yylineno);
									}
									
								}
							}
				|primary	{ $$ = $primary; }
				;

assignexpr:		lvalue ASSIGN expr			
					{
						if($lvalue != NULL)
							if(($lvalue->symbol->type == LIBFUNC) 
							|| ($lvalue->symbol->type == USERFUNC)) 
								yyerror("Cannot assign to a function \"=\" ");
							else
							{
								if($lvalue->type==tableitem_e){
									emit(tablesetelem, $lvalue, $lvalue->index, $expr, 0, yylineno);
                                	$$ = create_new_expression(tableitem_e,newtemp(scope,yylineno), NULL, 0, NULL, 2);
                                	emit(tablegetelem, $$, $lvalue, $lvalue->index, 0, yylineno);
								}
								else
								{$$ = $expr;
									if($expr->type == const_bool_e )
									{
										
										// $$->type
										$$ = create_new_expression(var_e,newtemp(scope,yylineno),NULL,0,NULL,2);
										patch_list($expr->truelist, next_quad_label());
										patch_list($expr->falselist, next_quad_label() + 2);
										emit(assign, $$, true_e ,NULL, 0, yylineno);
										emit(jump, NULL, NULL,NULL,next_quad_label()+2, yylineno);
										emit(assign, $$, false_e ,NULL, 0, yylineno);
									}
										emit(assign, $lvalue, $expr ,NULL, 0, yylineno);
										$$ = create_new_expression(var_e,newtemp(scope,yylineno),NULL,0,NULL,2);
										emit(assign, $$, $lvalue, NULL, 0, yylineno);
								}

								
								

							}
							
					}
				;

primary:		lvalue											{ 
																	if($1 != NULL){
																		if($1->type == tableitem_e){
																			$$ = create_new_expression(tableitem_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
																			emit(tablegetelem, $$, $1, $1->index, 0, yylineno);
																		}else{
																			$$ = $1;
																		}
																	}else{
																		$$ = NULL;
																	}
																}
				|call											{$$ = $1;}
				|objectdef										{$$ = $1; }
				|LEFT_PARENTHESIS funcdef RIGHT_PARENTHESIS		{$$=create_new_expression(programfunc_e,newtemp(scope,yylineno), NULL, 0, NULL, 2);
																	$$->symbol = $funcdef->symbol;
																}
				|const											{$$ = $1;}
				;

lvalue:			ID					{ 
										
										temp_symbol = SymTable_lookup_all_scopes($1, func_scope, scope);									
										if(temp_symbol == NULL)
											{
												SymTable_insert(yytext, scope, yylineno, LOCALVAR, 1);
												temp_symbol = SymTable_lookup($1, scope);									
											}
											if(temp_symbol == SymError)
											{
												char error[100]; 
												sprintf(error,"Cannot access %s from this scope:", $1);
												yyerror(error);
											}		
											 $$ = create_new_expression(get_e_type(temp_symbol->type), temp_symbol, NULL, 0, NULL, 2);
									}
				|LOCAL ID			{ 	
										temp_symbol = SymTable_lookup($2, scope);
										if(temp_symbol == NULL)
										{
											if(scope == 0)
												SymTable_insert(yytext, scope, yylineno, GLOBAL, 1);
											else
												SymTable_insert(yytext, scope, yylineno, LOCALVAR, 1);

											temp_symbol = SymTable_lookup($2, scope);
										}
										$$ = create_new_expression(get_e_type(temp_symbol->type), temp_symbol, NULL, 0, NULL, 2);
									}

				|DOUBLE_COLON ID	{ 
										temp_symbol = SymTable_lookup($2, 0);
										
										if(temp_symbol == NULL)
										{
											char error[1000];
											sprintf(error,"No global variable ::%s exists", $2);											
											yyerror(error);
										}
										else
										$$ = create_new_expression(get_e_type(temp_symbol->type), temp_symbol, NULL, 0, NULL, 2);
									}
				|member		{ $$ = $1; }
				;

member:			lvalue FULLSTOP ID							{
															ti = create_new_expression(const_string_e, NULL, NULL,0, $3, 2);
                    										if($1 != NULL){
                    										    if($1->type == tableitem_e){
                    										        $$ = create_new_expression(tableitem_e, newtemp(scope,yylineno), ti,0, NULL, 2);
                    										        emit(tablegetelem, $$, $1, $1->index, 0, yylineno);
                    										    }else{
                    										        $1->index = ti;
                    										        $1->type = tableitem_e;
                    										        $$ = $1;
                    										    }
                    										}else{
                    										    $$ = NULL;
                    										}
                    										ti = NULL;
															}
				|lvalue LEFT_BRACKET expr RIGHT_BRACKET		{  
                											   if($1 != NULL){
                    										    if($1->type == tableitem_e){
                    										        $$ = create_new_expression(tableitem_e,newtemp(scope,yylineno), $3, 0, NULL, 2);
                    										        emit(tablegetelem, $$, $1, $1->index, 0, yylineno);
                    										    }else{
                    										        $1->index = $3;
                    										        $1->type = tableitem_e;
                    										        $$ = $1;
                    										    }
                    										}else{
                    										    $$ = NULL;
                    										}
															}
				|call FULLSTOP ID							{ 
					 										ti = create_new_expression(const_string_e, NULL, NULL, 0, $3, 2);
                   											 if($1 != NULL){
                   											     $1->index = ti;
                   											     $1->type = tableitem_e;
                   											 }
                   											 $$ = $1;
                   											 ti = NULL;
															   }
				|call LEFT_BRACKET expr RIGHT_BRACKET		{
															if($1 != NULL){
                    										    $1->index = $3;
                    										    $1->type = tableitem_e;
                    										    $$ = $1;
                    										}else{
                    										    $$ = NULL;
                    										}
				}
				;


call:			call LEFT_PARENTHESIS elist RIGHT_PARENTHESIS{
				expr * func;
    			if($1->type == tableitem_e){
					func = create_new_expression(tableitem_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
					emit(tablegetelem, func, $1,$1->index, 0, yylineno);
				}else{
					func = $1;
				}
    			expr *reversed_elist;
				expr *temporary;
				temporary=$elist;
				reversed_elist=NULL;
				while(temporary != reversed_elist){
    			    while(temporary->next != reversed_elist){ 
						temporary = temporary->next;
						}
    			    emit(param,NULL,temporary,NULL,0,yylineno);
    			    reversed_elist = temporary;
    			    temporary = $elist;
    			}
    			emit(call,func, NULL, NULL,0,yylineno);		
				expr* result = create_new_expression(var_e,newtemp(scope,yylineno), NULL, 0, NULL, 2);
				emit(getretval,result, NULL, NULL,0,yylineno);	
                																		}
				|lvalue callsufix																		{
					expr * func;
					if($1->type == tableitem_e){
					func = create_new_expression(tableitem_e, newtemp(scope,yylineno), NULL, 0, NULL, 2);
					emit(tablegetelem, func, $1,$1->index, 0, yylineno);
					}else{
						func=$1;
					}
					if($2->method){
						expr *t=$lvalue;
						if(t->type == tableitem_e){
                    	    $$ = create_new_expression(tableitem_e, newtemp(scope,yylineno),t,0, NULL, 2);
                    	    emit(tablegetelem, $1, t, t->index, 0, yylineno);
                    	}else{
                            t->symbol=$lvalue->symbol;
                    	    t->index = create_new_expression(const_string_e,NULL,t,0, $2->name, 2);
                    	    t->type = tableitem_e;
                    	    $$ = t;
                    	}
						$2->elist->next=t;
					}
    			expr *reversed_elist;
				expr *temporary;
				temporary=$2->elist;
				reversed_elist=NULL;
				while(temporary != reversed_elist){
    			    while(temporary->next != reversed_elist){ 
						temporary = temporary->next;
						}
						emit(param,NULL,temporary,NULL,0,yylineno);
    			    reversed_elist = temporary;
    			    temporary = $2->elist;
                    
    			}
    			emit(call,func, NULL, NULL,0,yylineno);		
				expr* result = create_new_expression(var_e,newtemp(scope,yylineno), NULL, 0, NULL, 2);
				emit(getretval,result, NULL, NULL,0,yylineno);	
				$$=result;
				}
				|LEFT_PARENTHESIS funcdef RIGHT_PARENTHESIS LEFT_PARENTHESIS elist RIGHT_PARENTHESIS	{
					expr * func;
					func=$funcdef;
    				expr *reversed_elist;
					expr *temporary;
					temporary=$elist;
					reversed_elist=NULL;
					while(temporary != reversed_elist){
    				    while(temporary->next != reversed_elist){ 
							temporary = temporary->next;
							}    				    
    				    reversed_elist = temporary;
    				    temporary = $elist;
                        emit(param,NULL,temporary,NULL,0,yylineno);
    				}
					if($$==NULL){
						emit(call,$$, NULL, NULL,0,yylineno);
					}else{
						emit(call,func, NULL, NULL,0,yylineno);
					}
    							
					expr* result = create_new_expression(var_e,newtemp(scope,yylineno), NULL, 0, NULL, 2);
					emit(getretval,result, NULL, NULL,0,yylineno);	
				 }
				;

callsufix:		normcall		{$$ = $1;}
				|methodcall		{$$ = $1;}
				;

normcall:		LEFT_PARENTHESIS elist RIGHT_PARENTHESIS		{
				$normcall = malloc(sizeof(call_node));
				$$->elist = $elist;
				$$->method = 0;
				$$->name = NULL;
 }
				;

methodcall:		DOUBLE_FULLSTOP ID LEFT_PARENTHESIS elist RIGHT_PARENTHESIS		{  
																					$methodcall = malloc(sizeof(call_node));
																					$methodcall->elist = $elist;
																					$methodcall->method = 1;
																					$methodcall->name = $2;
																					
																				}
				;


//TODO
//Genika prepei na doume pws na arxikopoihthoun oi pinakes
// elist : 1,2,3,4 ta periexomena apo function h pinakes
elist:			expr elist_expressions	{ 
											if($1->type == const_bool_e)
													{
															patch_list($expr->truelist, next_quad_label());
															patch_list($expr->falselist, next_quad_label() + 2);
															
															emit(assign, $1, true_e, NULL, 0,yylineno);
															emit(jump, NULL, NULL, NULL, next_quad_label() + 2,yylineno);
															emit(assign, $1, false_e, NULL, 0,yylineno);
													}
											if($1 != NULL){
												$1->next = $2;												
											}
												$$ = $1;
											}
											| //empty
											{
												$$ = NULL;
											}
											;

//TODO			
//sunexeia tou elist idk
elist_expressions: COMMA expr elist_expressions	{ 
													if($2->type == const_bool_e)
													{
															patch_list($expr->truelist, next_quad_label());
															patch_list($expr->falselist, next_quad_label() + 2);
															
															emit(assign, $2, true_e, NULL, 0,yylineno);
															emit(jump, NULL, NULL, NULL, next_quad_label() + 2,yylineno);
															emit(assign, $2, false_e, NULL, 0,yylineno);
													}
													if($2 != NULL){
														$2->next = $3;											
													}
													$$ = $2;													
													}
													| //empty
													{
														$$ = NULL;
													}
													;
//TODO
//[ elist/indexed/"keno"]
objectdef:		LEFT_BRACKET objectdef_expressions RIGHT_BRACKET	{																		
																		$$=$2;
 																	}
				;
																		
objectdef_expressions: 	elist					{ 						$$ = create_new_expression(tableitem_e	, newtemp(scope,yylineno), NULL, 0, NULL, 2);
																		emit(tablecreate, $$, NULL, NULL, 0, yylineno); 
																		int i = 0;
																		t = $elist;
																		while (t != NULL) { 
																			int_i = create_new_expression(const_num_e,NULL, NULL,i, NULL, 2);
																			emit(tablesetelem,$$,int_i,t,0,yylineno);
																			t = t->next;	
																			i++;																		
																		}
												}
						|indexed				{ 
																$$ = create_new_expression(tableitem_e	, newtemp(scope,yylineno), NULL, 0, NULL, 2);
																emit(tablecreate, $$, NULL, NULL, 0, yylineno); 
																int i = 0;
																t = $1;
																while (t != NULL) {
																	emit(tablesetelem,$$,t->index,t,0,yylineno);
																	t = t->next;	
																	i++;																		
																}
												}
						;
						

indexed:		indexedelem indexed	{
					if($1 != NULL){
                        $1->next = $2;
                    }
                    $$ = $1;
                } 
				|COMMA indexedelem indexed		{ 
					if($2 != NULL){
                        $2->next = $3;
                    }
                    $$ = $2; 
				}
				|								{
					$$ = NULL; 
				}
				;
				


indexedelem:		LEFT_BRACE expr COLON expr RIGHT_BRACE		{ 
															if($4->type == const_bool_e)
																{
																	patch_list($4->truelist, next_quad_label());
																	patch_list($4->falselist, next_quad_label() + 2);
																	
																	emit(assign, $4, true_e, NULL, 0,yylineno);
																	emit(jump, NULL, NULL, NULL, next_quad_label() + 2,yylineno);
																	emit(assign, $4, false_e, NULL, 0,yylineno);
																}
																$4->index = $2;
                    											$$ = $4;
																};

block:				LEFT_BRACE	{ scope++;if(max_scope<scope)max_scope=scope;} stmtlist RIGHT_BRACE{SymTable_hide(scope);scope--;  $$ = $stmtlist; }
					;



func_prefix: 		FUNCTION				{$$ = next_quad_label();  emit(jump, NULL, NULL, NULL, 0, yylineno); } 
					;

funcdef:			func_prefix				
					funcdef_expressions 
					LEFT_PARENTHESIS{func_scope = ++scope;push(func_scope);}
					idlist 
					RIGHT_PARENTHESIS{ scope--;func_scope = pop(); } 
					block  
					{
						
						
						
						patch_list($block->returnList,next_quad_label());
						emit(funcend, NULL, $funcdef_expressions, NULL, 0, yylineno);
						patch_label($func_prefix,next_quad_label());
						$$ = $funcdef_expressions;
					}
					;

funcdef_expressions: 	ID	{ 	
								temp_symbol = SymTable_lookup($1, scope);
								if(temp_symbol == NULL)
								{
									SymTable_insert($1, scope, yylineno, USERFUNC, 1);
									temp_symbol=SymTable_lookup($1, scope);
									$$ = create_new_expression(programfunc_e, temp_symbol, 0,0, NULL,2);
                                    emit(funcstart, NULL, $$, NULL, 0, yylineno);
								}
								else
								{
									if(is_library($1))
									{
										char error[100]; 
										sprintf(error, "User function %s', collision with library function", $1);
										yyerror(error);
									}
									else
									{
										char error[100]; 
										sprintf(error, "Collision with function named %s", $1);
										yyerror(error);
									}
								}							
							}
						|{
							char *func_name = generate_unnamed_func();
							SymTable_insert(func_name, scope, yylineno, USERFUNC, 1);
							temp_symbol=SymTable_lookup(func_name, scope);
							$$ = create_new_expression(programfunc_e, temp_symbol, 0,0, NULL,2);
                            emit(funcstart, NULL, $$, NULL, 0, yylineno);	
						}
						;

const:				INTEGER			{ $$ = create_new_expression(const_num_e,NULL,NULL,$1,NULL,2);}
					|REAL			{ $$ = create_new_expression(const_num_e,NULL,NULL,$1,NULL,2);}
					|STRING			{ $1 = strdup(buffer); $$ = create_new_expression(const_string_e,NULL,NULL,0,$1,2);}
					|TRUE			{ $$ = create_new_expression(const_num_e,NULL,NULL,0,NULL,1);}
					|FALSE			{ $$ = create_new_expression(const_num_e,NULL,NULL,0,NULL,0);}
					|NIL			{ $$ = create_new_expression(nil_e,NULL,NULL,0,NULL,2);}
					;


idlist:				ID 
						{ 	
							if(SymTable_lookup($1, scope) == NULL)
								SymTable_insert($1, scope, yylineno, FORMAL, 1);
							else
							{
								char error[100]; 
										sprintf(error,"%s formal is already defined", $1);
										yyerror(error);
							}
//Thimisoy na kaneis insert ta variables twn function
 						} idlist
					|COMMA ID 
						{ 
							if(SymTable_lookup($2, scope) == NULL)
								SymTable_insert(yytext, scope, yylineno, FORMAL, 1);
							else
							{
								char error[100]; 
								sprintf(error, "%s formal is already defined", $1);
								yyerror(error);
							}
					 	}
					idlist			
					| { }
					;




ifstmt:				ifprefix stmt 	{
										patch_label($ifprefix,next_quad_label());
										$$ = $2;
									}
					|ifprefix stmt else stmt
							{
								patch_label($ifprefix,$else+1);
								patch_label($else,next_quad_label());
								$$ = $2;

								$$->breakList = mergelist($2->breakList, $4->breakList);
                                $$->continueList = mergelist($2->continueList, $4->continueList);
								$$->returnList = mergelist($2->returnList, $4->returnList);
							}
					;

ifprefix:			IF LEFT_PARENTHESIS expr RIGHT_PARENTHESIS {
																if($expr->type != const_bool_e)
																{
																	
																	$expr->truelist = new_list(next_quad_label());
																	$expr->falselist = new_list(next_quad_label() + 1 );;
																}
																patch_list($expr->truelist, next_quad_label());
    															patch_list($expr->falselist, next_quad_label() + 2);

																if($expr->type == const_bool_e) 
																{
																	emit(assign, $expr, true_e, NULL, 0,yylineno);
																	emit(jump, NULL, NULL, NULL, next_quad_label() + 2,yylineno);
																	emit(assign, $expr, false_e, NULL, 0,yylineno);
																}

																emit(if_eq, $expr, true_e, NULL, next_quad_label() + 2, yylineno);
																$$ = next_quad_label();
																emit(jump, NULL, NULL, NULL, 0, yylineno);
																}
					;
					
else:			ELSE 		{	
								$$ = next_quad_label();
								emit(jump, NULL, NULL, NULL, 0, yylineno);
							}
				;

breakstmt:			BREAK SEMICOLON { 			
												
												$1 = malloc(sizeof(stmt_t));
												$1->breakList = 0;
												$1->continueList = 0;
												$1->returnList = 0;  
												emit(jump, NULL, NULL, NULL, 0, yylineno);
												$1->breakList = new_list(next_quad_label() -1);
												$$ = $1;              			                            	 		
												if(loop_scope < 1) yyerror("You cannot BREAK while not in a loop");
                    }
					;

continuestmt:		CONTINUE SEMICOLON         	{	
													$1 = malloc(sizeof(stmt_t));
													$1->breakList = 0;
													$1->continueList = 0;
													$1->returnList = 0;  
													emit(jump, NULL, NULL, NULL, 0, yylineno);
													$1->continueList = new_list(next_quad_label()-1);
													$$ = $1;              			                            	 		
													if(loop_scope < 1) yyerror("You cannot CONTINUE while not in a loop");
												}	
					;

whilestart:		WHILE { $$ = next_quad_label(); }
				;

whilesecond:	LEFT_PARENTHESIS expr RIGHT_PARENTHESIS { 
															if($expr->type != const_bool_e)
																{
																	$expr->truelist = new_list(next_quad_label());
																	$expr->falselist = new_list(next_quad_label() + 1 );;
																}

																patch_list($expr->truelist, next_quad_label());
    															patch_list($expr->falselist, next_quad_label() + 2);
																if($expr->type == const_bool_e) 
																{
																	
																	emit(assign, $expr, true_e, NULL, 0,yylineno);
																	emit(jump, NULL, NULL, NULL, next_quad_label() + 2,yylineno);
																	emit(assign, $expr, false_e, NULL, 0,yylineno);
																}
																emit(if_eq, NULL, $expr, true_e, next_quad_label() + 2, yylineno);
						 										 $$ = next_quad_label() ;
																emit(jump, NULL, NULL, NULL, 0, yylineno);
						 								}
				;

whilestmt:      whilestart{loop_scope++;} whilesecond  stmt { 
															emit(jump, NULL, NULL, NULL, $whilestart, yylineno);
															patch_label($whilesecond,next_quad_label());
															
															if($stmt)
															{
																patch_list($stmt->breakList, next_quad_label());
																patch_list($stmt->continueList, $whilestart);
															}
															loop_scope--; 
															}
                ;

N:			{ $$ = next_quad_label(); 
				emit(jump, NULL, NULL, NULL, 0 , yylineno);
			}
			;
M:			{ $$ = next_quad_label(); }
			;


forprefix:		FOR LEFT_PARENTHESIS elist SEMICOLON M expr SEMICOLON {

																if($expr->type != const_bool_e)
																{
																	$expr->truelist = new_list(next_quad_label());
																	$expr->falselist = new_list(next_quad_label() + 1 );;
																}
																patch_list($expr->truelist, next_quad_label());
    															patch_list($expr->falselist, next_quad_label() + 2);
																

																if($expr->type == const_bool_e) 
																{
																
																	
																	emit(assign, $expr, true_e, NULL, 0,yylineno);
																	emit(jump, NULL, NULL, NULL, next_quad_label() + 2,yylineno);
																	emit(assign, $expr, false_e, NULL, 0,yylineno);
																}																		
																$forprefix = $expr;	
																$forprefix->test=$M;
																$forprefix->enter=next_quad_label();
																emit(if_eq, $expr, true_e, NULL, 0, yylineno);
																}
				;


forstmt:            forprefix N elist RIGHT_PARENTHESIS N{ loop_scope++; } stmt N{ 
																					loop_scope--; 
																					patch_label($forprefix->enter, $5+1); 
																					patch_label($2,next_quad_label());
																					patch_label($5, $forprefix->test); 
																					patch_label($8, $2 + 1); 

																					if($stmt)
																					{
																						patch_list($stmt->breakList, next_quad_label());
																						patch_list($stmt->continueList, $2 +1);
																					}
																					
																					}
                    ;
returnstmt:          RETURN expr SEMICOLON  { if(func_scope <= 0)	//Ypothetika doyleyei thelei kapoia allagh gia to func scope mhpws
												yyerror("You cannot return outside of function scope"); 
												else{
													emit(ret, $2, NULL, NULL,0, yylineno);
													$$ = next_quad_label();
													emit(jump, NULL, NULL, NULL,0, yylineno);
												}
												
											}
                    |RETURN SEMICOLON        {if(func_scope <= 0)	
												{
													yyerror("You cannot return outside of function scope");
													
												}
												else {
													emit(ret,NULL, NULL, NULL, 0, yylineno); 
													$$ = next_quad_label();
													emit(jump, NULL, NULL, NULL,0, yylineno);
													
													}

													
											}
                    ;			
%%


char * generate_unnamed_func()
{
	char * name = malloc((2 + unnamedFunc) * sizeof(char));
	sprintf(name, "$%d", unnamedFunc);
	unnamedFunc++;
	return name;
}

void print(int scope, int line) { printf("scope %d on line %d \n", scope, line); }

int main(int argc,char *argv[])
{
    if(argc > 1)
	{
        yyin = fopen(argv[1], "r");
        if(yyin == NULL)
		{
            perror("Error Opening file");
            return -1;
        }
    }
	init_consts();
	SymTable* table = SymTable_new();
	yyparse();
	printquads();
	writequads();
	// SymTable_print(table, max_scope);
	fclose(yyin);
}

void yyerror (char const *s)
{
	red();
    printf("ERROR:");
    reset();
    printf("%s Line: %d\n",s,yylineno);
}