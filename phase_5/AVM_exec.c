#include "./lib/AVM.h"
extern unsigned pc;
unsigned currLine = 0;
extern unsigned currInstr;
extern instruction_t *code;
extern unsigned totalActuals;
extern char executionFinished;
extern struct avm_memcell stack[AVM_STACKSIZE];
extern avm_memcell ax, bx, cx;
extern avm_memcell retval;
extern unsigned top, topsp;
char* typeString[] = {"number","string",
                    "bool","table","userfunc",
                    "libfunc","nil","undefined"};
extern void avm_warning(char *format);
extern void avm_error(char *format);
extern char *avm_toString(avm_memcell *temp);
extern void avm_calllibfunc(char *funcName);
extern void avm_callsaveenviroment();
extern void avm_call_functor(avm_table *t);

#define AVM_ENDING_PC currInstr
extern void avm_memcellclear(avm_memcell *m);
execute_func_t executeFuncs[] = {
    execute_assign,
    execute_arithmetic,
    execute_arithmetic,
    execute_arithmetic,
    execute_arithmetic,
    execute_arithmetic,
    execute_arithmetic,
    execute_newtable,
    execute_tablegetelem,
    execute_tablesetelem,
    execute_jump,
    execute_jeq,
    execute_jne,
    execute_jgt,
    execute_jge,
    execute_jlt,
    execute_jle,
    execute_pusharg,
    execute_call,
    execute_funcenter,
    execute_funcexit,
    execute_nop
    };

arithmetic_func_t arithmeticFuncs[] = {
    add_impl,
    sub_impl,
    mul_impl,
    div_impl,
    mod_impl};
void execute_cycle()
{
    if (executionFinished)
        return;
    else if (pc == AVM_ENDING_PC)
    {
        executionFinished = 1;
        return;
    }
    else
    {
        unsigned oldPC;
        assert(pc < AVM_ENDING_PC);
        instruction_t *instr;
        printf("pc %d \n", pc);
        // pc++;
        instr = code + ++pc;
        printf("\n\nt_code[%d] op: %d\n", pc, code[pc].opcode);
        printf("\n\nt_code[%d] type: %d\n", pc, code[pc].result.type);
        printf("\n\nt_code[%d] val: %d\n", pc, code[pc].result.val);
        printf("\n\ninstr->opcode[%d]\n", instr->opcode);
        printf("Instr->arg1->type %d\n",code[pc].arg1.type );
        assert(
            instr->opcode >= 0 &&
            instr->opcode <= AVM_MAX_INSTRUCTIONS);
        if (instr->srcLine)
            currLine = instr->srcLine;
        oldPC = pc;
        (*executeFuncs[instr->opcode])(instr);
        if (pc == oldPC)
            pc;
    }
}

unsigned char avm_tobool(avm_memcell *m) // TODO
{
    return 0;
}
void execute_arithmetic(instruction_t *instr)
{
    printf("Execute arithmetic \n");
    avm_memcell *lv, *rv1, *rv2;
    printf("instr result %d\n", instr->result.type);
    lv = avm_translate_operand(&instr->result, (avm_memcell *)0);
    rv1 = avm_translate_operand(&instr->arg1, &ax);
    rv2 = avm_translate_operand(&instr->arg2, &bx);
    printf("arg1 result %d\n", rv1->type);
    printf("arg2 result %d\n", rv2->type);

    // assert(lv && ( &stack[AVM_STACKSIZE-1] >= lv && lv > &stack[top] || lv == &retval ));
    assert(rv1 && rv2);
    if (rv1->type != number_m || rv2->type != number_m)
    {
        printf("Not number in arithmetic!\n"); // Proper error handling
        executionFinished = 1;
    }
    else
    {
        printf("Instriction op of arithmetic %d\n", instr->opcode);
        arithmetic_func_t op = arithmeticFuncs[instr->opcode - 1];
        avm_memcellclear(lv);
        lv->type = number_m;
        lv->data.numVal = (*op)(rv1->data.numVal, rv2->data.numVal);
        printf("Result of arithmetic %f", lv->data.numVal);
    }
}
void execute_assign(instruction_t *instr)
{
    printf("Execute assign \n\n");
    

    avm_memcell *lv = avm_translate_operand(&instr->result, (avm_memcell *)0);
    avm_memcell *rv = avm_translate_operand(&instr->arg1, &ax);
    // assert(lv && (&stack[N-1]>=lv && lv>&stack[top]) || lv==&retval);
    assert(rv);
    avm_assign(lv, rv);
printf("instr result %f\n", lv->data.numVal);
    if (lv == rv)
        return;
    if (rv->type == undef_m)
    {
        printf("Error assigning from undef\n"); // Error handling
    }
    avm_memcellclear(lv);
    memcpy(lv, rv, sizeof(avm_memcell));
    if (lv->type == string_m)
    {
        lv->data.strVal = strdup(rv->data.strVal);
    }
    else if (lv->type == table_m)
    {
        avm_tableincrefcounter(lv->data.tableVal);
    }
    
}

void execute_jeq(instruction_t *instr)
{
    printf("Execute jeq \n");
    avm_memcell *rv1, *rv2;
    unsigned char result = 0;

    rv1 = avm_translate_operand(&instr->arg1, &ax);
    rv2 = avm_translate_operand(&instr->arg2, &bx);

    assert(rv1 && rv2);

    if (rv1->type == nil_m || rv2->type == nil_m)
        result = rv1->type == nil_m && rv2->type == nil_m;
    else if (rv1->type == bool_m || rv2->type == bool_m)
        result = avm_tobool(rv1) == avm_tobool(rv2);
    else if (rv1->type != rv2->type)
    {
        char warning_message[300];
        sprintf(warning_message, "Error: %s == %s is illegal!\n", typeString[rv1->type], typeString[rv2->type]); // TODO kalutera prints (TypeStrings)
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        switch (rv1->type)
        {
        case number_m:
            result = rv1->data.numVal == rv2->data.numVal;
            break;
        case string_m:
            result = !strcmp(rv1->data.strVal, rv2->data.strVal);
            break;
        case table_m:
            result = rv1->data.tableVal == rv2->data.tableVal;
            break;
        case userfunc_m:
            result = rv1->data.funcVal == rv2->data.funcVal;
            break;
        case libfunc_m:
            result = !strcmp(rv1->data.libfuncVal, rv2->data.libfuncVal);
            break;
        default:
            assert(0);
        }
    }
    if (!executionFinished && result)
        pc = instr->result.val; // TODO nomizw einai la8os
}
void execute_jne(instruction_t *instr)
{
    printf("Execute jeq \n");
    avm_memcell *rv1, *rv2;
    unsigned char result = 0;

    rv1 = avm_translate_operand(&instr->arg1, &ax);
    rv2 = avm_translate_operand(&instr->arg2, &bx);

    assert(rv1 && rv2);

    if (rv1->type == nil_m || rv2->type == nil_m)
        result = rv1->type == nil_m && rv2->type == nil_m;
    else if (rv1->type == bool_m || rv2->type == bool_m)
        result = avm_tobool(rv1) == avm_tobool(rv2);
    else if (rv1->type != rv2->type)
    {
        char warning_message[300];
        sprintf(warning_message, "Error: %s != %s is illegal!\n", typeString[rv1->type],typeString[rv2->type]); // TODO kalutera prints (TypeStrings)
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        switch (rv1->type)
        {
        case number_m:
            result = rv1->data.numVal != rv2->data.numVal;
            break;
        case string_m:
            result = strcmp(rv1->data.strVal, rv2->data.strVal);
            break;
        case table_m:
            result = rv1->data.tableVal != rv2->data.tableVal;
            break;
        case userfunc_m:
            result = rv1->data.funcVal != rv2->data.funcVal;
            break;
        case libfunc_m:
            result = strcmp(rv1->data.libfuncVal, rv2->data.libfuncVal);
            break;
        default:
            assert(0);
        }
    }
    if (!executionFinished && result)
        pc = instr->result.val; // TODO nomizw einai la8os
}
void execute_jle(instruction_t *instr)
{
    avm_memcell *rv1, *rv2;
    unsigned char result = 0;

    assert(instr->result.type == label_a);

    rv1 = avm_translate_operand(&instr->arg1, &ax);
    rv2 = avm_translate_operand(&instr->arg2, &bx);

    assert(rv1 && rv2);

    if (rv1->type != number_m || rv2->type != number_m)
    {
        char warning_message[300];
        sprintf(warning_message, "Error: %s <= %s is illegal!\n",typeString[rv1->type],typeString[rv2->type]); // TODO kalutera prints (TypeStrings)
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        result = rv1->data.numVal <= rv2->data.numVal;
    }

    if (!executionFinished && result)
        pc = instr->result.val; // TODO nomizw einai la8os
}
void execute_jge(instruction_t *instr)
{
    avm_memcell *rv1, *rv2;
    unsigned char result = 0;

    assert(instr->result.type == label_a);

    rv1 = avm_translate_operand(&instr->arg1, &ax);
    rv2 = avm_translate_operand(&instr->arg2, &bx);

    assert(rv1 && rv2);

    if (rv1->type != number_m || rv2->type != number_m)
    {
        char warning_message[300];
        sprintf(warning_message, "Error: %s >= %s is illegal!\n", typeString[rv1->type], typeString[rv2->type]); // TODO kalutera prints (TypeStrings)
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        result = rv1->data.numVal >= rv2->data.numVal;
    }

    if (!executionFinished && result)
        pc = instr->result.val; // TODO nomizw einai la8os
}
void execute_jlt(instruction_t *instr)
{
    avm_memcell *rv1, *rv2;
    unsigned char result = 0;

    assert(instr->result.type == label_a);

    rv1 = avm_translate_operand(&instr->arg1, &ax);
    rv2 = avm_translate_operand(&instr->arg2, &bx);

    assert(rv1 && rv2);

    if (rv1->type != number_m || rv2->type != number_m)
    {
        char warning_message[300];
        sprintf(warning_message, "Error: %s < %s is illegal!\n", typeString[rv1->type],typeString[rv2->type]); // TODO kalutera prints (TypeStrings)
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        result = rv1->data.numVal < rv2->data.numVal;
    }

    if (!executionFinished && result)
        pc = instr->result.val; // TODO nomizw einai la8os
}
void execute_jgt(instruction_t *instr)
{
    avm_memcell *rv1, *rv2;
    unsigned char result = 0;

    assert(instr->result.type == label_a);

    rv1 = avm_translate_operand(&instr->arg1, &ax);
    rv2 = avm_translate_operand(&instr->arg2, &bx);

    assert(rv1 && rv2);

    if (rv1->type != number_m || rv2->type != number_m)
    {
        char warning_message[300];
        sprintf(warning_message, "Error: %s > %s is illegal!\n",typeString[rv1->type], typeString[rv2->type]); // TODO kalutera prints (TypeStrings)
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        result = rv1->data.numVal > rv2->data.numVal;
    }

    if (!executionFinished && result)
        pc = instr->result.val; // TODO nomizw einai la8os
}

void execute_jump(instruction_t *instr)
{
    if (instr->result.val > AVM_ENDING_PC)
    {
        char warning_message[300];
        sprintf(warning_message, "Error: Jump is illegal!\n"); // TODO kalutera prints (TypeStrings)
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        pc = instr->result.val;
    }
}
void execute_newtable(instruction_t *instr)
{
    avm_memcell *lv = avm_translate_operand(&instr->result, (avm_memcell *)0);
    assert(lv && (&stack[AVM_STACKSIZE - 1] >= lv && lv > &stack[top] || lv == &retval));
    avm_memcellclear(lv);
    lv->type = table_m;
    lv->data.tableVal = avm_tablenew();
    avm_tableincrefcounter(lv->data.tableVal);
}
void execute_tablegetelem(instruction_t *instr)
{
    avm_memcell *lv, *table, *index, *contents;
    lv = avm_translate_operand(&instr->result, (avm_memcell *)0);
    table = avm_translate_operand(&instr->arg1, (avm_memcell *)0);
    index = avm_translate_operand(&instr->arg2, &ax);

    assert(lv && (&stack[AVM_STACKSIZE - 1] >= lv && lv > &stack[top] || lv == &retval));
    assert(table && &stack[AVM_STACKSIZE - 1] >= table && table > &stack[top]);
    assert(index);

    avm_memcellclear(lv);
    lv->type = nil_m;

    if (table->type != table_m)
    {
        char warning_message[300];
        sprintf(warning_message,  "Error: not a table type %s!\n",typeString[table->type]); // TODO kalutera prints (TypeStrings)
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        contents = avm_tablegetelem(table->data.tableVal, index);
        if (contents)
        {
            avm_assign(lv, contents); // TODO
        }
        else
        {
            char warning_message[300];
            sprintf(warning_message, "Error: contents not found!\n"); // TODO kalutera prints (TypeStrings)
            avm_error(warning_message);
            executionFinished = 1;
        }
    }
}
void execute_tablesetelem(instruction_t *instr)
{
    avm_memcell *table, *index, *content;

    table = avm_translate_operand(&instr->result, (avm_memcell *)0);
    index = avm_translate_operand(&instr->arg1, &ax);
    content = avm_translate_operand(&instr->arg2, &bx);

    assert(table && &stack[AVM_STACKSIZE - 1] >= table && table > &stack[top]);
    assert(index && content);

    if (table->type != table_m)
    {
        char warning_message[300];
        sprintf(warning_message, "Error: not a table type %s!\n",typeString[table->type]); // TODO kalutera prints (TypeStrings)
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        // avm_tablesetelem(table->data.tableVal, index, content);//TODO
    }
}

void execute_funcenter(instruction_t *instr)
{
    avm_memcell *function = avm_translate_operand(&instr->result, &ax);
    assert(function);
    assert(pc == function->data.funcVal);
    struct userfunc *fInfo;
    // fInfo = avm_getfuncinfo(pc);

    // if (fInfo->localSize != &stack[top + 4].data.numVal) // TODO edw 8elei args
    // {
    //     char warning_message[300];
    //     sprintf(warning_message, "Error: False amount of args!\n"); // TODO kalutera prints (TypeStrings)
    //     avm_error(warning_message);
    //     executionFinished = 1;
    // }
    // else
    // {
    // avm_totalactuals = 0;
    topsp = top;
    top = top - fInfo->localSize;
    // }
}
void execute_funcexit(instruction_t *instr)
{
    unsigned int oldTop = top;
    top = avm_get_envvalue(topsp + AVM_SAVEDTOP_OFFSET);
    pc = avm_get_envvalue(topsp + AVM_SAVEDPC_OFFSET);
    topsp = avm_get_envvalue(topsp + AVM_SAVEDTOPSP_OFFSET);

    while (++oldTop <= top)
    {
        avm_memcellclear(&stack[oldTop]);
    }
}
void execute_pusharg(instruction_t *instr)
{
    avm_memcell *arg = avm_translate_operand(&instr->result, &ax);
    assert(arg);

    avm_assign(&stack[top], arg);
    ++totalActuals;
    avm_dec_top();
}

void execute_nop(instruction_t *instr)
{
    return;
}

void execute_call(instruction_t *instr)
{
    printf("ENTERED execute_call\n");
    printf("Instr->arg1->type %d\n",instr->result.type );
    avm_memcell *func = avm_translate_operand(&instr->result, &ax);
    assert(func);
    char *s;
    switch (func->type)
    {
    case userfunc_m:
        // avm_callsaveenviroment();
        pc = func->data.funcVal;
        assert(pc < AVM_ENDING_PC);
        assert(code[pc].opcode == funcenter_v);
        break;
    case string_m:
        avm_calllibfunc(func->data.strVal);
        break;
    case libfunc_m:
        avm_calllibfunc(func->data.libfuncVal);
        break;
    default:
        s = avm_toString(func);
        char warning_message[300];
        sprintf(warning_message, "call: cannot bind: '%s' to function!", s);
        avm_error(warning_message);
        free(s);
        executionFinished = 1;
    }
}

double add_impl(double x, double y) { return x + y; }
double sub_impl(double x, double y) { return x - y; }
double mul_impl(double x, double y) { return x * y; }
double div_impl(double x, double y)
{
    if (y == 0)
    {
        printf("Cannot divide with 0\n"); // Proper error handling
        executionFinished = 1;
        return -1;
    }
    else
    {
        return x / y;
    }
}
double mod_impl(double x, double y)
{
    if (y == 0)
    {
        printf("Cannot mod with 0\n"); // Proper error handling
        executionFinished = 1;
        return -1;
    }
    else
    {
        return ((unsigned)x % (unsigned)y);
    }
}
