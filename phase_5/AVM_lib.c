#include "./lib/AVM.h"

extern char *avm_toString(avm_memcell *m);
extern struct avm_memcell stack[AVM_STACKSIZE];
extern unsigned top, topsp;
extern unsigned avm_get_envvalue(unsigned i);
extern char executionFinished; 
extern avm_memcell retval;
extern avm_table* avm_tablenew();
char* string_print[] = {"number","string",
                    "bool","table","userfunc",
                    "libfunc","nil","undefined"};
library_func_t libraryfuncs[]={
    libfunc_print,
    libfunc_input,  
    libfunc_objectmemberkeys,
    libfunc_objecttotalmembers,
    libfunc_objectcopy,
    libfunc_totalarguments,
    libfunc_argument,
    libfunc_typeof,
    libfunc_strtonum,
    libfunc_sqrt,
    libfunc_cos,
    libfunc_sin,    
};
library_func_t avm_get_libraryfunc(char* id){
    const char* function_names[] = {
        "print",
        "typeof",
        "input",
        "sin",
        "cos",
        "sqrt",
        "totalarguments",
        "objecttotalmembers",
        "argument",
        "objectmemberkeys",
        "strtonum",
        "objectcopy",
        "concat"
    };
    int num_functions = sizeof(function_names) / sizeof(function_names[0]);
    
    for (int i = 0; i < num_functions; i++) {
        if (strcmp(id, function_names[i]) == 0) {
            return libraryfuncs[i];
        }
    }
    
    return NULL;
}
unsigned avm_totalactuals(void){
    return avm_get_envvalue(topsp + AVM_STACKENV_SIZE);
}

avm_memcell* avm_getactual(unsigned i){
    // assert(i<avm_totalactuals());
    return &stack[topsp+AVM_STACKENV_SIZE+1+i];

}
void libfunc_print (){
    unsigned n=avm_totalactuals();
    unsigned i;
    
     for ( i = 0 ; i < n ; i++){
        
        char *s = avm_toString(avm_getactual(i));
        printf("%s",s);
        // if(s != NULL) 
        //   free(s);
         }
    printf("\n");// Den kserw an xreiazetai
}
void libfunc_typeof (){
    unsigned int n = avm_totalactuals();
    if(n != 1){
        char warning_message[300];
        sprintf(warning_message,"one argument (not %d) expected in 'typeof'!\n", n);
        avm_error(warning_message);
        executionFinished = 1;
    }else{
        avm_memcellclear(&retval);
        retval.type = string_m;
        retval.data.strVal = strdup(string_print[avm_getactual(0)->type]);
    }
}
void libfunc_sqrt (){
    unsigned int n = avm_totalactuals();
    double result;
    struct avm_memcell *temp;

    if(n != 1){
        char warning_message[300];
        sprintf(warning_message,"one argument (not %d) expected in 'sqrt'!\n", n);
        avm_error(warning_message);
        executionFinished = 1;
    } 
    else{
        avm_memcellclear(&retval);
        temp = avm_getactual(0);
        if(temp->type == number_m){
            if(temp->data.numVal >= 0){
                result = sqrt(temp->data.numVal);
                retval.type = number_m;
                retval.data.numVal = result;
            }else{
                retval.type = nil_m;
            }
        }else{
            retval.type = nil_m;
        }
    }
}
void libfunc_cos (){
      avm_memcell *temp;
  double ret;
  unsigned int n = avm_totalactuals();

  if (n != 1 ) {
    char warning_message[300];
    sprintf(warning_message,"one argument (not %d) expected in 'cos'!\n", n);
    avm_error(warning_message);
    executionFinished = 1;
  }
  else{

    avm_memcellclear(&retval);
    temp = avm_getactual(0);
      if( temp-> type == number_m ){
        ret = cos(temp->data.numVal * (double)(PI /180.0));
        retval.type = number_m;
        retval.data.numVal = ret;
      }else {
        retval.type = nil_m;
      }
  }
}
void libfunc_sin (){
    unsigned int n = avm_totalactuals();
    double result;
    struct avm_memcell *temp;

    if(n != 1){
        char warning_message[300];
        sprintf(warning_message,"one argument (not %d) expected in 'sin'!\n", n);
        avm_error(warning_message);
        executionFinished = 1;
    }else{
        avm_memcellclear(&retval);
        temp = avm_getactual(0);
        if(temp->type == number_m){
            result = sin((temp->data.numVal) * (PI / 180.0));
            retval.type = number_m;
            retval.data.numVal = result;
        }else{
            retval.type = nil_m;
        }
    }

}
void libfunc_totalarguments (){
  unsigned p_topsp = avm_get_envvalue(topsp + AVM_SAVEDTOPSP_OFFSET);
  avm_memcellclear(&retval);
  if (!p_topsp) {
    char warning_message[300];
    sprintf(warning_message,"total arguements called outside a function!\n");
    avm_error(warning_message);
    retval.type = nil_m;
	executionFinished = 1;
  }
  else{

    retval.type = number_m;
    retval.data.numVal = avm_get_envvalue(p_topsp + AVM_NUMACTUALS_OFFSET);
  }
}
void libfunc_input(){
    char *buffer;
    double number;

    buffer = (char *)malloc(300 * sizeof(char));

    read_term(stdin, buffer, 300);

    number = atof(buffer);

    avm_memcellclear(&retval);

    if(number != 0){
        retval.type = number_m;
        retval.data.numVal = number;
        if(buffer) {
            free(buffer);
        }
        return;
    }else{
        if(!strcmp(buffer, "0")){
            retval.type = number_m;
            retval.data.numVal = 0;
            if(buffer) {
            free(buffer);
            }
            return;
        }
    }

    if(!strcmp(buffer, "true")){
        retval.type = bool_m;
        retval.data.boolVal = 1;
        if(buffer) {
            free(buffer);
        }
        return;
    }else if(!strcmp(buffer, "false")){
        retval.type = bool_m;
        retval.data.boolVal = 0;
        if(buffer) {
            free(buffer);
        }
        return;
    }else if(!strcmp(buffer, "nil")){
        retval.type = nil_m;
        if(buffer) {
            free(buffer);
        }
        return;
    }
    retval.type = string_m;
    retval.data.strVal = strdup(buffer);
    if(buffer) {
        free(buffer);
    }
}

void libfunc_objecttotalmembers(){ 
    struct avm_memcell *temp;
    unsigned  n = avm_totalactuals();

    if (n != 1 ) {
        char warning_message[300];
        sprintf(warning_message,"one argument (not %d) expected in 'objecttotalmembers'!\n", n);
        avm_error(warning_message);
      executionFinished = 1;
    }else{
      avm_memcellclear(&retval);
      temp = avm_getactual(0);
      retval.type = number_m;
      if(temp -> type == table_m){
        retval.data.numVal = (double) temp ->data.tableVal ->total;
      }else{
        retval.data.numVal = 0;
      }
    }
}
void libfunc_argument(){
    int arg;
    unsigned int n = avm_totalactuals();
    struct avm_memcell *temp;
    unsigned int p = avm_get_envvalue(topsp + AVM_SAVEDTOPSP_OFFSET);
    unsigned int l;
    avm_memcellclear(&retval);

      if(n != 1){
            avm_error("Arguement not expected in strtonum!\n");
            executionFinished = 1;
        }

      if( !p ){
          retval.type = nil_m;
           avm_error("Arguement called outside of function");
          return;
        }else{
          temp = avm_getactual(0);
          if(temp -> type != number_m){
            retval.type = nil_m;
            return;
          }else{
                if(avm_get_envvalue(topsp + AVM_NUMACTUALS_OFFSET) < temp->data.numVal){
                  retval.type = nil_m;
                }else{
                  temp = &stack[p + AVM_STACKENV_SIZE + 1 + arg];
                  avm_assign(&retval , temp); 
                }
          }

      }
}
void libfunc_objectmemberkeys(){ //TODO genika rip pros to telos
   
}
void libfunc_strtonum(){
    unsigned int n = avm_totalactuals();
    double result;

    if(n != 1){
        avm_error("Arguement not expected in strtonum!\n");
        executionFinished = 1;
    }else{
        avm_memcellclear(&retval);
        result = atof(avm_toString(avm_getactual(0)));
        if(result == 0){
            if(!strcmp(avm_toString(avm_getactual(0)), "0")){
                retval.type = number_m;
                retval.data.numVal = result;
            }else{
                retval.type = nil_m;
            }
        }else{
            retval.type = number_m;
            retval.data.numVal = result;
        }
    }
}
void libfunc_objectcopy(){
  unsigned int n = avm_totalactuals();
  avm_memcell *temp;
  int i;
  
  if(n != 1){
    avm_error("Arguement not expected in object copy!\n");
    executionFinished = 1;
  }

  avm_memcellclear(&retval);
  temp = avm_getactual(0);
    if(temp -> type != table_m){
      retval.type = nil_m;
      return;
    }else{
	  avm_assign(&retval , temp);
    }
}



void read_term(FILE* file, char* buffer, int size) {
    char character;
    int i;

    for(i = 0; i < (size - 1); i++){
        character = getc(stdin);

        if (character == EOF || character == '\n') {
            break;
        }
        else{
            buffer[i]=character;
        }
    }

    buffer[i] = '\0';
    return ;
    
}