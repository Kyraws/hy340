#include "./lib/AVM.h"

double* numConsts_array;
unsigned numConsts_array_size;
unsigned numConsts_curr_size;
char** stringConsts_array;
unsigned stringConsts_array_size;
unsigned stringConsts_curr_size;
char** nameLibFuncs_array;
unsigned nameLibFuncs_array_size;
unsigned nameLibFuncs_curr_size;

struct userfunc* userfunc_array;
unsigned userfunc_array_size;
unsigned userfunc_curr_size;
unsigned currInstr;

avm_memcell ax,bx,cx;
avm_memcell retval;
unsigned top,topsp;

unsigned magicnumber = 340200501;


struct avm_memcell stack[AVM_STACKSIZE];
unsigned int total_global_vals;
extern struct instruction* code;

static void printtables(FILE *write_To);

double consts_getnumber(unsigned int i){
    assert(i < numConsts_array_size);
    return numConsts_array[i];
}

char* consts_getstring(unsigned int i){
    assert((i < stringConsts_array_size) && (stringConsts_array[i]));
    return stringConsts_array[i];
}

char* libfuncs_getused(unsigned int i){
    assert((i < nameLibFuncs_array_size) && (nameLibFuncs_array[i]));
    return nameLibFuncs_array[i];
}

avm_memcell* avm_translate_operand(vmarg*arg,avm_memcell* reg){
    switch(arg->type){
        case global_a: return &stack[AVM_STACKSIZE - 1 - arg->val];

        case local_a: return &stack[topsp - arg->val];

        case formal_a: return &stack[topsp + AVM_STACKENV_SIZE + 1 + arg->val];

        case retval_a: return &retval;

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
            if(arg->val == 0)   reg->data.boolVal = 0;
            else                reg->data.boolVal = 1;
            return reg;

        case nil_a: reg->type = nil_m; return reg;

        case userfunc_a: //Edw kat leipei logika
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

void read_binary()
{

    FILE *fp;
    fp = fopen("binary.ab", "rb");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    // Write magic number
    fread(&magicnumber, sizeof(char), 9, fp);

    // Write userfunc array
    fread(&userfunc_curr_size, 1, sizeof(unsigned), fp); // TODO idk
    userfunc_array = malloc(userfunc_curr_size * sizeof(struct userfunc));
    for (int i = 0; i < userfunc_curr_size; i++)
    {
        fread(&userfunc_array[i].address, 1, sizeof(unsigned), fp);
        fread(&userfunc_array[i].localSize, 1, sizeof(unsigned), fp);
        fread(&userfunc_array[i].id, 1, sizeof(char), fp);
    }

    // Write stringConsts array
    fread(&stringConsts_curr_size, 1, sizeof(unsigned), fp);
    stringConsts_array = malloc(stringConsts_curr_size * sizeof(char *));
    for (int i = 0; i < stringConsts_curr_size; i++)
    {
        fread(stringConsts_array[i], sizeof(char), strlen(stringConsts_array[i]), fp);
        printf("%s\n", stringConsts_array[i]);
    }
    // Write numConsts array
    fread(&numConsts_curr_size, 1, sizeof(unsigned), fp);
    numConsts_array = malloc(numConsts_curr_size * sizeof(double));
    for (int i = 0; i < numConsts_curr_size; i++)
    {
        fread(&numConsts_array[i], 1, sizeof(double), fp);
        printf("%f\n", numConsts_array[i]);
    }
    // Write nameLibFuncs array
    fread(&nameLibFuncs_curr_size, 1, sizeof(unsigned), fp);
    nameLibFuncs_array = malloc(nameLibFuncs_curr_size * sizeof(char *));
    for (int i = 0; i < nameLibFuncs_curr_size; i++)
    {
        fread(nameLibFuncs_array[i], sizeof(char), strlen(nameLibFuncs_array[i]), fp);
        printf("%s\n", nameLibFuncs_array[i]);
    }
    // Write instructions array
    fread(&currInstr, 1, sizeof(unsigned), fp);
    code = malloc(currInstr * sizeof(instruction));
    for (int i = 1; i < currInstr; i++)
    {
        fread(&code[i].opcode, sizeof(vmopcode), 1, fp);
        fread(&code[i].result.type, sizeof(vmargs), 1, fp);
        fread(&code[i].result.val, sizeof(unsigned), 1, fp);

        fread(&code[i].arg1.type, sizeof(vmargs), 1, fp);
        fread(&code[i].arg1.val, sizeof(unsigned), 1, fp);

        fread(&code[i].arg2.type, sizeof(vmargs), 1, fp);
        fread(&code[i].arg2.val, sizeof(unsigned), 1, fp);
        fread(&code[i].srcLine, sizeof(unsigned), 1, fp);
    }
    printtables(stdout);
}

static void printtables(FILE *write_To)
{
    int i;
    fprintf(write_To, "total globals %d\n", 1);
    if (numConsts_array != NULL)
    {
        fprintf(write_To, "nums size %d :\n", numConsts_curr_size);
    }
    printf("numConsts_curr_size %d\n", numConsts_curr_size);
    for (i = 0; i < numConsts_curr_size; ++i)
    {
        fprintf(write_To, "numConsts_array[%d] = %f\n", i, numConsts_array[i]);
    }
    if (stringConsts_array != NULL)
    {
        fprintf(write_To, "strings size %d :\n", stringConsts_curr_size);
    }
    for (i = 0; i < stringConsts_curr_size; ++i)
    {
        fprintf(write_To, "stringConsts_array[%d] = %s\n", i, stringConsts_array[i]);
    }
    if (nameLibFuncs_array != NULL)
    {
        fprintf(write_To, "Lib funcs size %d :\n", nameLibFuncs_curr_size);
    }
    for (i = 0; i < nameLibFuncs_curr_size; ++i)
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
        fprintf(write_To, "t_code size %d :\n", currInstr - 1);
    }
    for (i = 1; i < currInstr; ++i)
    {
        fprintf(write_To, "t_code[%d] op: %d\n", i, code[i].opcode);
    }
}


