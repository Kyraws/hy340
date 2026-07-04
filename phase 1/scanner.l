%{
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "token.h"

#define YY_DECL int alpha_yylex(void* yylval)

struct alpha_token_t {
	int lineNo; //Line number
	int tokenNo; //Token count number
	char* token_content; //Token content
	enum token_enumerator token_category; //Category of the token
	struct alpha_token_t* next; //List pointer to next token
};
//Typedef for the token struct
typedef struct alpha_token_t alpha_token_t;

alpha_token_t *head=NULL;
void insert(alpha_token_t** head, int lineNo, int tokenNo, char* token_content, enum token_enumerator token_category);
void print_token(int lineNo, int tokenNo, char* token_content, enum token_enumerator token_category) ;
void print_list(alpha_token_t* head);

int tokenCount = 1; // universal token counter
char *buffer      = NULL;
int  buffer_size  = 0;
int start_of_comment = 0;

%}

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

space       [\r \t\v] 
newline     \n 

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

id          [a-zA-Z][a-zA-Z_0-9]* 

line_comment    "//"[^\n\r]*
%x C_COMMENT
%x STRING

unknown_token .
/*** Rules section ***/
%%
{if}                    {insert(&head, yylineno,tokenCount++, strdup(yytext), IF_TOKEN);       print_token(yylineno,tokenCount, strdup(yytext), IF_TOKEN);}
{else}                  {insert(&head, yylineno,tokenCount++, strdup(yytext), ELSE_TOKEN);   print_token(yylineno,tokenCount, strdup(yytext), ELSE_TOKEN);}
{while}                 {insert(&head, yylineno,tokenCount++, strdup(yytext), WHILE_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), WHILE_TOKEN);}
{for}                   {insert(&head, yylineno,tokenCount++, strdup(yytext), FOR_TOKEN);  print_token(yylineno,tokenCount, strdup(yytext), FOR_TOKEN);}
{function}              {insert(&head, yylineno,tokenCount++, strdup(yytext), FUNCTION_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), FUNCTION_TOKEN);}
{return}                {insert(&head, yylineno,tokenCount++, strdup(yytext), RETURN_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), RETURN_TOKEN);}
{break}                 {insert(&head, yylineno,tokenCount++, strdup(yytext), BREAK_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), BREAK_TOKEN);}
{continue}              {insert(&head, yylineno,tokenCount++, strdup(yytext), CONTINUE_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), CONTINUE_TOKEN);}
{and}                   {insert(&head, yylineno,tokenCount++, strdup(yytext), AND_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), AND_TOKEN);}
{not}                   {insert(&head, yylineno,tokenCount++, strdup(yytext), NOT_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), NOT_TOKEN);}
{or}                    {insert(&head, yylineno,tokenCount++, strdup(yytext), OR_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), OR_TOKEN);}
{local}                 {insert(&head, yylineno,tokenCount++, strdup(yytext), LOCAL_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), LOCAL_TOKEN);}
{true}                  {insert(&head, yylineno,tokenCount++, strdup(yytext), TRUE_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), TRUE_TOKEN);}
{false}                 {insert(&head, yylineno,tokenCount++, strdup(yytext), FALSE_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), FALSE_TOKEN);}
{nil}                   {insert(&head, yylineno,tokenCount++, strdup(yytext), NIL_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), NIL_TOKEN);}

       

{assign}                { insert(&head, yylineno,tokenCount++, strdup(yytext), ASSIGN_TOKEN);       print_token(yylineno,tokenCount, strdup(yytext), ASSIGN_TOKEN);          }
{plus}                  { insert(&head, yylineno,tokenCount++, strdup(yytext), PLUS_TOKEN);         print_token(yylineno,tokenCount, strdup(yytext), PLUS_TOKEN);                }
{minus}                 { insert(&head, yylineno,tokenCount++, strdup(yytext), MINUS_TOKEN);        print_token(yylineno,tokenCount, strdup(yytext), MINUS_TOKEN);            }
{multiply}              { insert(&head, yylineno,tokenCount++, strdup(yytext), MULTIPLY_TOKEN);     print_token(yylineno,tokenCount, strdup(yytext), MULTIPLY_TOKEN);        }
{divide}                { insert(&head, yylineno,tokenCount++, strdup(yytext), DIVIDE_TOKEN);       print_token(yylineno,tokenCount, strdup(yytext), DIVIDE_TOKEN);          }
{modulo}                { insert(&head, yylineno,tokenCount++, strdup(yytext), MODULO_TOKEN);       print_token(yylineno,tokenCount, strdup(yytext), MODULO_TOKEN);          }
{equals}                { insert(&head, yylineno,tokenCount++, strdup(yytext), EQUALS_TOKEN);       print_token(yylineno,tokenCount, strdup(yytext), EQUALS_TOKEN);          }
{not_equals}            { insert(&head, yylineno,tokenCount++, strdup(yytext), NOT_EQUALS_TOKEN);   print_token(yylineno,tokenCount, strdup(yytext), NOT_EQUALS_TOKEN);      }
{plus_plus}             { insert(&head, yylineno,tokenCount++, strdup(yytext), PLUS_PLUS_TOKEN);    print_token(yylineno,tokenCount, strdup(yytext), PLUS_PLUS_TOKEN);       }
{minus_minus}           { insert(&head, yylineno,tokenCount++, strdup(yytext), MINUS_MINUS_TOKEN);  print_token(yylineno,tokenCount, strdup(yytext), MINUS_MINUS_TOKEN);     }
{greater_than}          { insert(&head, yylineno,tokenCount++, strdup(yytext), GREATER_THAN_TOKEN); print_token(yylineno,tokenCount, strdup(yytext), GREATER_THAN_TOKEN);    }
{greater_equal}         { insert(&head, yylineno,tokenCount++, strdup(yytext), GREATER_EQUAL_TOKEN);print_token(yylineno,tokenCount, strdup(yytext), GREATER_EQUAL_TOKEN);       }
{less_than}             { insert(&head, yylineno,tokenCount++, strdup(yytext), LESS_THAN_TOKEN);    print_token(yylineno,tokenCount, strdup(yytext), LESS_THAN_TOKEN);           }
{less_equal}            { insert(&head, yylineno,tokenCount++, strdup(yytext), LESS_EQUAL_TOKEN);   print_token(yylineno,tokenCount, strdup(yytext), LESS_EQUAL_TOKEN);          }

{integer}               {insert(&head, yylineno,tokenCount++, strdup(yytext), INTEGER_TOKEN);print_token(yylineno,tokenCount, strdup(yytext), INTEGER_TOKEN);}
{real}                  {insert(&head, yylineno,tokenCount++, strdup(yytext), REAL_TOKEN);print_token(yylineno,tokenCount, strdup(yytext), REAL_TOKEN);}


"/*"                    {   start_of_comment  = yylineno;
                            BEGIN(C_COMMENT); }
<C_COMMENT>"*/"         {   char temp[100];
                            if(yylineno != start_of_comment)
                            {   
                                
                                sprintf(temp, "%d - %d", start_of_comment, yylineno);
                                print_token(start_of_comment,++tokenCount,strdup(temp), BLOCK_COMMENT_TOKEN);
                            }
                            else
                                {
                                    sprintf(temp, "%d", start_of_comment);
                                    print_token(start_of_comment,++tokenCount,temp, BLOCK_COMMENT_TOKEN);
                                }
                            start_of_comment = 0;
                            BEGIN(INITIAL); }
<C_COMMENT>\n           
<C_COMMENT>.     

\"                 { 
                     buffer      = malloc(1); 
                     buffer_size = 1; strcpy(buffer,"");
                     BEGIN(STRING);
                   }
<STRING>\n         {
                      perror("Unterminated string");       
                      free(buffer);
                      BEGIN(INITIAL);
                   }
<STRING><<EOF>>    {
                      perror("EOF in string");       
                      free(buffer);
                      BEGIN(INITIAL);
                   }
<STRING>[^\\\n"]   {
                     buffer = realloc(buffer,buffer_size+yyleng+1);
                     buffer_size += yyleng;
                     strcat(buffer,yytext);
                   }
<STRING>\\\n       /* ignore this */
<STRING>\\[^\n]    {
                     buffer = realloc(buffer,buffer_size+1);
                     switch(yytext[yyleng-1]){
                     case 'b' : buffer[buffer_size-1] = '\b';  break;
                     case 't' : buffer[buffer_size-1] = '\t';  break;
                     case 'n' : buffer[buffer_size-1] = '\n';  break;
                     case 'v' : buffer[buffer_size-1] = '\v';  break;
                     case 'f' : buffer[buffer_size-1] = '\f';  break;
                     case 'r' : buffer[buffer_size-1] = '\r';  break;
                     default  : buffer[buffer_size-1] = yytext[yyleng-1];
                     }
                     buffer[buffer_size] = '\0';
                     buffer_size += 1;
                   }
<STRING>\"         {
                     insert(&head, yylineno,tokenCount++, strdup(buffer), STRING_TOKEN);
                     print_token(yylineno,tokenCount,strdup(buffer),STRING_TOKEN);
                     free(buffer);
                     BEGIN(INITIAL);
                   }

{space}             { /* ignore this */ }
{newline}           { /* ignore this */ }

{left_brace}        { insert(&head, yylineno, tokenCount++, strdup(yytext), LEFT_BRACE_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),LEFT_BRACE_TOKEN);}
{right_brace}       {insert(&head, yylineno, tokenCount++, strdup(yytext), RIGHT_BRACE_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),RIGHT_BRACE_TOKEN);}
{left_bracket}      {insert(&head, yylineno, tokenCount++, strdup(yytext),  LEFT_BRACKET_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),LEFT_BRACKET_TOKEN);}
{right_bracket}     {insert(&head, yylineno, tokenCount++, strdup(yytext),  RIGHT_BRACKET_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),RIGHT_BRACKET_TOKEN);}
{left_parenthesis}  {insert(&head, yylineno, tokenCount++, strdup(yytext), LEFT_PARENTHESIS_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),LEFT_PARENTHESIS_TOKEN);}
{right_parenthesis} {insert(&head, yylineno, tokenCount++, strdup(yytext), RIGHT_PARENTHESIS_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),RIGHT_PARENTHESIS_TOKEN);}
{semicolon}         {insert(&head, yylineno, tokenCount++, strdup(yytext), SEMICOLON_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),SEMICOLON_TOKEN);}
{comma}             {insert(&head, yylineno, tokenCount++, strdup(yytext), COMMA_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),COMMA_TOKEN);}
{fullstop}          {insert(&head, yylineno, tokenCount++, strdup(yytext), FULLSTOP_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),FULLSTOP_TOKEN);}
{colon}             {insert(&head, yylineno, tokenCount++, strdup(yytext), COLON_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),COLON_TOKEN);}
{double_fullstop}   {insert(&head, yylineno, tokenCount++, strdup(yytext), DOUBLE_FULLSTOP_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),DOUBLE_FULLSTOP_TOKEN);}
{double_colon}      {insert(&head, yylineno, tokenCount++, strdup(yytext), DOUBLE_COLON_TOKEN);print_token(yylineno,tokenCount,strdup(yytext),DOUBLE_COLON_TOKEN);}

{id}                {insert(&head, yylineno,tokenCount++, strdup(yytext), ID_TOKEN);print_token(yylineno,tokenCount, strdup(yytext), ID_TOKEN);}
{line_comment}      {print_token(yylineno,++tokenCount, "", LINE_COMMENT_TOKEN); }
{unknown_token}     {printf("Found Undefined Token: %s in line %d\n",strdup(yytext),yylineno);}

%%

//List insertion
void insert(alpha_token_t** head, int lineNo, int tokenNo, char* token_content, enum token_enumerator token_category) {
	alpha_token_t* new_node = (alpha_token_t*) malloc(sizeof(alpha_token_t));
    alpha_token_t* last = *head;
	new_node->lineNo = lineNo;
	new_node->tokenNo = tokenNo;
	new_node->token_content = token_content;
	new_node->token_category = token_category-1;
	new_node->next = NULL;
    if(*head == NULL)
	    {
            *head = new_node;
        }
    else{
        while(last->next != NULL)
            last = last->next;
            last->next = new_node;
    }
   return ;
}

void print_token(int lineNo, int tokenNo, char* token_content, enum token_enumerator token_category) {
    switch(token_category){
        //Integer case 
        case 30:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t%d\t\t%s <-integer\n",lineNo,tokenNo-1,token_content,"CONST_INT",atoi(strdup(token_content)),token_strings[token_category-1]);
            break;
        //Real case
        case 31:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t%f\t\t%s <-real\n", lineNo,tokenNo-1,token_content,"CONST_REAL",atof(strdup(token_content)),token_strings[token_category-1]);
            break;
        //String case
        case 32:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t\"%s\"\t\t%s <-char*\n", lineNo,tokenNo-1,token_content,"STRING",token_content,token_strings[token_category-1]);
            break;
        //Keywords
        case 1 ... 15:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t%s <-enumerated\n",lineNo,tokenNo-1,token_content,"KEYWORD",token_strings[token_category-1]);
            break;
        //Operators
        case 16 ... 29:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t%s <-enumerated\n",lineNo,tokenNo-1,token_content,"OPERATOR",token_strings[token_category-1]);
            break;
        //Punctuation
        case 35 ... 46:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t%s <-enumerated\n",lineNo,tokenNo-1,token_content,"PUNCTUATION",token_strings[token_category-1]);
            break;
        //Id case
        case 47:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s\t\t\"%s\"\t\t%s <-char*\n", lineNo,tokenNo-1,token_content,"ID",token_content,token_strings[token_category-1]);
            break;
            
        //Everything else
        default:
            printf("#%d:\t\t#%d\t\t\"%s\"\t\t%s <-enumerated\n",lineNo,tokenNo-1,token_content,token_strings[token_category-1]);
            break;
    }
}

void print_list(alpha_token_t* head) {
    alpha_token_t* current = head;
    while (current != NULL) {
        print_token(current->lineNo, current->tokenNo, current->token_content, current->token_category+1);
        // printf("#%d:%-10s#%d%-8s\"%s\"\t\t%s\n", current->lineNo,"", current->tokenNo,"", current->token_content, token_strings[current->token_category]);
        current = current->next;
    }
}

/*** C Code section ***/
int main(int argc,char *argv[])
{
    if(argc > 1){
        yyin = fopen(argv[1],"r");
        if(yyin == NULL){
            perror("Error Opening file");
            return -1;
        }
    }
    alpha_yylex(head);
    // print_list(head);
    fclose(yyin);
    yyterminate();
}