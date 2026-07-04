#include "./lib/quad.h"

extern const char *token_strings[];
unsigned total = 1;
unsigned int currQuad = 1;


quad *quads = (quad *)0;
expr *true_e;
expr *false_e;
expr *plusone_e;

const char iopcode_name[26][20] = {"assign", "add", "sub", "mul", "div", "mod", "uminus", "and", "or", "not", "if_eq", "if_noteq",
                             "if_lesseq", "if_greatereq", "if_less", "if_greater", "call", "param", "ret", "getretval",
                             "funcstart", "funcend", "tablecreate", "tablegetelem", "tablesetelem", "jump"};



// Dwsmena aptis diafaneies (pithanos swsta)
void emit(iopcode op, expr *result, expr *arg1, expr *arg2, unsigned int label, unsigned int line)
{
    if(currQuad == total) expand();
    
    quad *p = quads + currQuad++;
    p->op = op;
    p->arg1 = arg1;
    p->arg2 = arg2;
    p->result = result;
    p->label = label;
    p->line = line;

    return;
}

void expand()
{
    assert(total == currQuad);
    quad *p = (quad *) malloc(NEW_SIZE);
    if(quads)
    {
        memcpy(p, quads, CURR_SIZE);
        free(quads);
    }

    quads = p;
    total += EXPAND_SIZE;
}
//---------------------Dika mas(sigoyra oxi swsta)-----------------
unsigned int tempcounter = 0;

char *new_temp_name()
{
    char *name = malloc((2 + tempcounter) * sizeof(char));
    
    sprintf(name, "^%d", tempcounter);
    tempcounter++;

    return name;
}

void reset_temp() { tempcounter = 0; }

SymTableEntry *new_temp(int scope, int line)
{
    char *name = new_temp_name();
    SymTableEntry *symbol = SymTable_lookup(name, scope);
    
    if (symbol == NULL)
    {
        SymTable_insert(name, scope, line, LOCALVAR, 1);
        symbol = SymTable_lookup(name, scope);
    }
    else
       return symbol;
    
        
}

expr *create_new_expression(expr_t type, SymTableEntry *symbol, expr *index, double numConst, char *strConst, unsigned int boolConst)
{
    SymTableEntry *new_symbol = (SymTableEntry *) malloc(sizeof(SymTableEntry));
    expr *new_expr = (expr *) malloc(sizeof(expr));

    new_symbol = symbol;
    new_expr->type = type;
    new_expr->symbol = new_symbol;
    new_expr->index = index;
    new_expr->numConst = numConst;
    new_expr->strConst = strConst;
    new_expr->boolConst = boolConst;
    new_expr->not = 0;
    new_expr->falselist = 0;
    new_expr->truelist = 0;
    new_expr->next = NULL;

    return new_expr;
}

void init_consts()
{
    true_e = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 1);
    false_e = create_new_expression(const_bool_e, NULL, NULL, 0, NULL, 0);
    plusone_e = create_new_expression(const_num_e, NULL, NULL, 1, NULL, 2);
}


unsigned next_quad_label() { return currQuad; }

int merge_list(int list1, int list2)
{
    if(!list1) return list2;
    if(!list2) return list1;
  
    int i = list1;
    
    while (quads[i].label)
        i = quads[i].label;
        //printf("QuadNo %d Label %d\n", i, quads[i].label);
    
    quads[i].label = list2;
    
    return list1;

}

void patch_list(int list, int label)
{
 
    //printf("list %d Label %d\n", list, label);
    
    while (list != 0)
    {
        int next = quads[list].label;
        quads[list].label = label;
        // printf("QuadNo %d Label %d\n", list, quads[list].label);
        list = next;   
    }
}

void patch_label(unsigned quad_no, unsigned label)
{
    assert(quad_no < currQuad);
    quads[quad_no].label = label;
}

stmt_t * make_stmt()
{
    stmt_t * s = (stmt_t *) malloc(sizeof(stmt_t));
    s->breakList = s->continueList = s->returnList = 0;
    return s;
}

int new_list(int i)
{
    if(currQuad == total) expand();
    quads[i].label = 0;
    
    return i;
}


expr *lvalue_expr(SymTableEntry *symbol)
{
    assert(symbol);
    expr *exp = (expr *) malloc(sizeof(expr));
    memset(exp, 0, sizeof(expr));

    exp->next = NULL;
    exp->symbol = symbol;

    switch (symbol->type)
    {
        case USERFUNC:
            exp->type = programfunc_e;
            break;
        case LIBFUNC:
            exp->type = libraryfunc_e;
            break;

        case GLOBAL || LOCALVAR || FORMAL:
            exp->type = var_e;
            break;

        default:
            assert(0);
            break;
    }
    return exp;
}

expr *new_expression(expr_t type)
{
    expr *exp = (expr *) malloc(sizeof(expr));

    memset(exp, 0, sizeof(expr));
    exp->type = type;
    
    return exp;
}

expr *new_expression_constString(char *s)
{
    expr *exp = new_expression(const_string_e);
    
    exp->strConst = strdup(s);

    return exp;
}

// expr *emit_iftableitem(expr *exp)
// {
//     if (exp->type != tableitem_e)
//     {
//         return exp;
//     }
//     else
//     {
//         expr *result = newexpr(var_e);
//         result->symbol = newtemp(exp->type);
//         // emit(tablegetelem, exp, exp->index, result);
//         return result;
//     }
// }

int is_temp_expr(expr *e)
{
    if (e == NULL)
        return 0;

    if (e->symbol == NULL)
        return 0;
    
    if (e->symbol->value.varVal->name[0] == '^')
        return 1;

    return 0;
}

int check_expression(expr *e1, expr *e2, iopcode op)
{
    //printf("e1:%d, \te2:%d\n", e1->type, e2->type); 
    if(e1 == NULL && e2 == NULL)
        return 0;
    
    if(e1->type < 0 || e1->type > 11)
    {
        fprintf(stderr, "Invalid type value parsed\n");
        return 0;
    }

    if(op == assign || op == add || op == sub || op == mul 
    || op == div_alpha || op == mod || op == if_lesseq 
    || op == if_less || op == if_greatereq || op == if_greater)
    {
        if((e1->type == arith_expr_e || e1->type == const_num_e || e1->type == var_e || e1->type == tableitem_e) 
        && (e2->type == arith_expr_e || e2->type == const_num_e || e2->type == var_e || e2->type == tableitem_e))
            return 1;
        else
            return 0;
    }
    else if(op == or || op == and)
    {
        // Tableitems?????
        if((e1->type == bool_expr_e || e1->type == const_bool_e) 
        && (e2->type == bool_expr_e || e2->type == const_bool_e))
            return 1;
        else
            return 0;

    }
    else if(op == if_eq || op == if_noteq)
    {
        if((e1->type == arith_expr_e || e1->type == const_num_e || e1->type == var_e || e1->type == tableitem_e || e1->type == const_string_e) 
        && (e2->type == arith_expr_e || e2->type == const_num_e || e2->type == var_e || e2->type == tableitem_e || e2->type == const_string_e))
            return 1;
        else
            return 0;
    }
    else if(e1 != NULL)
    {
        if(op == uminus)
        {
            if(e1->type == arith_expr_e || e1->type == const_num_e || e1->type == var_e || e1->type == tableitem_e)
                return 1;
            else
                return 0;
        }
        else if(op == not)
        {
            if (e1->type == bool_expr_e || e1->type == const_bool_e || e1->type == var_e || e1->type == tableitem_e)
                return 1;
            else 
                return 0;
        }
    }
    else return 0;    
}

int get_e_type(types type)
{
    if (type == LIBFUNC) 
        return libraryfunc_e;
    else if (type == USERFUNC)
        return programfunc_e;
    else if (type == GLOBAL || type == LOCALVAR || type == FORMAL)
        return var_e;
}

char *print_arg_stuff(expr *arg)
{
    char *temp = malloc(100 * sizeof(char)); // Allocate sufficient space

    if (arg == NULL);
        //Do nothing for empty argument
    else if (arg->symbol != NULL)
    {
        if (arg->type == programfunc_e || arg->type == libraryfunc_e)
            snprintf(temp, 100, " %s", arg->symbol->value.funcVal->name);
        else
            snprintf(temp, 100, " %s", arg->symbol->value.varVal->name);
    }
    else if (arg->type == const_num_e)
        snprintf(temp, 100, " %.0f", arg->numConst);
    else if (arg->type == const_bool_e)
        snprintf(temp, 100, " %s", arg->boolConst ? "'true'" : "'false'");
    else if (arg->type == const_string_e)
        snprintf(temp, 100, " \"%s\"", arg->strConst);
    else
        snprintf(temp, 100, " (null)");

    return temp;
}

/// @brief prints the quads to stdout
void print_quads()
{
    int i = 1;

    printf("%-20s", "QuadNo");
    printf("%-20s", "OpCode");
    printf("%-20s", "Result");
    printf("%-20s", "Arg1");
    printf("%-20s", "Arg2");
    printf("%-20s", "Label");
    printf("%-20s\n", "Line");
    printf("----------------------------------------------------------------------------------------------------------------------------\n\n");
    while (i < currQuad)
    {
        printf("%-20d", i);
        printf("%-20s", iopcode_name[quads[i].op]);
        printf("%-20s", print_arg_stuff(quads[i].result));
        printf("%-20s", print_arg_stuff(quads[i].arg1));
        printf("%-20s", print_arg_stuff(quads[i].arg2));
        if (quads[i].op == jump || quads[i].op == if_eq || quads[i].op == if_noteq || quads[i].op == if_less || quads[i].op == if_lesseq || quads[i].op == if_greater || quads[i].op == if_greatereq)
            printf("%-20d", quads[i].label);
        else
            printf("%-20s", "");
        printf("%d\n", quads[i].line);
        i++;
    }
    printf("\n----------------------------------------------------------------------------------------------------------------------------\n");
}

/// @brief the format is different to print_quads to make it easier to compare with the website's output
void print_quads_to_file()
{
    FILE *out;

    if ((out = fopen("quads.txt", "w+")) == NULL)
    {
        fprintf(stderr, "\nYou done goofed\n");
        exit(EXIT_FAILURE);
    }
     else
    { 
        int i = 1;

        fprintf(out, "------------------------------------------------\n\n");
        while (i < currQuad)
        {
            fprintf(out, "%d: %s", i, iopcode_name[quads[i].op]);
            fprintf(out, "%s", print_arg_stuff(quads[i].result));
            fprintf(out, "%s", print_arg_stuff(quads[i].arg1));
            fprintf(out, "%s", print_arg_stuff(quads[i].arg2));
            
            //if (quads[i].op == jump || quads[i].op == if_eq || quads[i].op == if_noteq || quads[i].op == if_less || quads[i].op == if_lesseq || quads[i].op == if_greater || quads[i].op == if_greatereq || quads[i].op == ret)
            //Error sigoura 8a gamhsei kati auto to if sto mellon
            if(quads[i].label != 0)
                fprintf(out, " %d", quads[i].label);
            
            fprintf(out, " [line %d]\n", quads[i].line);
            
            i++;
        }
        fprintf(out, "\n------------------------------------------------");
    }
    fclose(out);
}