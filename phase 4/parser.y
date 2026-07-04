%{
#include "./lib/quad.h"
#include "./lib/tcode.h"

int yydebug = 1;

extern char *buffer;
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
char *generate_unnamed_func();
int yylex();

expr *int_i;
int max_scope = 0;
int scope = 0;
int func_scope = 0;
int loop_scope = 0;
int unnamedFunc = 0;
SymTableEntry *temp_symbol;
expr *temp_expr;
expr *ti;

FILE *rules;
int indentation = 0;
void write_rule(char *rule);
%}


%union
{
	int intVal;
	float realVal;
	char* stringVal;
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


%type 		<stmtVal>			stmt stmts breakstmt continuestmt  whilestmt block ifstmt returnstmt
%type 		<callVal>	   		normcall methodcall callsufix

%type 		<intVal>  			funcprefix  else ifprefix whilestart	whilesecond   forstmt N M 
 
%type 		<expressionVal>		expr lvalue funcdefexpressions member objectdef objectdefexpressions term const forprefix
%type 		<expressionVal>  	funcdef primary indexed  indexedelem elist elistexpressions	assignexpr call 



%start program


%%
program: 		stmts{ write_rule("stmts "); }
				| {}
				;

stmts:       	stmt 
						{
							write_rule("stmt ");
							$stmts = $stmt;
							$stmts->breakList = $stmt->breakList;
							$stmts->continueList = $stmt->continueList;
							$stmts->returnList = $stmt->returnList;
							printf("stmts: stmts->returnList = %d\n", $stmts->returnList);
            			}
				|stmts  { write_rule("stmts "); reset_temp(); } 
				stmt	{
							write_rule("stmt ");
                            $$->breakList = merge_list($1->breakList, $3->breakList);
                            $$->continueList = merge_list($1->continueList, $3->continueList);
							$$->returnList = merge_list($1->returnList, $3->returnList);
							printf("stmts stmt: stmts->returnList = %d\n", $$->returnList);
						}
				;

											//reset temps after every expression
stmt: 			expr SEMICOLON				
											{ 	
												write_rule("expr; ");
												$$ = make_stmt();
												//TODO if not expression do smthing
												if($expr->not == 1)
												{
													$expr->truelist = new_list(next_quad_label());
													$expr->falselist = new_list(next_quad_label()+1);
													emit(if_eq , NULL , $expr , true_e , 0 , yylineno);
													emit(jump , NULL , NULL , NULL , 0 , yylineno);

													int templist = $expr->truelist;
													$expr->truelist = $expr->falselist;
													$expr->falselist = templist;
													$expr->type = const_bool_e;
												}

												//if expression is a bool
												if($expr->type == const_bool_e)
												{
													expr * tmp = $expr;
													tmp->symbol = new_temp(scope,yylineno);

													patch_list(tmp->truelist , next_quad_label());
													emit(assign , tmp , true_e , NULL , 0 , yylineno);
													emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);
													patch_list(tmp->falselist , next_quad_label());
													emit(assign , tmp , false_e , NULL , 0 , yylineno);
												}
												reset_temp(); 
											}
				|ifstmt						{ write_rule("if_statement "); $$ = make_stmt(); reset_temp(); }
				|whilestmt					{ write_rule("while_statement "); $$ = make_stmt(); reset_temp(); }
				|forstmt					{ write_rule("for_statement "); $$ = make_stmt(); reset_temp(); }
				|returnstmt					{ 
												write_rule("return_statemen ");
												$$ = $returnstmt;
												if($$)
												$$->returnList =  $returnstmt->returnList;

												reset_temp(); 
											}
				|breakstmt					{ write_rule("break_statement "); reset_temp(); $$ = $1; }
				|continuestmt				{ write_rule("continue_statement "); reset_temp(); $$ = $1; }
								
				|block						{ write_rule("block "); reset_temp(); }
				|funcdef					
											{ 
												write_rule("funcdef "); 
												$$ = make_stmt();
												reset_temp(); 
											}
				|SEMICOLON					
											{ 
												write_rule(":\n"); 
												$$ = make_stmt();
												reset_temp();
											}
				;
				

expr: 			assignexpr					{ write_rule("assignexpr "); $$ = $1;}
				|expr PLUS expr				
											{ 
												write_rule("expr + expr ");
												if(check_expression($1, $3, add))
												{
													$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
													emit(add, $$, $1, $3, 0, yylineno);
												}										
											}
				|expr MINUS expr			
											{
												write_rule("expr - expr ");
												if(check_expression($1, $3, sub))
												{
													
														$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
													
													emit(sub, $$, $1, $3, 0, yylineno);
												}
											}
				|expr MULTIPLY expr			
											{ 
												write_rule("expr * expr ");
												if(check_expression($1, $3, mul))
												{
													
														$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
													
													emit(mul, $$, $1, $3, 0, yylineno);
												}
											}
				|expr DIVIDE expr			
											{ 
												write_rule("expr / expr ");
												if(check_expression($1, $3, div_alpha))
												{
													
														$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
													
													emit(div_alpha, $$, $1, $3, 0, yylineno);
												}
											}
				|expr MODULO expr			
											{ 
												write_rule("expr %% expr ");
												if(check_expression($1, $3, mod))
												{
													
														$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
													
													emit(mod, $$, $1, $3, 0, yylineno);
												}
											}
				|expr GREATER_THAN expr		
											{ 
												write_rule("expr > expr ");
												if(check_expression($1, $3, if_greater))
												{
													$$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 2);
													
													$$->truelist = new_list(next_quad_label());
													$$->falselist = new_list(next_quad_label() + 1);
													emit(if_greater, NULL, $1, $3, 0, yylineno);
													emit(jump, NULL, NULL, NULL, 0, yylineno);
												}
											}
				|expr GREATER_EQUAL expr	
											{ 
												write_rule("expr >= expr ");
												if(check_expression($1, $3, if_greatereq))
												{
													$$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 2);
													
													$$->truelist = new_list(next_quad_label());
													$$->falselist = new_list(next_quad_label() + 1);
													emit(if_greatereq, NULL, $1, $3, 0, yylineno);
													emit(jump, NULL, NULL, NULL, 0, yylineno);
												}
											}
				|expr LESS_THAN expr		
											{ 
												write_rule("expr < expr ");
												if(check_expression($1, $3, if_less))
												{
													$$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 2);
													

													$$->truelist = new_list(next_quad_label());
													$$->falselist = new_list(next_quad_label() + 1);
													emit(if_less, NULL, $1, $3, 0, yylineno);
													emit(jump, NULL, NULL, NULL, 0, yylineno);
												}
											}
				|expr LESS_EQUAL expr		
											{ 
												write_rule("expr <= expr ");
												if(check_expression($1, $3, if_lesseq))
												{
													$$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 2);
													
													$$->truelist = new_list(next_quad_label());
													$$->falselist = new_list(next_quad_label() + 1);
													emit(if_lesseq, NULL, $1, $3, 0, yylineno);
													emit(jump, NULL, NULL, NULL, 0, yylineno);

												}
											}
				|expr EQUALS expr			
											{ 
												write_rule("expr == expr ");
												if(check_expression($1, $3, if_eq))
												{
													$$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 2);
													
													$$->truelist = new_list(next_quad_label());
													$$->falselist = new_list(next_quad_label() + 1);
													emit(if_eq, NULL, $1, $3, 0, yylineno);
													emit(jump, NULL, NULL, NULL, 0, yylineno);
												}
											}
				|expr NOT_EQUALS expr		
											{ 
												write_rule("expr != expr ");
												if(check_expression($1, $3, if_noteq))
												{
													$$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 2);
													
													$$->truelist = new_list(next_quad_label());
													$$->falselist = new_list(next_quad_label() + 1);
													emit(if_noteq, NULL, $1, $3, 0, yylineno);
													emit(jump, NULL, NULL, NULL, 0, yylineno);
												}
											}
				|expr AND M expr					
											{ 
												write_rule("expr && M expr ");
												$$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 2);
												if($1->type != const_bool_e)
												{
													printf(" left operand of && isn't be boolean\n");
													// $1->type = const_bool_e;
													$1->truelist = new_list(next_quad_label());
													$1->falselist = new_list(next_quad_label() + 1);
													emit(if_eq, NULL, $1, true_e, 0, yylineno);
													emit(jump, NULL, NULL, NULL, 0, yylineno);

													if($1->not)
													{
														int tmp = $1->truelist;
														$1->truelist = $1->falselist;
														$1->falselist = tmp;
													}
												}
												int label = next_quad_label(); //TODO edw
												
												if($4->type != const_bool_e){
													printf(" right operand of && isn't be boolean\n");
													// $4->type = const_bool_e;
													$4->truelist = new_list(next_quad_label());
													$4->falselist = new_list(next_quad_label() + 1);
													emit(if_eq, NULL, $4, true_e, 0, yylineno);
													emit(jump, NULL, NULL, NULL, 0, yylineno);

													if($4->not)
													{
														int tmp = $4->truelist;
														$4->truelist = $4->falselist;
														$4->falselist = tmp;
													}
												}
												
												patch_list($1->truelist, label ); //TODO edw
												
												$$->falselist = merge_list($1->falselist, $4->falselist);
												$$->truelist = $4->truelist;
												
											}
				|expr OR M expr			
											{ 
												write_rule("expr || M expr ");
												if($1->type != const_bool_e)
												{
													printf(" left operand of || isn't be boolean\n");
													$1->type = const_bool_e;
													$1->truelist = new_list(next_quad_label());
													$1->falselist = new_list(next_quad_label() + 1);
													emit(if_eq, NULL, $1, true_e, 0, yylineno);
													emit(jump, NULL, NULL, NULL, 0, yylineno);

													if($1->not)
													{
														int tmp = $1->truelist;
														$1->truelist = $1->falselist;
														$1->falselist = tmp;
													}
												}
												int label = next_quad_label(); //TODO edw
												
												if($4->type != const_bool_e)
													{
														printf(" right operand of || isn't be boolean\n");
														$4->type = const_bool_e;
														$4->truelist = new_list(next_quad_label());
														$4->falselist = new_list(next_quad_label() + 1);
														emit(if_eq, NULL, $4, true_e, 0, yylineno);
														emit(jump, NULL, NULL, NULL, 0, yylineno);

														if($4->not)
													{
														int tmp = $4->truelist;
														$4->truelist = $4->falselist;
														$4->falselist = tmp;
													}
													}
												
												patch_list($1->falselist, label); //TODO edw
												$$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 2);
												$$->truelist = merge_list($1->truelist, $4->truelist);
												$$->falselist = $4->falselist;
											}
				|term						{ write_rule("term "); $$ = $1; }
				;


term:			LEFT_PARENTHESIS expr RIGHT_PARENTHESIS		{ write_rule("(expr) "); $$ = $2; }
				|MINUS expr	%prec UMINUS
							{
								write_rule("-expr ");
								if(check_expression($2, NULL, uminus))
								{
									if(is_temp_expr($2))
									{
										$$ = $2;
										$$->type = arith_expr_e;
									}
									else
										$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
									
									emit(uminus, $$, $2, NULL, 0, yylineno);
								}
								else
								{
									yyerror("Non arithmetic expression to uminus operation");
									$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
								}
							}
				|NOT expr										
							{
								write_rule("not expr ");
								if($2->type != const_bool_e)
								{
									if($2->not == 1)
										$2->not = 0;
									else
										$2->not = 1;

								$$ = $2;
								$$->falselist = $2->truelist;
								$$->truelist = $2->falselist;
								$$->not = $2->not;
								}
								else
								$$ = $2;
								
								
							}
				|PLUS_PLUS lvalue								
							{
								write_rule("++lval ");
								if($lvalue != NULL)
									if(($lvalue->symbol->type == LIBFUNC) 
									|| ($lvalue->symbol->type == USERFUNC)) 
										yyerror("Cannot use function as lvalue (++lvalue)");
								else
								{//TODO
									if($lvalue->type == tableitem_e)
									{
										$$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
                               			emit(tablegetelem, $$, $lvalue, $lvalue->index, 0, yylineno);
                               			emit(add, $$, $$, plusone_e, 0, yylineno);
                               			emit(tablesetelem, $lvalue, $lvalue->index, $$, 0, yylineno);
                               			ti = NULL;
									}
									else
									{
										emit(add, $lvalue, $lvalue, plusone_e, 0, yylineno);
										$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
										emit(assign, $$, $lvalue, NULL, 0, yylineno);
									}
								}
							}
				|lvalue PLUS_PLUS 								
							{
								write_rule("lval++ ");
								if($lvalue != NULL)
									if(($lvalue->symbol->type == LIBFUNC) 
									|| ($lvalue->symbol->type == USERFUNC)) 
										yyerror("Cannot use function as lvalue (lvalue++)");
								else
								{
									if($lvalue->type == tableitem_e)
									{
										$$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
										ti = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
                               			emit(tablegetelem, ti, $lvalue, $lvalue->index, 0, yylineno);
										emit(assign, $$, ti, NULL, 0, yylineno);
                               			emit(add, ti, ti, plusone_e, 0, yylineno);
                               			emit(tablesetelem, $lvalue, $lvalue->index, ti, 0, yylineno);
                               			ti = NULL;
									}
									else
									{
										$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
										emit(assign, $$, $lvalue, NULL, 0, yylineno);
										emit(add, $lvalue, $lvalue, plusone_e, 0, yylineno);
									}
								}
							}
				|MINUS_MINUS lvalue								
							{
								write_rule("--expr ");
								if($lvalue != NULL)
								{
									if(($lvalue->symbol->type == LIBFUNC) 
									|| ($lvalue->symbol->type == USERFUNC)) 
										yyerror("Cannot use function as lvalue (--lvalue)");
									else
									{
										if($lvalue->type == tableitem_e)
										{
											$$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
                               				emit(tablegetelem, $$, $lvalue, $lvalue->index, 0, yylineno);
                               				emit(sub, $$, $$, plusone_e, 0, yylineno);
                               				emit(tablesetelem, $lvalue, $lvalue->index, $$, 0, yylineno);
                               				ti = NULL;
										}
										else
										{
											emit(sub, $lvalue, $lvalue, plusone_e, 0, yylineno);
											$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
											emit(assign, $$, $lvalue, NULL, 0, yylineno);
										}
									}
								}
							}
				|lvalue MINUS_MINUS								
							{
								write_rule("expr-- ");
								if($lvalue != NULL)
								{
									if(($lvalue->symbol->type == LIBFUNC) 
									|| ($lvalue->symbol->type == USERFUNC)) 
										yyerror("Cannot use function as lvalue (lvalue--)");
									else
									{
										if($lvalue->type == tableitem_e)
										{
											$$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
											ti = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
                               				emit(tablegetelem, ti, $lvalue, $lvalue->index, 0, yylineno);
											emit(assign, $$, ti, NULL, 0, yylineno);
                               				emit(sub, ti, ti, plusone_e, 0, yylineno);
                               				emit(tablesetelem, $lvalue, $lvalue->index, ti, 0, yylineno);
                               				ti = NULL;
										}
										else
										{
											$$ = create_new_expression(arith_expr_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
											emit(assign, $$, $lvalue, NULL, 0, yylineno);
											emit(sub, $lvalue, $lvalue, plusone_e, 0, yylineno);
										}
									}
								}
							}
				|primary	{ write_rule("primary "); $$ = $primary; }
				;

assignexpr:		lvalue ASSIGN expr			
							{
								write_rule("lval = expr ");
								if($lvalue != NULL)
								{
									if(($lvalue->symbol->type == LIBFUNC) 
									|| ($lvalue->symbol->type == USERFUNC)) 
										yyerror("Cannot assign to a function \"=\" ");
									else
									{
										printf("$expr->not %d\n", $expr->not);
										if($expr->not == 1)
										{
											$expr->truelist = new_list(next_quad_label());
											$expr->falselist = new_list(next_quad_label()+1);
											emit(if_eq , NULL , $expr , true_e , 0 , yylineno);
											emit(jump , NULL , NULL , NULL , 0 , yylineno);

											int templist = $expr->truelist;
											$expr->truelist = $expr->falselist;
											$expr->falselist = templist;
											$expr->type = const_bool_e;
										}
										{
											if($expr->type == const_bool_e)
											{
												$$ = $expr;
												patch_list($$->truelist , next_quad_label());
												emit(assign , $$ , true_e , NULL , 0 , yylineno);
												emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);
												patch_list($$->falselist , next_quad_label());
												emit(assign , $$ , false_e , NULL , 0 , yylineno);
											}
											if($lvalue->type == tableitem_e)
												{
													printf("\nbadabin\n");
													emit(tablesetelem, $lvalue, $lvalue->index, $expr, 0, yylineno);
													$$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
													emit(tablegetelem, $$, $lvalue, $lvalue->index, 0, yylineno);
												}
												else
												{
													emit(assign, $lvalue, $expr, NULL, 0, yylineno);
													$$ = create_new_expression(var_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
													emit(assign, $$, $lvalue, NULL, 0, yylineno);
												}
										}
									}
								}	
							}
				;

primary:		lvalue											
					{ 
						write_rule("lval ");
						if($1 != NULL)
						{
							//printf("primary lvalue not NULL\n");
							if($1->type == tableitem_e)
							{
								$$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
								emit(tablegetelem, $$, $1, $1->index, 0, yylineno);
							}
							else $$ = $1;
						}
						else
						{
							$$ = NULL;
							//printf("primary lvalue is NULL\n");
						}
						
					}
				|call											{ write_rule("call "); $$ = $1; }
				|objectdef										{ write_rule("objectdef "); $$ = $1; }
				|LEFT_PARENTHESIS funcdef RIGHT_PARENTHESIS		
																{ 
																	write_rule("(funcdef) "); 
																	$$ = create_new_expression(programfunc_e, NULL, NULL, 0, NULL, 2);
																	$$->symbol = $funcdef->symbol;
																	//printf("$fundef = %p\n", $$); 
																}
				|const											{ write_rule("const "); $$ = $1; }
				;

lvalue:			ID					
									{ 
										write_rule("ID");
										indentation = 0;
										temp_symbol = SymTable_lookup_all_scopes($1, func_scope, scope);										
										
										if(temp_symbol == NULL)
										{
											SymTable_insert(yytext, scope, yylineno, LOCALVAR, 1);
											temp_symbol = SymTable_lookup($1, scope);									
										}

										if(temp_symbol == SymError)
										{
											char error[100]; 
											sprintf(error, "Cannot access %s from this scope:", $1);
											yyerror(error);
										}
											
										$$ = create_new_expression(get_e_type(temp_symbol->type), temp_symbol, NULL, 0, NULL, 2);							
									}
				|LOCAL ID			
									{ 	
										write_rule("LOCAL ID");
										indentation = 0;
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

				|DOUBLE_COLON ID	
									{ 
										write_rule("::ID");
										indentation = 0;
										temp_symbol = SymTable_lookup($2, 0);
										
										if(temp_symbol == NULL)
										{
											char error[1000];
											sprintf(error, "No global variable ::%s exists", $2);											
											yyerror(error);
										}
										else
										$$ = create_new_expression(get_e_type(temp_symbol->type), temp_symbol, NULL, 0, NULL, 2);
									}
				|member				{ write_rule("member "); $$ = $1; }
				;

member:			lvalue FULLSTOP ID							
								{ 
									write_rule("lval.id "); 
									ti = create_new_expression(const_string_e, NULL, NULL, 0, $3, 2);
                    				if($1 != NULL)
									{
                    				    if($1->type == tableitem_e)
										{
                    				        $$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), ti, 0, NULL, 2);
                    				        emit(tablegetelem, $$, $1, $1->index, 0, yylineno);
                    				    }
										else
										{
                    				        $1->index = ti;
                    				        $1->type = tableitem_e;
                    				        $$ = $1;
                    				    }
                    				}
									else $$ = NULL;
                    				
                    				ti = NULL;
								}
				|lvalue LEFT_BRACKET expr RIGHT_BRACKET		
								{
									//TODO Edw paizei na 8elei not :)
									write_rule("lval[expr] "); 
									if($1 != NULL)
									{
                        				if($1->type == tableitem_e)
										{
                        				    $$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), $3, 0, NULL, 2);
                        				    emit(tablegetelem, $$, $1, $1->index, 0, yylineno);
											
                        				}
										else
										{
                        				    $1->index = $3;
                        				    $1->type = tableitem_e;
                        				    $$ = $1;
                        				}
                    				}
									else $$ = NULL;									
								}
				|call FULLSTOP ID					
													{
														write_rule("call.id "); 
														ti = create_new_expression(const_string_e, NULL, NULL, 0, $3, 2);
                   										if($1 != NULL)
														{
                   										    $1->index = ti;
                   										    $1->type = tableitem_e;
                   										}
                   										$$ = $1;
                   										ti = NULL;
													}
				|call LEFT_BRACKET expr RIGHT_BRACKET		
													{
														write_rule("call[expr] "); 
														if($1 != NULL)
														{
                    										$1->index = $3;
                    										$1->type = tableitem_e;
                    										$$ = $1;
                    									}
														else $$ = NULL;
													}
				;


call:			call LEFT_PARENTHESIS elist RIGHT_PARENTHESIS											
													{
														write_rule("call(elist) ");
														expr *func;
    													if($1->type == tableitem_e)
														{
															func = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
															emit(tablegetelem, func, $1, $1->index, 0, yylineno);
														}
														else func = $1;

    													expr *reversed_elist;
														expr *temporary;
														
														temporary = $elist;
														reversed_elist = NULL;
														while(temporary != reversed_elist)
														{
    													    while(temporary->next != reversed_elist)
																temporary = temporary->next;
																
    													    emit(param, NULL, temporary, NULL, 0, yylineno);
    													    reversed_elist = temporary;
    													    temporary = $elist;
    													}
    													emit(call, func, NULL, NULL, 0, yylineno);		
														expr* result = create_new_expression(var_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
														emit(getretval, result, NULL, NULL, 0, yylineno);
													}
				|lvalue callsufix																		
													{
														write_rule("lval callsuffix "); 
														expr *func;
														if($1->type == tableitem_e)
														{
															func = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
															emit(tablegetelem, func, $1, $1->index, 0, yylineno);
														}
														else
															func = $1;
														
														if($2->method)
														{
															expr *t = $lvalue;
															if(t->type == tableitem_e)
															{
                									    	    $$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), t, 0, NULL, 2);
                									    	    emit(tablegetelem, $1, t, t->index, 0, yylineno);
                									    	}
															else
															{
																t->symbol = $lvalue->symbol;
                									    	    t->index = create_new_expression(const_string_e, NULL, t, 0, $2->name, 2);
                									    	    t->type = tableitem_e;
                									    	    $$ = t;
                									    	}
															$2->elist->next = t;
														}
														
    													expr *reversed_elist;
														expr *temporary;
														
														temporary = $2->elist;
														reversed_elist = NULL;
														while(temporary != reversed_elist)
														{
    												    	while(temporary->next != reversed_elist)
																temporary = temporary->next;
																
    												    	emit(param, NULL, temporary, NULL, 0, yylineno);
    												    	reversed_elist = temporary;
    												    	temporary = $2->elist;
    													}
    													emit(call, func, NULL, NULL, 0, yylineno);
														expr* result = create_new_expression(var_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
														//edw eimaste
														emit(getretval, result, NULL, NULL, 0, yylineno);
														$$ = result;
													}
				|LEFT_PARENTHESIS funcdef RIGHT_PARENTHESIS LEFT_PARENTHESIS elist RIGHT_PARENTHESIS	
													{ 
														write_rule("(funcdef)(elist) "); 
														expr *func;
    													expr *reversed_elist;
														expr *temporary;
														
														//func->symbol = $funcdef->symbol;
														func = $funcdef;
														temporary = $elist;
														reversed_elist = NULL;
														while(temporary != reversed_elist)
														{
    													    while(temporary->next != reversed_elist)
																temporary = temporary->next;
																
    													    emit(param, NULL, temporary, NULL, 0, yylineno);
    													    reversed_elist = temporary;
    													    temporary = $elist;
															emit(param,NULL,temporary,NULL,0,yylineno);
    													}
    													if($$==NULL)
															emit(call,$$, NULL, NULL,0,yylineno);
														else
															emit(call,func, NULL, NULL,0,yylineno);
														
														expr* result = create_new_expression(var_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
														emit(getretval, result, NULL, NULL, 0, yylineno);
													}
				;

callsufix:		normcall		{ write_rule("normcall "); $$ = $1; }
				|methodcall		{ write_rule("methodcall "); $$ = $1; }
				;

normcall:		LEFT_PARENTHESIS elist RIGHT_PARENTHESIS		
								{
									write_rule("(elist) ");
									$normcall = malloc(sizeof(call_node));
									$$->elist = $elist;
									$$->method = 0;
									$$->name = NULL;
								}
				;

methodcall:		DOUBLE_FULLSTOP ID LEFT_PARENTHESIS elist RIGHT_PARENTHESIS		
								{ 
									write_rule("..id(elist) ");
									$methodcall = malloc(sizeof(call_node));
									$methodcall->elist = $elist;
									$methodcall->method = 1;
									$methodcall->name = $2;
								}
				;

//todo check this
elist:			expr elistexpressions	
								{
									write_rule("expr elistexpr ");
									if($1->type == const_bool_e)
									{
										patch_list($expr->truelist, next_quad_label());
										patch_list($expr->falselist, next_quad_label() + 2);
										emit(assign, $1, true_e, NULL, 0, yylineno);
										emit(jump, NULL, NULL, NULL, next_quad_label() + 2, yylineno);
										emit(assign, $1, false_e, NULL, 0, yylineno);
									}
									if($1 != NULL)
										$1->next = $2;

									$$ = $1;
								}
				|/*empty*/ 		{ $$ = NULL; }
				;
				

elistexpressions:	COMMA expr elistexpressions	
								{ 
									write_rule(", expr elistexpr ");
									if($2->type == const_bool_e)
									{
										patch_list($expr->truelist, next_quad_label());
										patch_list($expr->falselist, next_quad_label() + 2);		
										emit(assign, $2, true_e, NULL, 0, yylineno);
										emit(jump, NULL, NULL, NULL, next_quad_label() + 2, yylineno);
										emit(assign, $2, false_e, NULL, 0, yylineno);
									}
									if($2 != NULL)
										$2->next = $3;
								
									$$ = $2;
								}
					| /*empty*/	{ $$ = NULL; }
					;


objectdef:		LEFT_BRACKET objectdefexpressions RIGHT_BRACKET	{ write_rule("[objectdefexpr] "); $$ = $2; }
				;

objectdefexpressions: 	elist										
								{ 	
									write_rule("elist ");
									$$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
									emit(tablecreate, $$, NULL, NULL, 0, yylineno); 
									int i = 0;
									temp_expr = $elist;
									
									while(temp_expr != NULL) 
									{ 
										int_i = create_new_expression(const_num_e, NULL, NULL, i, NULL, 2);
										emit(tablesetelem, $$, int_i, temp_expr, 0, yylineno);
										temp_expr = temp_expr->next;	
										i++;
									}
								}
						|indexed
								{ 
									write_rule("indexed ");
									$$ = create_new_expression(tableitem_e, new_temp(scope, yylineno), NULL, 0, NULL, 2);
									emit(tablecreate, $$, NULL, NULL, 0, yylineno); 
									int i = 0;
									temp_expr = $1;
									while(temp_expr != NULL) 
									{
										//printf("temp_expr->index: %p\n", temp_expr->index);
										emit(tablesetelem, $$, temp_expr->index, temp_expr, 0, yylineno);
										temp_expr = temp_expr->next;	
										i++;
									}
								}
						;
						


indexed:		indexedelem indexed				{ 
													write_rule("indexedelem indexed "); 
													if($1 != NULL) 
														$1->next = $2;		
													
													$$ = $1; 
												}
				|COMMA indexedelem indexed		{ 
													write_rule(", indexedelem indexed "); 
													if($2 != NULL) 
														$2->next = $3; 	
													
													$$ = $2; 
												}
				|								{ $$ = NULL; }
				;
				


indexedelem:		LEFT_BRACE expr COLON expr RIGHT_BRACE		
																{ 	
																	write_rule("indexedelem ");
																	write_rule("{expr:expr} ");
																	if($4->type == const_bool_e)
																	{
																		patch_list($4->truelist, next_quad_label());
																		patch_list($4->falselist, next_quad_label() + 2);

																		emit(assign, $4, true_e, NULL, 0, yylineno);
																		emit(jump, NULL, NULL, NULL, next_quad_label() + 2, yylineno);
																		emit(assign, $4, false_e, NULL, 0, yylineno);
																	}
																	$4->index = $2;
                    												$$ = $4;
																}
					;

block:				LEFT_BRACE
											{ 
												write_rule("{");
												scope++;
												if(max_scope < scope) 
													max_scope = scope;
											} 
					stmts RIGHT_BRACE
											{ 
												//TODO mporei na 8elei edw merge break/cont lists
												
												
												write_rule("stmts} ");
												SymTable_hide(scope); 
												scope--; 
												$$ = $stmts;
												$$->breakList = $stmts->breakList;
												$$->continueList = $stmts->continueList;
												$$->returnList = $stmts->returnList;

												printf("breakList: %d\n", $$->breakList);
												printf("continueList: %d\n", $$->continueList);
												printf("returnList: %d\n", $$->returnList);
											}
					;

funcprefix: 		FUNCTION				{ 
												//push loop scope
												//loopcounter = 0;
												//infuctioncounter ++;
												write_rule("funcprefix ");
												write_rule("FUNCTION ");
												indentation = 0;
												$$ = next_quad_label();  
												emit(jump, NULL, NULL, NULL, 0, yylineno); 
											} 
					;

funcdef:			funcprefix	funcdefexpressions LEFT_PARENTHESIS
														{
															
															write_rule("funcprefix funcdefexpressions ");
															func_scope = ++scope;
															push_Stack(func_scope);
															push_Loop(loop_scope);
															loop_scope = 0;
														}
					idlist RIGHT_PARENTHESIS			{ write_rule("(idlist) "); scope--; } 
					block  
														{
															pop_Stack();
															func_scope = top_Stack();
															pop_Loop();
															loop_scope = top_Loop();
															write_rule("block ");
															printf("next_quad_label() = %d truelist = %d \n", next_quad_label(),$block->returnList);
															patch_list($block->returnList, next_quad_label());
															emit(funcend, $funcdefexpressions, NULL, NULL, 0, yylineno);
															patch_label($funcprefix,next_quad_label());
															$$ = $funcdefexpressions;
														}
					;

funcdefexpressions: 	ID	
							{ 	
								write_rule("funcdefexpressions ");
								write_rule("ID");
								indentation = 0;
								temp_symbol = SymTable_lookup($1, scope);
								
								if(temp_symbol == NULL)
								{
									SymTable_insert($1, scope, yylineno, USERFUNC, 1);
									temp_symbol = SymTable_lookup($1, scope);
									$$ = create_new_expression(programfunc_e, temp_symbol, 0, 0, NULL, 2);
                                    emit(funcstart, $$, NULL, NULL, 0, yylineno);
								}
								else
								{
									char error[100];

									if(is_library($1))
										sprintf(error, "User function %s', collision with library function", $1);
									else
										sprintf(error, " Collision with function named %s", $1);
									
									yyerror(error);
								}							
							}
						|	
							{
								char *func_name = generate_unnamed_func();
								SymTable_insert(func_name, scope, yylineno, USERFUNC, 1);
								temp_symbol = SymTable_lookup(func_name, scope);
								$$ = create_new_expression(programfunc_e, temp_symbol, 0, 0, NULL, 2);
                                emit(funcstart, NULL, $$, NULL, 0, yylineno);
							}
						;

const:				INTEGER			{ write_rule("integer"); indentation = 0; $$ = create_new_expression(const_num_e, NULL, NULL, $1, NULL, 2); }
					|REAL			{ write_rule("real\n"); indentation = 0; $$ = create_new_expression(const_num_e, NULL, NULL, $1, NULL, 2); }
					|STRING			{ write_rule("string\n"); indentation = 0; $1 = strdup(buffer); $$ = create_new_expression(const_string_e, NULL, NULL, 0, $1, 2); }
					|TRUE			{ write_rule("true\n"); indentation = 0; $$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 1); }
					|FALSE			{ write_rule("false\n"); indentation = 0; $$ = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 0); }
					|NIL			{ write_rule("nil\n"); indentation = 0; $$ = create_new_expression(nil_e, NULL, NULL, 0, NULL, 2); }
					;

idlist:				ID 
						{ 	
							write_rule("ID");
							indentation = 0;
							if(SymTable_lookup($1, scope) == NULL)
								SymTable_insert($1, scope, yylineno, FORMAL, 1);
							else
							{
								char error[100]; 
								sprintf(error, "formal %s is already defined", $1);
								yyerror(error);
							}
//Thimisoy na kaneis insert ta variables twn function
 						} 
					idlist
					|COMMA ID 
						{ 
							write_rule(", ID");
							indentation = 0;
							if(SymTable_lookup($2, scope) == NULL)
								SymTable_insert(yytext, scope, yylineno, FORMAL, 1);
							else
							{
								char error[100]; 
								sprintf(error, "formal %s is already defined", $1);
								yyerror(error);
							}
					 	}
					idlist
					| { }
					;


ifstmt:				ifprefix stmt	
									{ 
										write_rule("if_prefiix stmt"); 
										patch_label($ifprefix, next_quad_label());
										$$ = $2;
									}
					|ifprefix stmt else stmt 
									{ 
										write_rule("if_prefiix stmt else stmt");
										patch_label($ifprefix, $else + 1); 
										patch_label($else, next_quad_label());
										// $$ = $2; 
										// $$->breakList = merge_list($2->breakList, $4->breakList);
                                		// $$->continueList = merge_list($2->continueList, $4->continueList);
										// $$->returnList = merge_list($2->returnList, $4->returnList);
									}
					;
					
ifprefix:			IF LEFT_PARENTHESIS expr RIGHT_PARENTHESIS 
																{
																	write_rule("ifprefix ");
																	write_rule("IF(expr) ");
																	//TODO if not

																	if($expr->not == 1)
																	{
																		$expr->truelist = new_list(next_quad_label());
																		$expr->falselist = new_list(next_quad_label()+1);
																		emit(if_eq , NULL , $expr , true_e , next_quad_label()+1 , yylineno);
																		emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);

																		int templist = $expr->truelist;
																		$expr->truelist = $expr->falselist;
																		$expr->falselist = templist;
																		$expr->type = const_bool_e;
																	}

																	if($expr->type == const_bool_e)
																	{
																		expr * tmp = $expr;
																		tmp->symbol = new_temp(scope,yylineno);
																		patch_list(tmp->truelist , next_quad_label());
																		emit(assign , tmp , true_e , NULL , 0 , yylineno);
																		emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);
																		patch_list(tmp->falselist , next_quad_label());
																		emit(assign , tmp , false_e , NULL , 0 , yylineno);

																		emit(if_eq, tmp, true_e, NULL, next_quad_label() + 2, yylineno);
																	}
																	else
																	{
																		emit(if_eq, $expr, true_e, NULL, next_quad_label() + 2, yylineno);
																	}
																	$$ = next_quad_label();
																	emit(jump, NULL, NULL, NULL, 0, yylineno);
																}
					;
else:				ELSE 		{	
									write_rule("ELSE");
									indentation = 0;
									$$ = next_quad_label();
									emit(jump, NULL, NULL, NULL, 0, yylineno);
								}
					;

breakstmt:			BREAK SEMICOLON 
								{ 	
									printf("loopscope %d\n",loop_scope);
									if(loop_scope < 1) yyerror("You cannot BREAK while not in a loop");		
									write_rule("BREAK;");
									indentation = 0;
									$1 = make_stmt();
									$1->breakList = new_list(next_quad_label() );
									$1->continueList = 0;
									$1->returnList = 0;
									emit(jump, NULL, NULL, NULL, 0, yylineno);
									$$ = $1;
                    			}
					;

continuestmt:		CONTINUE SEMICOLON         	
								{	
									printf("loopscope %d\n",loop_scope);
									if(loop_scope < 1) yyerror("You cannot CONTINUE while not in a loop");
									write_rule("CONTINUE;");
									indentation = 0;
									$1 = malloc(sizeof(stmt_t));
									$1 = make_stmt();
									$1->continueList = new_list(next_quad_label());
									$1->breakList = 0;
									$1->returnList = 0;
									emit(jump, NULL, NULL, NULL, 0, yylineno);
									
									$$ = $1;              			                            	 		
									
								}	
					;

whilestart:		WHILE { write_rule("WHILE"); indentation = 0; $$ = next_quad_label(); }
				;

whilesecond:	LEFT_PARENTHESIS expr RIGHT_PARENTHESIS 
														{ 
															write_rule("whilesecond ");
															write_rule("(expr) ");

															//TODO if not

															if($expr->not == 1)
															{
																$expr->truelist = new_list(next_quad_label());
																$expr->falselist = new_list(next_quad_label()+1);
																emit(if_eq , NULL , $expr , true_e , next_quad_label()+1 , yylineno);
																emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);

																int templist = $expr->truelist;
																$expr->truelist = $expr->falselist;
																$expr->falselist = templist;
																$expr->type = const_bool_e;
															}

															

															if($expr->type == const_bool_e)
															{
																printf("while $expr is const_bool_e\n");
																expr * tmp = $expr;
																tmp->symbol = new_temp(scope,yylineno);
																patch_list(tmp->truelist , next_quad_label());
																emit(assign , tmp , true_e , NULL , 0 , yylineno);
																emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);
																patch_list(tmp->falselist , next_quad_label());
																emit(assign , tmp , false_e , NULL , 0 , yylineno);

																emit(if_eq, tmp, true_e, NULL, next_quad_label() + 2, yylineno);
															}
															else
															{
																emit(if_eq, $expr, true_e, NULL, next_quad_label() + 2, yylineno);
															}
															$$ = next_quad_label();
															emit(jump, NULL, NULL, NULL, 0, yylineno);
															//printf("$whilesecond: %d\n", $$);
															//printf("expr pointer %p\n", $expr);
						 								}
				;

whilestmt:      whilestart		{ write_rule("whilestart "); loop_scope++; } 
				whilesecond stmt 			
								{
									write_rule("stmt ");
									emit(jump, NULL, NULL, NULL, $whilestart, yylineno);
									patch_label($whilesecond, next_quad_label());

									patch_list($stmt->breakList, next_quad_label());
									patch_list($stmt->continueList, $whilestart);
									
									loop_scope--; 
								}
                ;

N:			{ 	
				write_rule("N");
				indentation = 0; 
				$$ = next_quad_label(); 
				emit(jump, NULL, NULL, NULL, 0, yylineno); 
			}
			;

M:			{ write_rule("M"); indentation = 0; $$ = next_quad_label(); }
			;


forprefix:		FOR LEFT_PARENTHESIS elist SEMICOLON M expr SEMICOLON 
																	{
																		write_rule("FOR (elist; M expr;");
																		//TODO if not
																		if($expr->not == 1)
																		{
																			$expr->truelist = new_list(next_quad_label());
																			$expr->falselist = new_list(next_quad_label()+1);
																			emit(if_eq , NULL , $expr , true_e , next_quad_label()+1 , yylineno);
																			emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);

																			int templist = $expr->truelist;
																			$expr->truelist = $expr->falselist;
																			$expr->falselist = templist;
																			$expr->type = const_bool_e;
																		}
																		
																		if($expr->type == const_bool_e)
																		{
																			printf("while $expr is const_bool_e\n");
																			expr * tmp = $expr;
																			tmp->symbol = new_temp(scope,yylineno);
																			patch_list(tmp->truelist , next_quad_label());
																			emit(assign , tmp , true_e , NULL , 0 , yylineno);
																			emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);
																			patch_list(tmp->falselist , next_quad_label());
																			emit(assign , tmp , false_e , NULL , 0 , yylineno);

																			$forprefix = $expr;	
																			$forprefix->test = $M;
																			$forprefix->enter = next_quad_label();

																			emit(if_eq, tmp, true_e, NULL, next_quad_label() + 2, yylineno);
																		}
																		else
																		{
																			$forprefix = $expr;	
																			$forprefix->test = $M;
																			$forprefix->enter = next_quad_label();
																			emit(if_eq, $expr, true_e, NULL, next_quad_label() + 2, yylineno);
																		}
																	}
				;


forstmt:            forprefix N elist RIGHT_PARENTHESIS N { write_rule("forprefix N elist (N "); loop_scope++; } 
					stmt N						
											{ 
												write_rule("stmt N "); 
												loop_scope--; 
												patch_label($forprefix->enter, $5 + 1); 
												patch_label($2, next_quad_label());
												patch_label($5, $forprefix->test); 
												patch_label($8, $2 + 1);
												patch_list($stmt->breakList, next_quad_label());
												patch_list($stmt->continueList, $2 +1);
											}
                    ;

returnstmt:         RETURN expr SEMICOLON  { 
												$$ = make_stmt();						
												write_rule("RETURN expr; ");
												if(func_scope <= 0)	//Ypothetika doyleyei thelei kapoia allagh gia to func scope mhpws
													yyerror("You cannot return outside of function scope"); 
												else 
												{
													//TODO if not
													if($expr->not == 1)
													{
														$expr->truelist = new_list(next_quad_label());
														$expr->falselist = new_list(next_quad_label()+1);
														emit(if_eq , NULL , $expr , true_e , next_quad_label()+1 , yylineno);
														emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);

														int templist = $expr->truelist;
														$expr->truelist = $expr->falselist;
														$expr->falselist = templist;
														$expr->type = const_bool_e;
													}

													if($expr->type == const_bool_e && $expr->boolConst == 2) //TODO Mporei na gamiountai ta Bool (true_e h oxi)
													{
														$expr->symbol = new_temp(scope,yylineno);

														patch_list($expr->truelist , next_quad_label());
														emit(assign , $expr , true_e , NULL , 0 , yylineno);
														emit(jump , NULL , NULL , NULL , next_quad_label()+2 , yylineno);
														patch_list($expr->falselist , next_quad_label());
														emit(assign , $expr , false_e , NULL , 0 , yylineno);

														emit(ret, $expr, NULL, NULL, 0, yylineno);
														$$->returnList = new_list(next_quad_label());
														emit(jump, NULL, NULL, NULL, 0, yylineno);
														printf("returnList: %d\n", $$->returnList);
														$$->breakList = 0;
														$$->continueList = 0;
													}
													else
													{
														emit(ret, $expr, NULL, NULL, 0, yylineno);
														$$->returnList = new_list(next_quad_label());
														emit(jump, NULL, NULL, NULL, 0, yylineno);
														printf("returnList: %d\n", $$->returnList);
														$$->breakList = 0;
														$$->continueList = 0;

													}
												}
											}
                    |RETURN SEMICOLON       { 
												$$ = make_stmt();
												write_rule("RETURN;");
												indentation = 0;
												printf("func_scope: %d\n", func_scope);
												if(func_scope <= 0)	
													yyerror("You cannot return outside of function scope");
												else 
												{
													emit(ret, NULL, NULL, NULL, 0, yylineno);
													$$->returnList = new_list(next_quad_label());
													emit(jump, NULL, NULL, NULL, 0, yylineno); 
													printf("returnList: %d\n", $$->returnList);
													$$->breakList = 0;
													$$->continueList = 0;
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


int main(int argc, char *argv[])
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
	// rules = fopen("rules.txt", "w");
	// if(rules == NULL)
	// {
	// 	perror("Error Opening file");
	// 	return -1;
	// }
	yyparse();
	print_quads();
	print_quads_to_file();
	generate_tcode();
	// fclose(rules);
	fclose(yyin);
}

void yyerror (char const *s)
{
	red();
    printf("ERROR:");
    reset();
    printf("%s Line: %d\n", s, yylineno);
}
void write_rule(char *rule)
{
	return;
	for(int i = 0; i < indentation; i++)
		fprintf(rules, "\t");
	
	indentation++;

	fprintf(rules, "%s\n", rule);
}