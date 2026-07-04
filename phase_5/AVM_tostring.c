#include "./lib/AVM.h"

char *avm_toString(avm_memcell *m);

char *number_tostring(avm_memcell *m)
{
    char *result = malloc(sizeof(char) * 100);
    if (result)
    {
        sprintf(result, "%f", m->data.numVal);
        return result;
    }
    printf("Error in number_tostring\n");
    assert(0);
}

char *string_tostring(avm_memcell *m)
{
    return strdup(m->data.strVal);
}

char *bool_tostring(avm_memcell *m)
{
    if (m->data.boolVal)
    {
        return strdup("true");
    }
    else if (!m->data.boolVal)
    {
        return strdup("false");
    }
    else
    {
        printf("Error in bool_tostring\n");
        assert(0);
    }
}





void key_and_value_print(struct avm_table_bucket* tmp, char* result){ //REFACTOR
    strcat(result, " { ");
    strcat(result, avm_toString(tmp->key));
    strcat(result, " : ");

    if(tmp->value->type == table_m) strcat(result, avm_toString(tmp->value));
    else strcat(result, avm_toString(tmp->value));

    strcat(result, " } ");
}


void bucket_runner(struct avm_table_bucket** tmp, char* result){ //REFACTOR
    unsigned int i;
    struct avm_table_bucket* list_runner;

    for(i = 0; i < AVM_TABLE_HASHSIZE; i++){
        if(tmp[i]){
            list_runner = tmp[i];
            while(list_runner){
                key_and_value_print(list_runner, result);
                list_runner = list_runner->next;
            }
        }
    }

}


char* table_tostring(struct avm_memcell* m){
    char *result = (char*)malloc(2 * sizeof(char));
    struct avm_table_bucket **tmp_num, **tmp_str, **tmp_userfunc, **tmp_libfunc, **tmp_bool;

    strcpy(result, "[");

    tmp_num = m->data.tableVal->numIndexed;
    tmp_str = m->data.tableVal->strIndexed;
    tmp_userfunc = m->data.tableVal->userfuncIndexed;
    tmp_libfunc = m->data.tableVal->libfuncIndexed;
    tmp_bool = m->data.tableVal->boolIndexed;

    bucket_runner(tmp_num, result);
    bucket_runner(tmp_str, result);
    bucket_runner(tmp_userfunc, result);
    bucket_runner(tmp_libfunc, result);
    bucket_runner(tmp_bool, result);

    strcat(result, "]");

    return result;
}



char *userfunc_tostring(avm_memcell *m)
{
    char *result = malloc(sizeof(char) * 100);
    if (result)
    {
        sprintf(result, "%d", m->data.funcVal);
        return result;
    }

    printf("Error in userfunc_tostring\n");
    assert(0);
}

char *libfunc_tostring(avm_memcell *m)
{
    char *result = malloc(sizeof(char) * 100);
    if (result)
    {
        sprintf(result, "%s", m->data.libfuncVal);
        return result;
    }

    printf("Error in libfunc_tostring\n");
    assert(0);
}

char *nil_tostring(avm_memcell *m)
{
    char *result = malloc(sizeof(char) * 4);
    if (result)
    {
        sprintf(result, "nill");
        return result;
    }

    printf("Error in nil_tostring\n");
    assert(0);
}

char *undef_tostring(avm_memcell *m)
{
    char *result = malloc(sizeof(char) * 4);
    if (result)
    {
        sprintf(result, "undefined");
        return result;
    }

    printf("Error in undef_tostring\n");
    assert(0);
}

tostring_func_t tostringFuncs[] =
    {
        number_tostring,
        string_tostring,
        bool_tostring,
        table_tostring,
        userfunc_tostring,
        libfunc_tostring,
        nil_tostring,
        undef_tostring};

char *avm_toString(avm_memcell *m)
{
    char *resulut;
    assert(m->type >= 0 && m->type <= undef_m);

    return (*tostringFuncs[m->type])(m);
}
