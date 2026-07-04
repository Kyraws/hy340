#ifndef AVM_H
#define AVM_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdarg.h>
#include <math.h>
/*Defines*/
#define HASH_MULTIPLIER 65599
#define MAX_HASH_SIZE 1000
#define AVM_STACKSIZE 4096
#define AVM_WIPEOUT(m) memset(&(m), 0, sizeof(m))
#define AVM_TABLE_HASHSIZE 211
#define AVM_STACKENV_SIZE 4
#define AVM_MAX_INSTRUCTIONS (unsigned)nop_v
/*Struct declarations */
typedef enum vmarg_t
{
    label_a,
    global_a,
    formal_a,
    local_a,
    number_a,
    string_a,
    bool_a,
    nil_a,
    userfunc_a,
    libfunc_a,
    retval_a
} vmargs;

typedef enum vmopcode
{
    add_v,
    sub_v,
    mul_v,
    div_v,
    mod_v,
    newtable_v,
    tablegetelem_v,
    tablesetelem_v,
    assign_v,
    jump_v,
    jeq_v,
    jne_v,
    jgt_v,
    jge_v,
    jlt_v,
    jle_v,
    pusharg_v,
    call_v,
    funcenter_v,
    funcexit_v,
    nop_v
} vmopcode;

typedef struct vmarg
{
    enum vmarg_t type;
    unsigned int val;
} vmarg;

typedef struct instruction
{
    enum vmopcode opcode;
    vmarg result;
    vmarg arg1;
    vmarg arg2;
    unsigned int srcLine;
} instruction;

struct userfunc
{
    unsigned int address;
    unsigned int localSize;
    char *id;
};

enum avm_memcell_t
{
    number_m,
    string_m,
    bool_m,
    table_m,
    userfunc_m,
    libfunc_m,
    nil_m,
    undef_m
};
struct avm_table;
typedef struct avm_memcell
{
    enum avm_memcell_t type;
    union
    {
        double numVal;
        char *strVal;
        unsigned char boolVal;
        struct avm_table *tableVal;
        unsigned int funcVal;
        char *libfuncVal;
    } data;
} avm_memcell;

typedef struct avm_table_bucket
{
    avm_memcell *key;
    avm_memcell *value;
    struct avm_table_bucket *next;
} avm_table_bucket;

typedef struct avm_table
{
    unsigned int refCounter;
    avm_table_bucket *strIndexed[AVM_TABLE_HASHSIZE];
    avm_table_bucket *numIndexed[AVM_TABLE_HASHSIZE];
    avm_table_bucket *userfuncIndexed[AVM_TABLE_HASHSIZE];
    avm_table_bucket *libfuncIndexed[AVM_TABLE_HASHSIZE];
    avm_table_bucket *boolIndexed[AVM_TABLE_HASHSIZE];
    unsigned int total;
} avm_table;
/*Variable declarations */
// Pinakes orismatwn
// double* numConsts_array;
// unsigned numConsts_array_size;
// char** stringConsts_array;
// unsigned stringConsts_array_size;
// char** nameLibFuncs_array;
// unsigned nameLibFuncs_array_size;

// struct userfunc* userfunc_array;
// unsigned userfunc_array_size;

// struct avm_memcell stack[AVM_STACKSIZE];
// unsigned top, topsp;
// unsigned int total_global_vals;
// struct instruction* code;

// Dispatcher variables
typedef void (*execute_func_t)(instruction *);
typedef double (*arithmetic_func_t)(double x, double y);
// Dispatcher functions
void execute_arithmetic(instruction *instr);
void execute_assign(instruction *instr);
void execute_call(instruction *instr);
void execute_funcexit(instruction *instr);
void execute_funcenter(instruction *instr);
void execute_pusharg(instruction *instr);
void execute_jeq(instruction *instr);
void execute_jne(instruction *instr);
void execute_jle(instruction *instr);
void execute_jge(instruction *instr);
void execute_jlt(instruction *instr);
void execute_jgt(instruction *instr);
void execute_tablesetelem(instruction *instr);
void execute_jump(instruction *instr);
void execute_newtable(instruction *instr);
void execute_tablegetelem(instruction *instr);
void execute_nop(instruction *instr);

double add_impl(double x, double y);
double sub_impl(double x, double y);
double mul_impl(double x, double y);
double div_impl(double x, double y);
double mod_impl(double x, double y);
#define execute_add execute_arithmetic
#define execute_sub execute_arithmetic
#define execute_mul execute_arithmetic
#define execute_div execute_arithmetic
#define execute_mod execute_arithmetic

// avm_memcell ax,bx,cx;
// avm_memcell retval;
// unsigned top,topsp;

// Functions that reads abc file
void read_abc();

/*Function declarations*/
void avm_initstack();
avm_table *avm_tablenew();
void avm_memcellclear(avm_memcell *m);
avm_memcell *avm_translate_operand(vmarg *arg, avm_memcell *reg);
// Table funcs
avm_memcell *avm_tablegetelem(avm_table *table, avm_memcell *index);
void avm_tablesetelem(avm_table *table, avm_memcell *key, avm_memcell *value);
void avm_tableincrefcounter(avm_table *t);
void avm_tabledecrefcounter(avm_table *t);
void avm_tabledestroy(avm_table *t);
void avm_tablebucketsdestroy(avm_table_bucket **p);
void avm_tablebucketsinit(avm_table_bucket **p);

static unsigned int hash_func(const char *pcKey);

// Functions for constants
double consts_getnumber(unsigned int i);
char *consts_getstring(unsigned int i);
char *libfuncs_getused(unsigned int i);

// Executy cycle functions
void execute_cycle();
#endif
