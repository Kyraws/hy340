#include "./lib/quad.h"

extern const char *token_strings[];
int formalArg_Offset;
int functionLocal_Offset;
unsigned int programVar_Offset;

unsigned total = 1;
quad *quads = (quad *)0;
unsigned int currQuad = 1;
expr *true_e;
expr *false_e;
expr *plusone_e;

char iopcode_name[26][20] = {"assign", "add", "sub", "mul", "div", "mod", "uminus", "and", "or", "not", "if_eq", "if_noteq",
                             "if_lesseq", "if_greatereq", "if_less", "if_greater", "call", "param", "ret", "getretval",
                             "funcstart", "funcend", "tablecreate", "tablegetelem", "tablesetelem", "jump"};


// Dwsmena aptis diafaneies (pithanos swsta)
void emit(iopcode op, expr *result, expr *arg1, expr *arg2, unsigned int label, unsigned int line)
{
    if (currQuad == total)
    {
        expand();
    }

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
    quad *p = (quad *)malloc(NEW_SIZE);
    if (quads)
    {
        memcpy(p, quads, CURR_SIZE);
        free(quads);
    }
    quads = p;
    total += EXPAND_SIZE;
}
//---------------------Dika mas(sigoyra oxi swsta)-----------------
unsigned int tempcounter = 0;

char *newtempname()
{
    // Epikyndoooooooooooooooooooooooooooooooooooooooos
    char *name = malloc((2 + tempcounter) * sizeof(char));
    sprintf(name, "^%d", tempcounter);
    tempcounter++;
    return name;
}

void resettemp()
{
    tempcounter = 0;
}

SymTableEntry *newtemp(int scope, int line)
{
    char *name = newtempname();
    SymTableEntry *symbol = SymTable_lookup(name, scope);
    if (symbol == NULL)
    {
        SymTable_insert(name, scope, line, LOCALVAR, 1);
        symbol = SymTable_lookup(name, scope);
    }
    else
    {
        return symbol;
    }
}

expr *create_new_expression(expr_t type, SymTableEntry *symbol, expr *index, double numConst, char *strConst, unsigned int boolConst)
{
    SymTableEntry *new_symbol = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    new_symbol = symbol;
    expr *new_expr = (expr *)malloc(sizeof(expr));
    new_expr->type = type;
    new_expr->symbol = new_symbol;
    new_expr->index = index;
    new_expr->numConst = numConst;
    new_expr->strConst = strConst;
    new_expr->boolConst = boolConst;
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

int curr_Scopespace()
{
    return 1;
}

void reset_FormalArgsOffset()
{
    formalArg_Offset = 0;
}

void reset_FunctionLocalsOffset()
{
    functionLocal_Offset = 0;
}

unsigned next_quad_label()
{
    return currQuad;
}

unsigned int mergelist(int l1, int l2)
{
    if (!l1)
        return l2;

    if (!l2)
        return l1;

    int i = l1;
    while (quads[i].label)
    {
        i = quads[i].label;
    }

    quads[i].label = l2;

    return l1;
}
void patch_list(int list, int label)
{

    while (list)
    {
        int next = quads[list].label;
        quads[list].label = label;
        list = next;
    }
}

void patch_label(unsigned quad_no, unsigned label)
{
    assert(quad_no < currQuad);
    quads[quad_no].label = label;
}

void make_stmt(stmt_t *s)
{
    s = (stmt_t *)malloc(sizeof(stmt_t));
    s->breakList = s->continueList = 0;
}

int new_list(int i)
{
    if (currQuad == total)
    {
        expand();
    }
    quads[i].label = 0;
    return i;
}

void restore_curr_scopeOffset(unsigned int Offset)
{
    switch (curr_Scopespace())
    {
    case PROGRAM_VAR:
        programVar_Offset = Offset;
        break;
    case FUNCTION_LOCAL_VAR:
        functionLocal_Offset = Offset;
        break;
    case FORMAL_ARGUMENT_VAR:
        formalArg_Offset = Offset;
        break;
    default:
        assert(0); // optional
    }
}


int check_if_temp(expr *e)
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
    if (e1 == NULL && e2 == NULL)
    {

        return 0;
    }
    if (op == assign || op == add || op == sub || op == mul || op == div_alpha || op == mod || op == if_lesseq || op == if_less || op == if_greatereq || op == if_greater)
    {
        if ((e1->type == arith_expr_e || e1->type == const_num_e || e1->type == var_e || e1->type == tableitem_e) &&
            (e2->type == arith_expr_e || e2->type == const_num_e || e2->type == var_e || e2->type == tableitem_e))
        {

            return 1;
        }
        else
        {

            return 0;
        }
    }
    else if (op == or || op == and)
    {
        // Tableitems?????
        if ((e1->type == bool_expr_e || e1->type == const_bool_e) &&
            (e2->type == bool_expr_e || e2->type == const_bool_e))
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else if (op == if_eq || op == if_noteq)
    {
        if ((e1->type == arith_expr_e || e1->type == const_num_e || e1->type == var_e || e1->type == tableitem_e || e1->type == const_string_e) &&
            (e2->type == arith_expr_e || e2->type == const_num_e || e2->type == var_e || e2->type == tableitem_e || e2->type == const_string_e))
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else if (e1 != NULL)
    {
        if (op == uminus)
        {
            if (e1->type == arith_expr_e || e1->type == const_num_e || e1->type == var_e || e1->type == tableitem_e)
            {
                return 1;
            }
            else
            {
                return 0;
            }
        }
        else if (op == not )
        {
            if (e1->type == bool_expr_e || e1->type == const_bool_e || e1->type == var_e || e1->type == tableitem_e)
            {
                return 1;
            }
            else
            {
                return 0;
            }
        }
    }
    else
    {
        return 0;
    }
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

char *getargs(expr *arg)
{
    char *temp = malloc(1000 * sizeof(char)); 

    if (arg == NULL)
    {
        sprintf(temp, "%-20s", ""); 
    }
    else if (arg->symbol != NULL)
    {
        if (arg->type == programfunc_e || arg->type == libraryfunc_e)
        {
            snprintf(temp, 21, "%-20s", arg->symbol->value.funcVal->name); 
        }
        else
        {
            snprintf(temp, 21, "%-20s", arg->symbol->value.varVal->name); 
        }
    }

    else if (arg->type == const_bool_e || arg->boolConst == 1 || arg->boolConst == 0)
    {
        if (arg->boolConst)
        {
            strncpy(temp, "true", 20); 
        }
        else
        {
            strncpy(temp, "false", 20); 
        }
    }
    else if (arg->type == const_num_e)
    {
        if ((int)arg->numConst == arg->numConst)
        {
            snprintf(temp, 21, "%-20.0f", arg->numConst); 
        }
        else
        {
            snprintf(temp, 21, "%-20.2f", arg->numConst); 
        }
    }

    else if (arg->type == const_string_e)
    {
        strncpy(temp, arg->strConst, 20); 
    }
    else
    {
        strncpy(temp, "(null)", 20); 
    }

    return temp;
}

void printquads()
{
    int i = 1;

    printf("%-20s", "QuadNo");
    printf("%-20s", "OpCode");
    printf("%-20s", "Result");
    printf("%-20s", "Arg1");
    printf("%-20s", "Arg2");
    printf("%-20s", "Label");
    printf("%-20s\n", "Line");
    printf("----------------------------------------------------------------------------------------------------------------------------\n");
    while (i < currQuad)
    {
        printf("%-20d", i);
        printf("%-20s", iopcode_name[quads[i].op]);
        printf("%-20s", getargs(quads[i].result));
        printf("%-20s", getargs(quads[i].arg1));
        printf("%-20s", getargs(quads[i].arg2));
        if (quads[i].op == jump || quads[i].op == if_eq || quads[i].op == if_noteq || quads[i].op == if_less || quads[i].op == if_lesseq || quads[i].op == if_greater || quads[i].op == if_greatereq)
            printf("%-20d", quads[i].label);
        else
            printf("%-20s", "");
        printf("%d\n", quads[i].line);
        i++;
    }
    printf("----------------------------------------------------------------------------------------------------------------------------\n");
}

void writequads()
{
    int i = 1;
    FILE *quad_file;

    quad_file = fopen("quads.txt", "w");
    if (!quad_file)
    {
        fprintf(stderr, "\nCannot create quad file\n");
        exit(1);
    }

    fprintf(quad_file, "%-20s", "QuadNo");
    fprintf(quad_file, "%-20s", "OpCode");
    fprintf(quad_file, "%-20s", "Result");
    fprintf(quad_file, "%-20s", "Arg1");
    fprintf(quad_file, "%-20s", "Arg2");
    fprintf(quad_file, "%-20s", "Label");
    fprintf(quad_file, "%-20s\n", "Line");
    fprintf(quad_file, "----------------------------------------------------------------------------------------------------------------------------\n");
    // printf("QuadNo\t\tOpCode\t\tResult\t\tArg1\t\tArg2\t\tLabel\t\tLine\n");
    while (i < currQuad)
    {
        fprintf(quad_file, "%-20d", i);
        fprintf(quad_file, "%-20s", iopcode_name[quads[i].op]);
        fprintf(quad_file, "%-20s", getargs(quads[i].result));
        fprintf(quad_file, "%-20s", getargs(quads[i].arg1));
        fprintf(quad_file, "%-20s", getargs(quads[i].arg2));

        if (quads[i].op == jump || quads[i].op == if_eq || quads[i].op == if_noteq || quads[i].op == if_less || quads[i].op == if_lesseq || quads[i].op == if_greater || quads[i].op == if_greatereq || quads[i].op == ret)
            fprintf(quad_file, "%-20d", quads[i].label);
        else
            fprintf(quad_file, "%-20s", " ");
        fprintf(quad_file, "%d\n", quads[i].line);
        i++;
    }
    fprintf(quad_file, "----------------------------------------------------------------------------------------------------------------------------\n");
    fclose(quad_file);
}



