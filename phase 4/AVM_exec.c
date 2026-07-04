#include "./lib/AVM.h"
unsigned pc=0;
unsigned currLine=0;
unsigned codeSize=0;
instruction* code= (instruction*) 0;

extern char executionFinished;
extern struct avm_memcell stack[AVM_STACKSIZE];
extern avm_memcell ax,bx,cx;
extern avm_memcell retval;
extern unsigned top,topsp;

#define AVM_ENDING_PC codeSize
extern void avm_memcellclear(avm_memcell* m);
execute_func_t executeFuncs[]={
    execute_assign,
    execute_arithmetic,
    execute_arithmetic,
    execute_arithmetic,
    execute_arithmetic,
    execute_arithmetic,
    execute_arithmetic,
    execute_jump,
    execute_jeq,
    execute_jne,
    execute_jle,
    execute_jge,
    execute_jlt,
    execute_jgt,
    execute_call,
    execute_pusharg,
    execute_funcenter,
    execute_funcexit,
    execute_newtable,
    execute_tablegetelem,
    execute_tablesetelem,
    execute_nop
};

arithmetic_func_t arithmeticFuncs[]={
    add_impl,
    sub_impl,
    mul_impl,
    div_impl,
    mod_impl
};
void execute_cycle(){
    if(executionFinished) return;
    else
    if(pc == AVM_ENDING_PC){
        executionFinished = 1;
        return;
    }
    else{
        
        unsigned oldPC;
        assert(pc < AVM_ENDING_PC);
        instruction* instr;
        instr = code + pc;
        assert(
            instr->opcode >= 0 &&
            instr->opcode <= AVM_MAX_INSTRUCTIONS
        );
        if(instr->srcLine)
            currLine = instr->srcLine;
        oldPC = pc;
        (*executeFuncs[instr->opcode])(instr);
        if(pc == oldPC)
            ++pc;
    }

}
void execute_arithmetic( instruction* instr){
    avm_memcell *lv, *rv1, *rv2;
    lv = avm_translate_operand(&instr->result, ( avm_memcell*) 0);
    rv1 = avm_translate_operand(&instr->arg1, &ax);
    rv2 = avm_translate_operand(&instr->arg2, &bx);

    assert(lv && ( &stack[AVM_STACKSIZE-1] >= lv && lv > &stack[top] || lv == &retval ));
    assert(rv1 && rv2);
    if(rv1->type != number_m || rv2->type != number_m){
        printf("Not number in arithmetic!"); //Proper error handling
        executionFinished=1;
    }else{
        arithmetic_func_t op=arithmeticFuncs[instr->opcode];
        avm_memcellclear(lv);
        lv->type=number_m;
        lv->data.numVal=(*op)(rv1->data.numVal,rv2->data.numVal);
    }
}
void execute_assign( instruction* instr){
    avm_memcell *lv = avm_translate_operand(&instr->result, ( avm_memcell*) 0);
    avm_memcell *rv = avm_translate_operand(&instr->arg1, &ax);
    //assert(lv && (&stack[N-1]>=lv && lv>&stack[top]) || lv==&retval);
    assert(rv);
    //avm_assign(lv,rv);

    if(lv==rv) return;
    if(rv->type==undef_m){
        printf("Error assigning from undef\n"); //Error handling
    }
        avm_memcellclear(lv);
        memcpy(lv,rv,sizeof(avm_memcell));
        if(lv->type == string_m) {
            lv->data.strVal = strdup(rv->data.strVal);
        }
        else if(lv->type == table_m){
             avm_tableincrefcounter(lv->data.tableVal);
        }
}
void execute_call( instruction* instr){}
void execute_funcexit( instruction* instr){}
void execute_funcenter( instruction* instr){}
void execute_pusharg( instruction* instr){}
void execute_jeq( instruction* instr){}
void execute_jne( instruction* instr){}
void execute_jle( instruction* instr){}
void execute_jge( instruction* instr){}
void execute_jlt( instruction* instr){}
void execute_jgt( instruction* instr){}
void execute_tablesetelem( instruction* instr){}
void execute_jump( instruction* instr){}
void execute_newtable(instruction* instr){}
void execute_tablegetelem(instruction* instr){}
void execute_nop(instruction* instr){}

double add_impl(double x,double y){return x+y;}
double sub_impl(double x,double y){return x-y;}
double mul_impl(double x,double y){return x*y;}
double div_impl(double x,double y){if(y==0){
                                printf("Cannot divide with 0\n"); //Proper error handling
                                executionFinished = 1;
                                return -1;
                                }else{
                                    return x/y;
                                }}
double mod_impl(double x,double y){return ((unsigned)x % (unsigned)y);}

