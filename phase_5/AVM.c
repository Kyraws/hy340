#include "./lib/AVM.h"

double *numConsts_array;
unsigned numConsts_array_size;
unsigned numConsts_curr_size;
char **stringConsts_array;
unsigned stringConsts_array_size;
unsigned stringConsts_curr_size;
char **nameLibFuncs_array;
unsigned nameLibFuncs_array_size;
unsigned nameLibFuncs_curr_size;

struct userfunc *userfunc_array;
unsigned userfunc_array_size;
unsigned userfunc_curr_size;
unsigned currInstr;

avm_memcell ax, bx, cx;
avm_memcell retval;
unsigned top, topsp;

extern library_func_t avm_get_libraryfunc(char *id);
extern char executionFinished;

unsigned magicnumber = 340200501;

unsigned pc = 1;
unsigned totalActuals = 0;
struct avm_memcell stack[AVM_STACKSIZE];
unsigned int total_global_vals;

instruction_t *code = (instruction_t *)0;
static void printtables(FILE *write_To);

double consts_getnumber(unsigned int i)
{
    // assert(i < numConsts_array_size); TODO
    return numConsts_array[i];
}

char *consts_getstring(unsigned int i)
{
    //assert((i < stringConsts_array_size) && (stringConsts_array[i])); TODO
    return stringConsts_array[i];
}

char *libfuncs_getused(unsigned int i)
{
    //assert((i < nameLibFuncs_array_size) && (nameLibFuncs_array[i])); TODO
    return nameLibFuncs_array[i];
}

avm_memcell *avm_translate_operand(vmarg *arg, avm_memcell *reg)
{
    printf("Arg->type %d\n",arg->type);
    switch (arg->type)
    {
    case global_a:
        return &stack[AVM_STACKSIZE - 1 - arg->val];

    case local_a:
        return &stack[topsp - arg->val];

    case formal_a:
        return &stack[topsp + AVM_STACKENV_SIZE + 1 + arg->val];

    case retval_a:
        return &retval;

    case number_a:
        reg->type = number_m;
        reg->data.numVal = consts_getnumber(arg->val);
        return reg;

    case string_a:
        reg->type = string_m;
        reg->data.strVal = strdup(consts_getstring(arg->val));
        return reg;

    case bool_a:
        reg->type = bool_m;
        if (arg->val == 0)
            reg->data.boolVal = 0;
        else
            reg->data.boolVal = 1;
        return reg;

    case nil_a:
        reg->type = nil_m;
        return reg;

    case userfunc_a: // Edw kat leipei logika
        reg->type = userfunc_m;
        reg->data.funcVal = arg->val;
        return reg;

    case libfunc_a:
        reg->type = libfunc_m;
        reg->data.libfuncVal = libfuncs_getused(arg->val);
        return reg;
    default:
        assert(0);
    }
}

void avm_warning(char *format)
{
    const char *purple_color = "\033[0;35m";
    const char *reset_color = "\033[0m";
    printf("%sWarning: %s%s\n", purple_color, format, reset_color);
}

void avm_error(char *format)
{
    const char *red_color = "\033[1;31m";
    const char *reset_color = "\033[0m";
    printf("%s ERROR: %s%s\n", red_color, format, reset_color);
}


void avm_calllibfunc(char *funcName)
{
    library_func_t f = avm_get_libraryfunc(funcName);
    if (!f)
    {
        char warning_message[300];
        sprintf(warning_message, "unsupported lib func '%s' called!", funcName);
        avm_error(warning_message);
        executionFinished = 1;
    }
    else
    {
        avm_callsaveenviroment();
        topsp = top;
        totalActuals = 0;
        (*f)();
        if (!executionFinished)
        {
            execute_funcexit((instruction_t *)0);
        }
    }
}

void avm_callsaveenviroment()
{
    avm_push_envvalue(totalActuals);
    assert(code[pc].opcode == call_v);
    avm_push_envvalue(pc + 1);
    avm_push_envvalue(top + totalActuals + 2);
    avm_push_envvalue(topsp);
}
void avm_dec_top()
{
    if (!top)
    {
        avm_error("Stack Overflow!");
        executionFinished = 1;
    }
    else
    {
        --top;
    }
}

void avm_push_envvalue(unsigned val)
{
    stack[top].type = number_m;
    stack[top].data.numVal = val;
    avm_dec_top();
}

void read_binary()
{
    printf("Entered read binary\n\n");
    unsigned length;
    char delimiter;
    FILE *fp;
    fp = fopen("binary.ab", "rb");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    // Write magic number
    fread(&magicnumber, sizeof(char), 9, fp);
    fread(&delimiter, sizeof(char), 1, fp);

    // Write userfunc array
    fread(&userfunc_curr_size, 1, sizeof(unsigned), fp);
    fprintf(stderr, "userfunc_curr_size = %d\n", userfunc_curr_size);
    fread(&stringConsts_curr_size, 1, sizeof(unsigned), fp);
    fprintf(stderr, "stringConsts_curr_size = %d\n", stringConsts_curr_size);
    fread(&numConsts_curr_size, 1, sizeof(unsigned), fp);
    fprintf(stderr, "numConsts_curr_size = %d\n", numConsts_curr_size);
    fread(&nameLibFuncs_curr_size, 1, sizeof(unsigned), fp);
    fprintf(stderr, "nameLibFuncs_curr_size = %d\n", nameLibFuncs_curr_size);
    fread(&currInstr, 1, sizeof(unsigned), fp);
    fprintf(stderr, "currInstr = %d\n", currInstr);

    fread(&delimiter, sizeof(char), 1, fp);

    userfunc_array = malloc(userfunc_curr_size * sizeof(struct userfunc));
    for (int i = 0; i < userfunc_curr_size; i++)
    {
        fread(&userfunc_array[i].address, 1, sizeof(unsigned), fp);
        fread(&userfunc_array[i].localSize, 1, sizeof(unsigned), fp);
        fread(&length, sizeof(unsigned), 1, fp);
        fread(&userfunc_array[i].id, length, sizeof(char), fp);
    }

    // Write stringConsts array
    fread(&delimiter, sizeof(char), 1, fp);

    stringConsts_array = malloc(stringConsts_curr_size * sizeof(char *));
    for (int i = 0; i < stringConsts_curr_size; i++)
    {
        fread(&length, sizeof(unsigned), 1, fp);
        stringConsts_array[i] = malloc(length * sizeof(char));
        fread(stringConsts_array[i], length, sizeof(char), fp);
        printf("%s\n", stringConsts_array[i]);
    }
    // Write numConsts array
    fread(&delimiter, sizeof(char), 1, fp);

    numConsts_array = malloc(numConsts_curr_size * sizeof(double));
    for (int i = 0; i < numConsts_curr_size; i++)
    {
        fread(&numConsts_array[i], 1, sizeof(double), fp);
        printf("%f\n", numConsts_array[i]);
    }
    // Write nameLibFuncs array
    fread(&delimiter, sizeof(char), 1, fp);

    nameLibFuncs_array = (char **)malloc(nameLibFuncs_curr_size * sizeof(char *));

    for (int i = 0; i < nameLibFuncs_curr_size; i++)
    {
        fread(&length, sizeof(unsigned), 1, fp);
        printf("length = %d\n", length);
        nameLibFuncs_array[i] = (char *)malloc(length * sizeof(char));
        fread(nameLibFuncs_array[i], length, sizeof(char), fp);
        printf("%s\n", nameLibFuncs_array[i]);
    }
    // Write instruction_ts array
    fread(&delimiter, sizeof(char), 1, fp);

    code = malloc((currInstr + 1) * sizeof(instruction_t));
    for (int i = 1; i <= currInstr; i++)
    {
        fread(&code[i].opcode, sizeof(vmopcode), 1, fp);
        printf("t_code[%d] op: %d\n", i, code[i].opcode);
        fread(&code[i].result.type, sizeof(vmargs), 1, fp);
        fread(&code[i].result.val, sizeof(unsigned), 1, fp);

        fread(&code[i].arg1.type, sizeof(vmargs), 1, fp);
        fread(&code[i].arg1.val, sizeof(unsigned), 1, fp);

        fread(&code[i].arg2.type, sizeof(vmargs), 1, fp);
        fread(&code[i].arg2.val, sizeof(unsigned), 1, fp);
        fread(&code[i].srcLine, sizeof(unsigned), 1, fp);
    }
    printtables(stdout);
    fclose(fp);
}

static void printtables(FILE *write_To)
{
    printf("Entered print tables\n\n");
    int i;
    fprintf(write_To, "total globals %d\n", 1);
    if (numConsts_array != NULL)
    {
        fprintf(write_To, "nums size %d :\n", numConsts_curr_size);
    }
    for (i = 0; i < numConsts_curr_size; i++)
    {
        fprintf(write_To, "numConsts_array[%d] = %f\n", i, numConsts_array[i]);
    }
    if (stringConsts_array != NULL)
    {
        fprintf(write_To, "strings size %d :\n", stringConsts_curr_size);
    }
    for (i = 0; i < stringConsts_curr_size; i++)
    {
        fprintf(write_To, "stringConsts_array[%d] = %s\n", i, stringConsts_array[i]);
    }
    if (nameLibFuncs_array != NULL)
    {
        fprintf(write_To, "Lib funcs size %d :\n", nameLibFuncs_curr_size);
    }
    for (i = 0; i < nameLibFuncs_curr_size; i++)
    {
        fprintf(write_To, "libFuncs_array[%d] = %s\n", i, nameLibFuncs_array[i]);
    }
    // if (userfunc_array != NULL)
    // {
    //     fprintf(print_tables, "User funcs size %d :\n", userfunc_array);
    // }
    // for (i = 0; i < userFuncs_array_size; ++i)
    // {
    //     fprintf(print_tables, "userFuncs_array[%d].id = %s , args %d\n", i, userFuncs_array[i].id, userFuncs_array[i].totalFormals);
    // }
    if (code != NULL)
    {
        fprintf(write_To, "t_code size %d :\n", currInstr);
    }
    for (i = 1; i <= currInstr; i++)
    {
        fprintf(write_To, "t_code[%d] op: %d\n", i, code[i].opcode);
        // fprintf(write_To,"t_code[%d] result type: %d\n", i,code[i].result.type);
        // fprintf(write_To,"t_code[%d] result val: %d\n", i,code[i].result.val);

        // fprintf(write_To, "t_code[%d] op: %d\n", i, code[i].opcode);
        // fprintf(write_To,"t_code[%d] arg1 type: %d\n", i,code[i].arg1.type);
        // fprintf(write_To,"t_code[%d] arg1 val: %d\n", i,code[i].arg1.val);

        // fprintf(write_To, "t_code[%d] op: %d\n", i, code[i].opcode);
        // fprintf(write_To,"t_code[%d] arg2 type: %d\n", i,code[i].arg2.type);
        // fprintf(write_To,"t_code[%d] arg2 val: %d\n", i,code[i].arg2.val);
    }
}

unsigned avm_get_envvalue(unsigned i)
{
    unsigned val ;
    assert(stack[i].type == number_m);
    val = (unsigned) stack[i].data.numVal;
    assert(stack[i].data.numVal == ((double) val));
    return val;

    // unsigned s;
    // s = stack[i].data.numVal;
    // return s;
}

void avm_assign(avm_memcell *lv, avm_memcell *rv)
{
    if (lv == rv)
        return;
    if ((lv->type == table_m) &&
        (rv->type == table_m) &&
        lv->data.tableVal == rv->data.tableVal)
    {
        return;
    }
    if (rv->type == undef_m)
    {
        avm_warning("Assigning from 'undef' content!");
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