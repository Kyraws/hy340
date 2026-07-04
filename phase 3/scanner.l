%{
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "./lib/quad.h"
#include "parser.h"

// #define YY_DECL int alpha_yylex(void* yylval)

#define RED_TEXT "\033[1;31m"
#define TEXT_COLOR_RESET "\033[1;0m"
const char* token_strings[] = {
"IF",
"ELSE",
"WHILE",
"FOR",
"FUNCTION",
"RETURN",
"BREAK",
"CONTINUE",
"AND",
"NOT",
"OR",
"LOCAL",
"TRUE",
"FALSE",
"NIL",
"ASSIGN",
"PLUS",
"MINUS",
"MULTIPLY",
"DIVIDE",
"MODULO",
"EQUALS",
"NOT_EQUALS",
"PLUS_PLUS",
"MINUS_MINUS",
"GREATER_THAN",
"GREATER_EQUAL",
"LESS_THAN",
"LESS_EQUAL",
"INTEGER",
"REAL",
"STRING",
"SPACE",
"NEWLINE",
"LEFT_BRACE",
"RIGHT_BRACE",
"LEFT_BRACKET",
"RIGHT_BRACKET",
"LEFT_PARENTHESIS",
"RIGHT_PARENTHESIS",
"SEMICOLON",
"COMMA",
"FULLSTOP",
"COLON",
"DOUBLE_FULLSTOP",
"DOUBLE_COLON",
"UMINUS",
"ID",
"LINE_COMMENT",
"BLOCK_COMMENT",
"UNKNOWN"
};



struct alpha_token_t 
{
	int lineNo; //Line number
	int tokenNo; //Token count number
	char* token_content; //Token content
	enum yytokentype token_category; //Category of the token
	struct alpha_token_t* next; //List pointer to next token
};
//Typedef for the token struct
typedef struct alpha_token_t alpha_token_t;

alpha_token_t *head = NULL;
void insert(alpha_token_t** head, int lineNo, int tokenNo, char* token_content, enum yytokentype token_category);
void print_token(int lineNo, int tokenNo, char* token_content, enum yytokentype token_category) ;
void print_list(alpha_token_t* head);

int tokenCount = 1; // universal token counter
char *buffer = NULL;
int  buffer_size  = 0;
int start_of_comment = 0;
int c_slash_count = 0;

%}
%option header-file="./lib/scanner.h"
%option noyywrap
%option yylineno

if          "if" 
else        "else"
while       "while"
for         "for"
function    "function"
return      "return"
break       "break"
continue    "continue"
and         "and"
not         "not"
or          "or"
local      "local"
true        "true"
false       "false"
nil         "nil"

assign          "="
plus            "+"
minus           "-"
multiply        "*"
divide          "/"
modulo          "%"
equals          "=="
not_equals      "!="
plus_plus       "++"
minus_minus     "--"
greater_than    ">"
greater_equal   ">="
less_than       "<"
less_equal      "<="

integer     [0-9]+
real        [0-9]+\.[0-9]+


left_brace          "{"
right_brace         "}"
left_bracket        "["
right_bracket       "]"
left_parenthesis    "("
right_parenthesis   ")"
semicolon           ";"
comma               ","
fullstop            "."
colon               ":"
double_fullstop     ".."
double_colon        "::"
space 		    [\r\n\t\v ]

id          [a-zA-Z][a-zA-Z_0-9]* 

line_comment    "//"[^\n\r]*
%x C_COMMENT
%x STRING_

unknown_token .
/*** Rules section ***/
%%
{if}                    { insert(&head, yylineno,tokenCount++, strdup(yytext), IF);          print_token(yylineno,tokenCount, strdup(yytext), IF);       return IF;}
{else}                  { insert(&head, yylineno,tokenCount++, strdup(yytext), ELSE);        print_token(yylineno,tokenCount, strdup(yytext), ELSE);     return ELSE;}
{while}                 { insert(&head, yylineno,tokenCount++, strdup(yytext), WHILE);       print_token(yylineno,tokenCount, strdup(yytext), WHILE);    return WHILE;}
{for}                   { insert(&head, yylineno,tokenCount++, strdup(yytext), FOR);         print_token(yylineno,tokenCount, strdup(yytext), FOR);      return FOR;}
{function}              { insert(&head, yylineno,tokenCount++, strdup(yytext), FUNCTION);    print_token(yylineno,tokenCount, strdup(yytext), FUNCTION); return FUNCTION;}
{return}                { insert(&head, yylineno,tokenCount++, strdup(yytext), RETURN);      print_token(yylineno,tokenCount, strdup(yytext), RETURN);   return RETURN;}
{break}                 { insert(&head, yylineno,tokenCount++, strdup(yytext), BREAK);       print_token(yylineno,tokenCount, strdup(yytext), BREAK);    return BREAK;}
{continue}              { insert(&head, yylineno,tokenCount++, strdup(yytext), CONTINUE);    print_token(yylineno,tokenCount, strdup(yytext), CONTINUE); return CONTINUE;}
{and}                   { insert(&head, yylineno,tokenCount++, strdup(yytext), AND);         print_token(yylineno,tokenCount, strdup(yytext), AND);      return AND;}
{not}                   { insert(&head, yylineno,tokenCount++, strdup(yytext), NOT);         print_token(yylineno,tokenCount, strdup(yytext), NOT);      return NOT;}
{or}                    { insert(&head, yylineno,tokenCount++, strdup(yytext), OR);          print_token(yylineno,tokenCount, strdup(yytext), OR);       return OR;}
{local}                 { insert(&head, yylineno,tokenCount++, strdup(yytext), LOCAL);       print_token(yylineno,tokenCount, strdup(yytext), LOCAL);    return LOCAL;}
{true}                  { insert(&head, yylineno,tokenCount++, strdup(yytext), TRUE);        print_token(yylineno,tokenCount, strdup(yytext), TRUE);     return TRUE;}
{false}                 { insert(&head, yylineno,tokenCount++, strdup(yytext), FALSE);       print_token(yylineno,tokenCount, strdup(yytext), FALSE);    return FALSE;}
{nil}                   { insert(&head, yylineno,tokenCount++, strdup(yytext), NIL);         print_token(yylineno,tokenCount, strdup(yytext), NIL);      return NIL;}

{space}                 {}

{assign}                { insert(&head, yylineno,tokenCount++, strdup(yytext), ASSIGN);       print_token(yylineno,tokenCount, strdup(yytext), ASSIGN);         return ASSIGN; }
{plus}                  { insert(&head, yylineno,tokenCount++, strdup(yytext), PLUS);         print_token(yylineno,tokenCount, strdup(yytext), PLUS);           return PLUS; }
{minus}                 { insert(&head, yylineno,tokenCount++, strdup(yytext), MINUS);        print_token(yylineno,tokenCount, strdup(yytext), MINUS);          return MINUS; }
{multiply}              { insert(&head, yylineno,tokenCount++, strdup(yytext), MULTIPLY);     print_token(yylineno,tokenCount, strdup(yytext), MULTIPLY);       return MULTIPLY; }
{divide}                { insert(&head, yylineno,tokenCount++, strdup(yytext), DIVIDE);       print_token(yylineno,tokenCount, strdup(yytext), DIVIDE);         return DIVIDE; }
{modulo}                { insert(&head, yylineno,tokenCount++, strdup(yytext), MODULO);       print_token(yylineno,tokenCount, strdup(yytext), MODULO);         return MODULO; }
{equals}                { insert(&head, yylineno,tokenCount++, strdup(yytext), EQUALS);       print_token(yylineno,tokenCount, strdup(yytext), EQUALS);         return EQUALS; }
{not_equals}            { insert(&head, yylineno,tokenCount++, strdup(yytext), NOT_EQUALS);   print_token(yylineno,tokenCount, strdup(yytext), NOT_EQUALS);     return NOT_EQUALS; }
{plus_plus}             { insert(&head, yylineno,tokenCount++, strdup(yytext), PLUS_PLUS);    print_token(yylineno,tokenCount, strdup(yytext), PLUS_PLUS);      return PLUS_PLUS; }
{minus_minus}           { insert(&head, yylineno,tokenCount++, strdup(yytext), MINUS_MINUS);  print_token(yylineno,tokenCount, strdup(yytext), MINUS_MINUS);    return MINUS_MINUS; }
{greater_than}          { insert(&head, yylineno,tokenCount++, strdup(yytext), GREATER_THAN); print_token(yylineno,tokenCount, strdup(yytext), GREATER_THAN);   return GREATER_THAN; }
{greater_equal}         { insert(&head, yylineno,tokenCount++, strdup(yytext), GREATER_EQUAL);print_token(yylineno,tokenCount, strdup(yytext), GREATER_EQUAL);  return GREATER_EQUAL; }
{less_than}             { insert(&head, yylineno,tokenCount++, strdup(yytext), LESS_THAN);    print_token(yylineno,tokenCount, strdup(yytext), LESS_THAN);      return LESS_THAN; }
{less_equal}            { insert(&head, yylineno,tokenCount++, strdup(yytext), LESS_EQUAL);   print_token(yylineno,tokenCount, strdup(yytext), LESS_EQUAL);     return LESS_EQUAL; }

{integer}               { insert(&head, yylineno,tokenCount++, strdup(yytext), INTEGER);      print_token(yylineno,tokenCount, strdup(yytext), INTEGER);        yylval.intVal = atoi(yytext);   return INTEGER; }
{real}                  { insert(&head, yylineno,tokenCount++, strdup(yytext), REAL);         print_token(yylineno,tokenCount, strdup(yytext), REAL);           yylval.realVal = atof(yytext);  return REAL; }


"/*"                    {   start_of_comment  = yylineno;
                            c_slash_count   = 1;
                            BEGIN(C_COMMENT); }
<C_COMMENT>"/*"         {c_slash_count++; }
                        
<C_COMMENT>"*/"         {   
                            c_slash_count--;
                            if(c_slash_count == 0) 
                            {
                                char temp[100];
                                if(yylineno != start_of_comment)
                                {   

                                    sprintf(temp, "%d - %d", start_of_comment, yylineno);
                                    // print_token(start_of_comment,++tokenCount,strdup(temp), BLOCK_COMMENT);
                                }
                                else
                                    {
                                        sprintf(temp, "%d", start_of_comment);
                                        // print_token(start_of_comment,++tokenCount,temp, BLOCK_COMMENT);
                                    }
                                start_of_comment = 0;
                                BEGIN(INITIAL); 
                            }
                        }
<C_COMMENT><<EOF>>  {
                        fprintf(stderr,RED_TEXT"Comment not terminated\n"TEXT_COLOR_RESET);       
                        BEGIN(INITIAL);
                    }
<C_COMMENT>\n           
<C_COMMENT>.     

\"                 { 
                        free(buffer);
                        buffer = malloc(2); 
                        buffer_size = 2; 
                        strcpy(buffer,"\"");
                        BEGIN(STRING_);
                   }
<STRING_>\n         {
                        fprintf(stderr,RED_TEXT"Unterminated string on line %d\n"TEXT_COLOR_RESET, yylineno -1);
                        free(buffer);
                        BEGIN(INITIAL);
                   }
<STRING_><<EOF>>    {
                        fprintf(stderr,RED_TEXT"EOF in string\n"TEXT_COLOR_RESET);      
                        free(buffer);
                        BEGIN(INITIAL);
                   }
<STRING_>[^\\\n"]   {
                        buffer = realloc(buffer, buffer_size+yyleng+1);
                        buffer_size += yyleng;
                        strcat(buffer, yytext);
                   }
<STRING_>\\[^\n]    {
                        buffer = realloc(buffer,buffer_size+1);
                        switch(yytext[yyleng - 1])
                        {
                            case 'b' : buffer[buffer_size - 1] = '\b';  break;
                            case 't' : buffer[buffer_size - 1] = '\t';  break;
                            case 'n' : buffer[buffer_size - 1] = '\n';  break;
                            case 'v' : buffer[buffer_size - 1] = '\v';  break;
                            case 'f' : buffer[buffer_size - 1] = '\f';  break;
                            case 'r' : buffer[buffer_size - 1] = '\r';  break;
                            case '\\': buffer[buffer_size - 1] = '\\'; break;
                            case '\'': buffer[buffer_size - 1] = '\''; break;
                            case '\"': buffer[buffer_size - 1] = '\"'; break;
                            default  :fprintf(stderr,"Illegal escape character %s\n", yytext);   
                            buffer[buffer_size - 1] = yytext[yyleng - 1];
                        }
                        buffer[buffer_size] = '\0';
                        buffer_size += 1;
                   }
<STRING_>\"         {
                        buffer = realloc(buffer, buffer_size+1);
                        buffer_size += 1;
                        strcat(buffer, "\"");
                        insert(&head, yylineno, tokenCount++, strdup(buffer), STRING);
                        print_token(yylineno, tokenCount, strdup(buffer), STRING);
                        
                        BEGIN(INITIAL);
                        return STRING;
                   }


{left_brace}        { insert(&head, yylineno, tokenCount++, strdup(yytext), LEFT_BRACE);        print_token(yylineno,tokenCount, strdup(yytext), LEFT_BRACE);         return LEFT_BRACE; }
{right_brace}       { insert(&head, yylineno, tokenCount++, strdup(yytext), RIGHT_BRACE);       print_token(yylineno,tokenCount, strdup(yytext), RIGHT_BRACE);        return RIGHT_BRACE; }
{left_bracket}      { insert(&head, yylineno, tokenCount++, strdup(yytext), LEFT_BRACKET);      print_token(yylineno,tokenCount, strdup(yytext), LEFT_BRACKET);       return LEFT_BRACKET; }
{right_bracket}     { insert(&head, yylineno, tokenCount++, strdup(yytext), RIGHT_BRACKET);     print_token(yylineno,tokenCount, strdup(yytext), RIGHT_BRACKET);      return RIGHT_BRACKET; }
{left_parenthesis}  { insert(&head, yylineno, tokenCount++, strdup(yytext), LEFT_PARENTHESIS);  print_token(yylineno,tokenCount, strdup(yytext), LEFT_PARENTHESIS);   return LEFT_PARENTHESIS; }
{right_parenthesis} { insert(&head, yylineno, tokenCount++, strdup(yytext), RIGHT_PARENTHESIS); print_token(yylineno,tokenCount, strdup(yytext), RIGHT_PARENTHESIS);  return RIGHT_PARENTHESIS; }
{semicolon}         { insert(&head, yylineno, tokenCount++, strdup(yytext), SEMICOLON);         print_token(yylineno,tokenCount, strdup(yytext), SEMICOLON);          return SEMICOLON; }
{comma}             { insert(&head, yylineno, tokenCount++, strdup(yytext), COMMA);             print_token(yylineno,tokenCount, strdup(yytext), COMMA);              return COMMA; }
{fullstop}          { insert(&head, yylineno, tokenCount++, strdup(yytext), FULLSTOP);          print_token(yylineno,tokenCount, strdup(yytext), FULLSTOP);           return FULLSTOP; }
{colon}             { insert(&head, yylineno, tokenCount++, strdup(yytext), COLON);             print_token(yylineno,tokenCount, strdup(yytext), COLON);              return COLON; }
{double_fullstop}   { insert(&head, yylineno, tokenCount++, strdup(yytext), DOUBLE_FULLSTOP);   print_token(yylineno,tokenCount, strdup(yytext), DOUBLE_FULLSTOP);    return DOUBLE_FULLSTOP; }
{double_colon}      { insert(&head, yylineno, tokenCount++, strdup(yytext), DOUBLE_COLON);      print_token(yylineno,tokenCount, strdup(yytext), DOUBLE_COLON);       return DOUBLE_COLON; }

{id}                { insert(&head, yylineno,tokenCount++, strdup(yytext), ID); print_token(yylineno,tokenCount, strdup(yytext), ID);   yylval.stringVal = strdup(yytext);  return ID; }
{line_comment}      { 
    // print_token(yylineno,++tokenCount, "", LINE_COMMENT); 
                    }
{unknown_token}     { printf("Found Undefined Token: %s in line %d\n", strdup(yytext), yylineno); }

%%

//List insertion
void insert(alpha_token_t** head, int lineNo, int tokenNo, char* token_content, enum yytokentype token_category)
{
    alpha_token_t* new_node = (alpha_token_t*) malloc(sizeof(alpha_token_t));
    alpha_token_t* last = *head;
	new_node->lineNo = lineNo;
	new_node->tokenNo = tokenNo;
	new_node->token_content = token_content;
	new_node->token_category = token_category - 258;
	new_node->next = NULL;
    
    if(*head == NULL)
        *head = new_node;
    else
    {
        while(last->next != NULL)
        last = last->next;
        last->next = new_node;
    }

    return ;
}

void print_token(int lineNo, int tokenNo, char* token_content, enum yytokentype token_category) 
{
    return;
    switch(token_category)
    {
        //Integer case 
        case 30:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t%d\t\t%s <-integer\n", lineNo, tokenNo-1, token_content, "CONST_INT", atoi(strdup(token_content)), token_strings[token_category - 258]);
            break;
        //Real case
        case 31:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t%f\t\t%s <-real\n", lineNo, tokenNo-1, token_content, "CONST_REAL", atof(strdup(token_content)), token_strings[token_category - 258]);
            break;
        //String case
        case 32:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t\"%s\"\t\t%s <-char*\n", lineNo, tokenNo-1, token_content, "STRING", token_content, token_strings[token_category - 258]);
            break;
        //Keywords
        case 1 ... 15:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t%s <-enumarated\n", lineNo, tokenNo - 1, token_content, "KEYWORD", token_strings[token_category - 258]);
            break;
        //Operators
        case 16 ... 29:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t%s <-enumarated\n", lineNo, tokenNo - 1, token_content, "OPERATOR", token_strings[token_category - 258]);
            break;
        //Punctuation
        case 35 ... 46:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t%s <-enumarated\n", lineNo, tokenNo - 1, token_content, "PANCTUATION", token_strings[token_category - 258]);
            break;
        //Id case
        case 47:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t\"%s\"\t\t%s <-char*\n", lineNo, tokenNo-1, token_content, "ID", token_content, token_strings[token_category - 258]);
            break;
            
        //Everything else
        default:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s <-enumarated\n", lineNo, tokenNo-1, token_content, token_strings[token_category - 258]);
            break;
    }
}

void print_list(alpha_token_t* head) 
{
    alpha_token_t* current = head;
    while (current != NULL) 
    {
        print_token(current->lineNo, current->tokenNo, current->token_content, current->token_category+1);
        // printf("#%d:%-10s#%d%-8s\"%s\"\t\t%s\n", current->lineNo,"", current->tokenNo,"", current->token_content, token_strings[current->token_category]);
        current = current->next;
    }
}