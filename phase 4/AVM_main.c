#include "./lib/AVM.h"
/*Variables for cycles*/
unsigned char executionFinished=0;
extern avm_memcell ax,bx,cx;
extern avm_memcell retval;
extern unsigned top,topsp;
extern struct avm_memcell stack[AVM_STACKSIZE];
extern unsigned int total_global_vals;
extern struct instruction* code;

extern void read_binary();

int main(int argc, char** argv){
    FILE* fd;

    if(argc > 1){
        fd = fopen(argv[1], "rb");
        if(!fd){
            fprintf(stdout, "\nCannot read file: %s\n", argv[1]);
            return 1;
        }
    }else{
        fd = fopen("temp.abc", "rb");
        if(!fd){
            fprintf(stderr, "\nYou haven\'t provide a file to execute!\n");
            exit(1);
        }
    }
    avm_initstack();
    read_binary();
    while (executionFinished == 0)
    {
        execute_cycle();
    }
     
}

void avm_initstack(){
    unsigned int i;

    top = AVM_STACKSIZE - 1 - total_global_vals;
    topsp = AVM_STACKSIZE - 1 - total_global_vals;

    for(i = 0; i < AVM_STACKSIZE; i++){
        AVM_WIPEOUT(stack[i]);
        stack[i].type = undef_m;
    }
}



