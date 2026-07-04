#include "./lib/tcode.h"

extern void create_binary();

char *vmarg_t_strings[] = {
    "label_a",
    "global_a",
    "formal_a",
    "local_a",
    "number_a",
    "string_a",
    "bool_a",
    "nil_a",
    "userfunc_a",
    "libfunc_a",
    "retval_a"};

char *vmopcode_toString[] = {
    "assign_v",
    "add_v",
    "sub_v",
    "mul_v",
    "div_v",
    "mod_v",
    "newtable_v",
    "tablegetelem_v",
    "tablesetelem_v",
    "jump_v",
    "jeq_v",
    "jne_v",
    "jgt_v",
    "jge_v",
    "jlt_v",
    "jle_v",
    "pusharg_v",
    "call_v",
    "funcenter_v",
    "funcexit_v",
    "nop_v"};



unsigned magicnumber = 340200501;
userfunc_t *userfunc_array;
unsigned userfunc_array_size;
unsigned userfunc_curr_size = 0;

unsigned counter;
// Intialise string sizes
char **stringConsts_array;
unsigned stringConsts_array_size = 0;
unsigned stringConsts_curr_size = 0;

// Intialise number sizes
double *numConsts_array;
unsigned numConsts_array_size = 0;
unsigned numConsts_curr_size = 0;
// Initialise libfunc sizes
char **nameLibFuncs_array;
unsigned nameLibFuncs_array_size = 0;
unsigned nameLibFuncs_curr_size = 0;

// Incomplete jumps variables
incomplete_jump *ij_head = (incomplete_jump *)0;
unsigned ij_total = 0;

// Quads
extern quad *quads;

// Initialise instructions
instruction *instructions = (instruction *)0;
unsigned totalInstr = 0;
unsigned currInstr = 0;

// Kinda sus
unsigned consts_newstring(char *s)
{
    if (stringConsts_curr_size == stringConsts_array_size)
        expand_string();

    stringConsts_array[stringConsts_curr_size] = strdup(s);
    return stringConsts_curr_size++;
}

// Edw mporei na exei ginei malakia me tis malloc
void expand_string()
{
    assert(stringConsts_curr_size == stringConsts_array_size);
    char **p = (char **)malloc(EXPAND_SIZE * sizeof +stringConsts_array_size * sizeof(char *));
    if (stringConsts_array)
    {
        memcpy(p, stringConsts_array, stringConsts_curr_size * sizeof(char *));
        free(stringConsts_array);
    }
    stringConsts_array = p;
    stringConsts_array_size += EXPAND_SIZE;
}

unsigned addfunc(SymTableEntry *func)
{
    if (userfunc_curr_size == userfunc_array_size)
        expand_userfunc();

    userfunc_array[userfunc_curr_size].id = func->value.funcVal->name;
    userfunc_array[userfunc_curr_size].address = func->taddress;
    // TODO locals??????????????????
    return userfunc_curr_size++;
}


void expand_userfunc()
{
    assert(userfunc_curr_size == userfunc_array_size);
    userfunc_t *p = (userfunc_t *)malloc(EXPAND_SIZE * sizeof +userfunc_array_size * sizeof(userfunc_t *));
    if (userfunc_array)
    {
        memcpy(p, userfunc_array, userfunc_array_size * sizeof(char *));
        free(userfunc_array);
    }
    userfunc_array = p;
    userfunc_array_size += EXPAND_SIZE;
}

unsigned consts_newnumber(double n)
{
    if (numConsts_curr_size == numConsts_array_size)
        expand_numbers();
    numConsts_array[numConsts_curr_size] = n;
    return numConsts_curr_size++;
}

void expand_numbers()
{
    assert(numConsts_curr_size == numConsts_array_size);
    double *p = (double *)malloc(EXPAND_SIZE);
    if (numConsts_array)
    {
        memcpy(p, numConsts_array, numConsts_curr_size);
        free(numConsts_array);
    }
    numConsts_array = p;
    numConsts_array_size += EXPAND_SIZE;
}

unsigned libfuncs_newused(char *s)
{
    if (nameLibFuncs_curr_size == nameLibFuncs_array_size)
        expand_libfunc();

    nameLibFuncs_array[nameLibFuncs_curr_size] = strdup(s);
    return nameLibFuncs_curr_size++;
}
// Edw mporei na exei ginei malakia me tis malloc
void expand_libfunc()
{
    assert(nameLibFuncs_curr_size == nameLibFuncs_array_size);
    char **p = (char **)malloc(EXPAND_SIZE * sizeof +nameLibFuncs_array_size * sizeof(char *));
    if (nameLibFuncs_array)
    {
        memcpy(p, nameLibFuncs_array, nameLibFuncs_curr_size * sizeof(char *));
        free(nameLibFuncs_array);
    }
    nameLibFuncs_array = p;
    nameLibFuncs_array_size += EXPAND_SIZE;
}

void make_operand(expr *e, vmarg *arg)
{
    if (e != NULL)
    {
        switch (e->type)
        {
        case var_e:
        case tableitem_e:
        case arith_expr_e:
        case bool_expr_e:
        case assign_expr_e:
        case newtable_e:
        {
            assert(e->symbol);
            arg->val = e->symbol->offset;
            switch (e->symbol->space)
            {
            case programvar:
                arg->type = global_a;
                break;
            case functionlocal:
                arg->type = local_a;
                break;
            case formalarg:
                arg->type = formal_a;
                break;
            default:
                assert(0);
            }
            break;
        }
        case const_bool_e:
        {
            arg->val = e->boolConst;
            arg->type = bool_a;
            break;
        }
        case const_string_e:
        {
            arg->val = consts_newstring(e->strConst);
            arg->type = string_a;
            break;
        }
        case const_num_e:
        {
            arg->val = consts_newnumber(e->numConst);
            arg->type = number_a;
            break;
        }
        case nil_e:
        {
            arg->type = nil_a;
            break;
        }
        case programfunc_e:
        {
            arg->type = userfunc_a;
            arg->val = e->symbol->taddress; // Poy einai aytooo?
            break;
        }
        case libraryfunc_e:
        {
            arg->type = userfunc_a;
            arg->val = libfuncs_newused(e->symbol->value.funcVal->name); // Could go wrong
            break;
        }
        default:
            assert(0);
        }
    }
}

void generate_tcode()
{
    printf("Start phase 4\n");
    generate_quads();
    patch_incomplete_jumps();
    print_tcode();
    create_binary();
}

void make_numberoperand(vmarg *arg, double val)
{

    arg->val = consts_newnumber(val);
    arg->type = number_a;
}

void make_booloperand(vmarg *arg, unsigned val)
{
    arg->val = val;
    arg->type = bool_a;
}

void make_retvaloperand(vmarg *arg)
{

    arg->type = retval_a;
}

void patch_incomplete_jumps()
{
    printf("patch incomplete jump\n");
    incomplete_jump *temp = ij_head;
    while (temp != NULL)
    {
        if (temp->iaddress == next_quad_label())
        {
            instructions[temp->instrNo].result.val = nextinstructionlabel(); // Allakse to eee
        }
        else
        {
            instructions[temp->instrNo].result.val = quads[temp->iaddress].taddress;
        }
        temp = temp->next;
    }
}
void add_incomplete_jump(unsigned insrtNo, unsigned iaddress)
{ // alakse ligo
    printf("Add incomplete jump\n");
    incomplete_jump *tmp;
    if (ij_head == NULL)
    {
        ij_head = malloc(sizeof(incomplete_jump));
        ij_head->next = NULL;
        ij_head->instrNo = insrtNo;
        ij_head->iaddress = iaddress;
    }
    else
    {
        tmp = malloc(sizeof(incomplete_jump));
        tmp->next = ij_head;
        tmp->instrNo = insrtNo;
        tmp->iaddress = iaddress;

        ij_head = tmp;
    }
    ++ij_total;
}

unsigned nextinstructionlabel()
{
    return currInstr;
}

void generate(vmopcode op, quad *q)
{
    printf("generate normal \n");
    instruction *t = (instruction *)malloc(sizeof(instruction));
    t->opcode = op;
    t->srcLine = q->line;
    q->taddress = nextinstructionlabel();

    make_operand(q->arg1, &(t->arg1));
    make_operand(q->arg2, &(t->arg2));
    make_operand(q->result, &(t->result));
    emitInstr(t);
}
void generate_relational(vmopcode op, quad *q)
{
    instruction *t = (instruction *)malloc(sizeof(instruction));
    t->opcode = op;
    if (op != jump_v)
    {
        make_operand(q->arg1, &(t->arg1));
        make_operand(q->arg2, &(t->arg2));
    }

    t->result.type = label_a;
    if (q->label < counter)
    {
        t->result.val = quads[q->label].taddress; // Edw paizei thema den exoyme times apthn prohgoymenh fash
    }
    else
    {
        add_incomplete_jump(nextinstructionlabel(), q->label);
    }
    q->taddress = nextinstructionlabel();
    t->srcLine = q->line;
    emitInstr(t);
    printf("generate relational \n");
}
void emitInstr(instruction *t)
{ // Kai edwwww
    printf("Emit instruction \n");
    if (currInstr == totalInstr)
    {
        instructions_expand();
    }
    instruction *i = instructions + currInstr++;
    i->opcode = t->opcode;
    i->result = t->result;
    i->arg1 = t->arg1;
    i->arg2 = t->arg2;
    i->srcLine = t->srcLine;
}

void instructions_expand()
{
    printf("expand instruction \n");
    assert(totalInstr == currInstr);
    instruction *p = (instruction *)malloc(EXPAND_SIZE);
    if (instructions)
    {
        memcpy(p, instructions, currInstr);
        free(instructions);
    }
    instructions = p;
    totalInstr += EXPAND_SIZE;
}

void generate_ASSIGN(quad *quad)
{
    printf("Mpkha generate assign\n\n");
    generate(assign_v, quad);
}
void generate_ADD(quad *quad)
{
    printf("Mpkha generate add\n\n");
    generate(add_v, quad);
}
void generate_SUB(quad *quad)
{
    printf("Mpkha generate sub\n\n");
    generate(sub_v, quad);
}
void generate_MUL(quad *quad)
{
    printf("Mpkha generate mul\n\n");
    generate(mul_v, quad);
}
void generate_DIV(quad *quad)
{
    printf("Mpkha generate div_alpha\n\n");
    generate(div_v, quad);
}
void generate_MOD(quad *quad)
{
    printf("Mpkha generate mod\n\n");
    generate(mod_v, quad);
}
void generate_UMINUS(quad *quad)
{
    printf("Mpkha generate UMINUS\n\n");
    generate(mul_v, quad);
} // thelei mul_v me -1
void generate_NEWTABLE(quad *quad)
{
    printf("Mpkha generate newtable_v\n\n");
    generate(newtable_v, quad);
}
void generate_TABLEGETELEM(quad *quad)
{
    printf("Mpkha generate tablegetelem\n\n");
    generate(tablegetelem_v, quad);
}
void generate_TABLESETELEM(quad *quad)
{
    printf("Mpkha generate tablesetelem\n\n");
    generate(tablesetelem_v, quad);
}
void generate_JUMP(quad *quad)
{
    printf("Mpkha generate jump\n\n");
    generate_relational(jump_v, quad);
}
void generate_IF_EQ(quad *quad)
{
    printf("Mpkha generate if_eq\n\n");
    generate_relational(jeq_v, quad);
}
void generate_IF_NOTEQ(quad *quad)
{
    printf("Mpkha generate if_noteq\n\n");
    generate_relational(jne_v, quad);
}
void generate_IF_LESS(quad *quad)
{
    printf("Mpkha generate if_less\n\n");
    generate_relational(jlt_v, quad);
}
void generate_IF_LESSEQ(quad *quad)
{
    printf("Mpkha generate if_lesseq\n\n");
    generate_relational(jle_v, quad);
}
void generate_IF_GREATER(quad *quad)
{
    printf("Mpkha generate if_greater\n\n");
    generate_relational(jgt_v, quad);
}
void generate_IF_GREATEREQ(quad *quad)
{
    printf("Mpkha generate if_greatereq\n\n");
    generate_relational(jge_v, quad);
}

void generate_PARAM(quad *quad)
{
    printf("Mpkha generate param\n\n");
    instruction *p = (instruction *)malloc(EXPAND_SIZE);
    quad->taddress = nextinstructionlabel();
    p->opcode = pusharg_v;
    p->srcLine = quad->line;
    make_operand(quad->arg1, &(p->result));
    emitInstr(p);
} // Special case xwris generate

void generate_CALL(quad *quad)
{
    printf("Mpkha generate call\n\n");
    instruction *p = (instruction *)malloc(EXPAND_SIZE);
    quad->taddress = nextinstructionlabel();
    p->opcode = call_v;
    p->srcLine = quad->line;
    make_operand(quad->result, &(p->result));
    emitInstr(p);
} // Special case xwris generate

void generate_GETRETVAL(quad *quad)
{
    printf("Mpkha generate getretval\n\n");
    instruction *p = (instruction *)malloc(EXPAND_SIZE);
    quad->taddress = nextinstructionlabel();
    p->opcode = assign_v;
    make_operand(quad->result, &(p->result)); // TODO mporei na einai anapoda ta arg1 result :)
    make_retvaloperand(&(p->result));
    emitInstr(p);
} // Special case xwris generate

void generate_FUNCSTART(quad *quad)
{
    printf("Mpkha generate funcstart\n\n");
    SymTableEntry *f = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    f = quad->result->symbol;
    f->taddress = nextinstructionlabel();
    quad->taddress = nextinstructionlabel();

    addfunc(f);
    // push_func(f); MAYBEEEEE TODO

    instruction *p = (instruction *)malloc(EXPAND_SIZE);
    p->opcode = funcenter_v;
    p->srcLine = quad->line;
    make_operand(quad->result, &(p->result));
    emitInstr(p);
} // Special case xwris generate

void generate_FUNCEND(quad *quad)
{
    printf("Mpkha generate funcend\n\n");
    // f = pop_func(); MAYBEEEEE TODO
    // backpatch_returnlist(nextinstructionlabel());
    SymTableEntry *f = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    f = quad->result->symbol;
    f->taddress = nextinstructionlabel();
    quad->taddress = nextinstructionlabel();

    instruction *p = (instruction *)malloc(EXPAND_SIZE);
    p->opcode = funcexit_v;
    p->srcLine = quad->line;
    make_operand(quad->result, &(p->result));
    emitInstr(p);
} // Special case xwris generate

void generate_RETURN(quad *quad)
{
    printf("Mpkha generate ret\n\n");
    quad->taddress = nextinstructionlabel();
    instruction *p = (instruction *)malloc(EXPAND_SIZE);
    p->opcode = assign_v;
    p->srcLine = quad->line;
    make_retvaloperand(&(p->result));
    make_operand(quad->result, &(p->arg1));
    emitInstr(p);

    // SymTableEntry *f = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    // f = top();

    // TODO uparxei periptwsh h return na spaei se ret kai jump kai to returnlist den xreiazetai
} // Special case xwris generate

void generate_NOT(quad *quad)
{
    printf("Mpkha generate not\n\n");
    // generate(not, quad);
} // Special case xwris generate

void generate_OR(quad *quad)
{
    printf("Mpkha generate or\n\n");
    // generate(or, quad);
} // Special case xwris generate

void generate_AND(quad *quad)
{
    printf("Mpkha generate and\n\n");
    // generate(and, quad);
} // Special case xwris generate

void generate_NOP(quad *quad)
{
    printf("Mpkha generate nop\n\n");
    instruction *t = (instruction *)malloc(sizeof(instruction));
    t->opcode = nop_v;
    emitInstr(t);
}

typedef void (*generator_func_t)(quad *);

generator_func_t generators[] = {
    generate_ASSIGN,
    generate_ADD,
    generate_SUB,
    generate_MUL,
    generate_DIV,
    generate_MOD,
    generate_UMINUS,
    generate_AND,
    generate_OR,
    generate_NOT,
    generate_IF_EQ,
    generate_IF_NOTEQ,
    generate_IF_GREATER,
    generate_IF_GREATEREQ,
    generate_IF_LESS,
    generate_IF_LESSEQ,
    generate_CALL,
    generate_PARAM,
    generate_RETURN,
    generate_GETRETVAL,
    generate_FUNCSTART,
    generate_FUNCEND,
    generate_NEWTABLE,
    generate_TABLEGETELEM,
    generate_TABLESETELEM,
    generate_JUMP};

void generate_quads()
{
    counter;

    for (counter = 0; counter < next_quad_label(); ++counter)
    {
        printf("%d \n", counter);
        generators[quads[counter].op](quads + counter);
    }
}

void print_tcode()
{
    int i;
    fprintf(stderr, "---target code---\n");
    for (i = 1; i < currInstr; ++i)
    {
        fprintf(stderr, "%d\t", i);
        switch (instructions[i].opcode)
        {
        case 0:
            fprintf(stderr, "%s\t(%s)%d,(offset)%d\t(%s)%d,(offset)%d\t\t\t[line: %d]", vmopcode_toString[instructions[i].opcode], vmarg_t_strings[instructions[i].result.type], instructions[i].result.type, instructions[i].result.val, vmarg_t_strings[instructions[i].arg1.type], instructions[i].arg1.type, instructions[i].arg1.val, instructions[i].srcLine);
            break;
        case 1 ... 8:
            fprintf(stderr, "%s\t\t(%s)%d,(offset)%d\t(%s)%d,(offset)%d\t(%s)%d,(offset)%d\t\t\t[line: %d]", vmopcode_toString[instructions[i].opcode], vmarg_t_strings[instructions[i].result.type], instructions[i].result.type, instructions[i].result.val, vmarg_t_strings[instructions[i].arg1.type], instructions[i].arg1.type, instructions[i].arg1.val, vmarg_t_strings[instructions[i].arg2.type], instructions[i].arg2.type, instructions[i].arg2.val, instructions[i].srcLine);
            break;
        case 9 ... 15:
            fprintf(stderr, "%s\t\t%d\t\t\t\t\t\t\t\t[line: %d]", vmopcode_toString[instructions[i].opcode], instructions[i].result.val, instructions[i].srcLine);
            break;
        case 16 ... 19:
            fprintf(stderr, "%s\t\t(%s)%d,(offset)%d\t\t\t\t\t\t\t[line: %d]", vmopcode_toString[instructions[i].opcode], vmarg_t_strings[instructions[i].result.type], instructions[i].result.type, instructions[i].result.val, instructions[i].srcLine);
            break;
        default:
            fprintf(stderr, "assertion for op = %d , to line %d\n", instructions[i].opcode, instructions[i].result.val);
            assert(0);
            break;
        }
        fprintf(stderr, "\n");
    }
}