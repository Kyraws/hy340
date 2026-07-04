/*Defines*/
#define AVM_STACKSIZE 4096
#define AVM_WIPEOUT(m) memset(&(m), 0, sizeof(m))
#define AVM_TABLE_HASHSIZE 211

#include "quad.h"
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
    assign_v,
    add_v,
    sub_v,
    mul_v,
    div_v,
    mod_v,
    uminus_v,
    newtable_v,
    tablegetelem_v,
    tablesetelem_v,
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

// Initialiase instruction struct
typedef struct instruction
{
    vmopcode opcode;
    vmarg result;
    vmarg arg1;
    vmarg arg2;
    unsigned srcLine;
} instruction;

typedef struct userfunc
{
    unsigned int address;
    unsigned int localSize;
    char *id;
} userfunc_t;

typedef struct incomplete_jump
{
    unsigned instrNo;
    unsigned iaddress;
    struct incomplete_jump *next;
} incomplete_jump;

// Everthing about strings
unsigned consts_newstring(char *s);
void expand_string();

// Everthing about numbers
unsigned consts_newnumber(double n);
void expand_numbers();

// Everthing about libfuncs
unsigned libfuncs_newused(char *s);
void expand_libfunc();

void expand_userfunc();

// Helper functions
void make_numberoperand(vmarg *arg, double val);
void make_booloperand(vmarg *arg, unsigned val);
void make_retvaloperand(vmarg *arg);

// Incomplete jumps function
void patch_incomplete_jumps();
void add_incomplete_jump(unsigned insrtNo, unsigned iaddress);

// Main generate functions
void generate(vmopcode op, quad *q);
void generate_relational(vmopcode op, quad *q);
void generate_tcode();
void generate_quads();
void generate_ASSIGN(quad *quad);
void generate_ADD(quad *quad);
void generate_SUB(quad *quad);
void generate_MUL(quad *quad);
void generate_DIV(quad *quad);
void generate_MOD(quad *quad);
void generate_JUMP(quad *quad);
void generate_IF_EQ(quad *quad);
void generate_IF_NOTEQ(quad *quad);
void generate_IF_LESS(quad *quad);
void generate_IF_LESSEQ(quad *quad);
void generate_IF_GREATER(quad *quad);
void generate_IF_GREATEREQ(quad *quad);
void generate_PARAM(quad *quad);
void generate_CALL(quad *quad);
void generate_GETRETVAL(quad *quad);
void generate_FUNCSTART(quad *quad);
void generate_FUNCEND(quad *quad);
void generate_RETURN(quad *quad);
void generate_NEWTABLE(quad *quad);
void generate_TABLEGETELEM(quad *quad);
void generate_TABLESETELEM(quad *quad);

// Instruction functions
unsigned nextinstructionlabel();
void instructions_expand();
void emitInstr(instruction *t);

void print_tcode();
