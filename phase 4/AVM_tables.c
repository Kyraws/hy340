#include "./lib/AVM.h"

static unsigned int hash_func(const char *pcKey)
{
    size_t ui;
    unsigned int uiHash = 0U;

    for (ui = 0U; pcKey[ui] != '\0'; ui++)
        uiHash = uiHash * HASH_MULTIPLIER + pcKey[ui];

    return uiHash % MAX_HASH_SIZE;
}
void avm_tableincrefcounter(avm_table* t){
    ++t->refCounter;
}

void avm_tabledecrefcounter ( avm_table* t){
    assert(t->refCounter > 0);
    if(--t->refCounter == 0)
        avm_tabledestroy(t);
}
//Logika komple
void avm_tabledestroy(avm_table* t){
    avm_tablebucketsdestroy(t->strIndexed);
    avm_tablebucketsdestroy(t->numIndexed);
    avm_tablebucketsdestroy(t->userfuncIndexed);
    avm_tablebucketsdestroy(t->libfuncIndexed);
    avm_tablebucketsdestroy(t->boolIndexed);
    free(t);
}

void avm_tablebucketsdestroy(avm_table_bucket** p){
    unsigned i;
    avm_table_bucket* b , *del ;
    for(i = 0 ; i < AVM_TABLE_HASHSIZE ; ++i , ++p){
        for(b = *p ; b;){
            del = b ;
            b = b->next;
            avm_memcellclear(del->key);
            avm_memcellclear(del->value);
            free(del);
        }
        p[i] = (avm_table_bucket*) 0;
    }
}

void avm_memcellclear(avm_memcell* m){
    if(m->type == string_m){
        assert(m->data.strVal);
        free(m->data.strVal);

    }else if(m->type == table_m){
        assert(m->data.tableVal);
        avm_tabledecrefcounter(m->data.tableVal);
        
    }
    
    m->type = undef_m;
}

void avm_tablebucketsinit(avm_table_bucket** p){
     unsigned i;
    for(i = 0 ; i < AVM_TABLE_HASHSIZE ;++i){
        p[i] = (avm_table_bucket*) 0;
    }
}

avm_table* avm_tablenew(){
    avm_table* t = (avm_table*) malloc(sizeof(avm_table));
    AVM_WIPEOUT(*t);
    t->refCounter = 0;
    t->total = 0;
    avm_tablebucketsinit(t->numIndexed);
    avm_tablebucketsinit(t->strIndexed);
    avm_tablebucketsinit(t->userfuncIndexed);
    avm_tablebucketsinit(t->libfuncIndexed);
    avm_tablebucketsinit(t->boolIndexed);
    return t;
}
avm_memcell* avm_tablegetelem (avm_table* table,avm_memcell* index){
//    unsigned pos;
//     avm_table_bucket* bucket;
//     assert(index);
//     assert(table);
//     pos = hash_func(avm_tostring(index));
//     assert(pos < AVM_TABLE_HASHSIZE);
//     if(index->type == number_m){
//         bucket = table->numIndexed[pos];
//         if(bucket && bucket->key.data.numVal == index->data.numVal)
//             return &bucket->value;
//     }
//     else if(index->type == string_m){
//         bucket = table->strIndexed[pos];
//         if(bucket && strcmp(bucket->key.data.strVal, index->data.strVal) == 0)
//             return &bucket->value;
//     }
//     else if(index->type == bool_m){
//         bucket = table->boolIndexed[pos];
//         if(bucket && bucket->key.data.boolVal == index->data.boolVal)
//             return &bucket->value;
//     }
//     else if(index->type == userfunc_m){
//         bucket = table->userfuncIndexed[pos];
//         if(bucket && bucket->key.data.funcVal == index->data.funcVal)
//             return &bucket->value;
//     }
//     else if(index->type == libfunc_m){
//         bucket = table->libfuncIndexed[pos];
//         if(bucket && strcmp(bucket->key.data.libfuncVal, index->data.libfuncVal) == 0)
//             return &bucket->value;
//     }
//     assert(0);
}