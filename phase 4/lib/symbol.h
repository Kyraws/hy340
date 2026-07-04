#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#ifndef SYMBOLH
#define SYMBOLH
#include "SymbolError.h"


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
static unsigned int current_scope = 0;
static unsigned int current_block = 0;

typedef enum scopespace_t{ programvar, functionlocal, formalarg }scopespace_t;

/*Types of symbols*/
typedef enum SymbolType 
{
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

// Define the structure of a symbol entry
typedef struct SymTableEntry 
{
    union 
    {
        Variable *varVal;
        Function *funcVal;
    } value;


    //Pragmata 4hs fashs
    enum scopespace_t space;
    unsigned int offset;
    unsigned taddress;
    unsigned iadress;
    types type;
    unsigned int block;
    int isActive;
    struct SymTableEntry *next;
} SymTableEntry;

typedef struct SymTable_t
{
    unsigned int length;                             // sym table length  
    SymTableEntry *hash_table[MAX_HASH_SIZE];        // hash table
} SymTable;

typedef struct Symbol_in_scope
{
    SymTableEntry *node;
    struct Symbol_in_scope *next;
} Symbol_in_scope;

typedef struct ScopesList 
{
    unsigned int scope;
    Symbol_in_scope *list;
    struct ScopesList *next;
    struct ScopesList *prev;
} ScopesList;

typedef struct Stack
{
    int data[MAX_SCOPE_SIZE];
    int top;
} Stack;

/// @brief the function that generates a hash value given an entry name
/// @param pcKey the name of the entry to be hashed
/// @return the hash value generated
static unsigned int hash(const char *pcKey);

/// @brief creates an empty hash table and returns a pointer to it
/// @return a pointer to the hash table
SymTable* SymTable_new();

/// @brief inserts a new symbol to the hash table and returns a status code
/// @param name the name of the symbol
/// @param scope the scope of the symbol
/// @param line the line in the file the symbol appears
/// @param type 0 for global, 1 for local variable, 2 for formal, 3 for user-def function, 4 for library function
/// @param isActive indicates whether the symbol is active in the current scope, inactive symbols are ignored when checking for duplicates
/// @return -1 if symbol exists already, 0 for scope/block conflict, 1 for success, 2 if the inserted symbol is a library function 
int SymTable_insert(const char *name, unsigned int scope, unsigned int line, types type, int isActive);

/// @brief scans the hash tabel for a symbol with the same name in the same scope 
/// @param name the name to be searched for duplicates
/// @param scope the scope to scan for the symbol
/// @return a pointer to the symbol that exists in the hash table, NULL if it doesn't
SymTableEntry *SymTable_lookup(const char *name, unsigned int scope);

/// @brief scans the whole hash table for an active symbol of the same name
/// @param name the name to be searched foor in nthe hash table
/// @param funnction_scope 
/// @param currrent_scope the current scope we want to search, deincrementing
/// @return a pointer to the symbol that exists in the hash table, NULL if it doesn't
SymTableEntry *SymTable_lookup_all_scopes(const char *name, int function_scope, int current_scope);

/// @brief inits the library funcs and inserts them to the hash table
void init_library_functions();

/// @brief compares the name given with the names of all the library funcs
/// @param name 
/// @return 1 if match is found 
///         0 if not
int is_library(const char * name);

/// @brief prints the whole hash table, from scope 0 up to max_scope, along with info for each symbol
/// @param symTable the hash table
/// @param max_scope the max scope up to which we will print
void SymTable_print(SymTable *symTable, int max_scope);

/// @brief hides all the symbols that have the scope given
/// @param scope the scope of the symbbols to hide
void SymTable_hide(unsigned int scope);

/// @brief inserts a new library function with the given params to the hash table
/// @param name the name of the library funcntion
/// @param scope the scope of the library function, always 0
/// @param line always 0
/// @param type always LIBFUNC
/// @param isActive always active, = 1
/// @return 1 for successful insertion
///         0 for failure
int SymTable_insert_lib(const char *name);


//------------------------SYMBOL LIST FUNCTIONS---------------------------


/// @brief inits the scopeslist
void Symbol_in_scope_create();

/// @brief inserts a symbol into a list according to its scope
/// @param scope the scope of the list to insert the symbol to
/// @param node the symbol to insert
void Symbol_in_scope_insert(unsigned int scope, SymTableEntry *node);

/// @brief prints the scopeslist
void Symbol_in_scope_print();


//------------------------STACK FUNCTIONS---------------------------------

/// @brief pushes a new function scope to the stack
/// @param x the functionn scope to be pushed
void push_Stack(int x);

/// @brief removes the top element from the stack and returns it
/// @return the top element of the stack
int pop_Stack();

/// @brief returns the top element of the function scope stack
/// @return the top element
int top_Stack();

void push_Loop(int x);
int pop_Loop();
int top_Loop();


/*Offsets gia thn 4h fash*/


scopespace_t currscopespace();

unsigned currscopeoffset();

void inccurrscopeoffset();

void enterscopespace();

void exitscopecounter();

void resetformalargsoffset();

void resetfunctionlocalsoffset();

void restorecurrscopeoffset(unsigned n);

#endif