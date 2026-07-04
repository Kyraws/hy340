#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#define HASH_MULTIPLIER 65599
// Define the maximum size of the hash table
#define MAX_HASH_SIZE 1000

// Define the maximum length of a symbol name
#define MAX_NAME_LENGTH 256

// Define the maximum number of scopes
#define MAX_SCOPE_SIZE 1000

// Define the maximum number of types
#define MAX_TYPE_SIZE 1000


// Define the current scope and block numbers
// static unsigned int current_scope = 0;
// static unsigned int current_block = 0;




/*Types of symbols*/
typedef enum SymbolType {
 GLOBAL,
 LOCALVAR,
 FORMAL,
 USERFUNC,
 LIBFUNC
} types;


typedef struct Function
{
 char *name;
unsigned int scope;
unsigned int line;
} Function; 

typedef struct Variable
{
 char *name;
unsigned int scope;
unsigned int line;
} Variable; 


typedef struct ScopeNode {
    struct SymTableEntry *node;
    struct ScopeNode *next;
} ScopeNode;


//Define the structure of a ScopeNode
typedef struct ScopesList {
    unsigned int scope;
    ScopeNode *list;
    struct ScopesList *next;
    struct ScopesList *prev;
} ScopesList;



// Define the structure of a symbol entry
typedef struct SymTableEntry {
    union {
 Variable *varVal;
 Function *funcVal;
 } value; 
    types type;
    int isActive;
    struct SymTableEntry *next;
} SymTableEntry;



typedef struct SymTable_t{
    unsigned int length;                    // sym table length  
   SymTableEntry *hash_table[MAX_HASH_SIZE];        // hash table
} SymTable;

// Stack data structure
typedef struct {
    int data[MAX_SCOPE_SIZE];
    int top;
} Stack;


static unsigned int hash(const char *pcKey);
SymTable* symboltable_new();
int SymTable_insert(const char *name, unsigned int scope, unsigned int line, types type,int isActive) ;
SymTableEntry *SymTable_lookup_current(const char *name, unsigned int current_scope);
SymTableEntry *SymTable_lookup_all(const char *name, int func_scope, int scope);
void init_library_functions() ;
int is_library(const char * name);
void print_sym_table(SymTable *symTable,int max_scope);
void SymTable_hide(unsigned int scope);
int SymTable_insert_lib(const char *name, unsigned int scope, unsigned int line, types type,int isActive);

void ScopeNode_create();
void ScopeNode_insert(unsigned int scope, SymTableEntry *value);
void ScopeNode_print();

void initCanary();

void push(int x);
int pop();
int top();