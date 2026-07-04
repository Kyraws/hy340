#include <string.h>
#include <stdlib.h>
#include "symbol.h"

void purple()
{
    printf("\033[0;35m");
}

void red()
{
    printf("\033[1;31m");
}

void reset()
{
    printf("\033[0m");
}

SymTableEntry *hash_table[MAX_HASH_SIZE];
ScopesList *scope_list;
ScopesList *tail;
Stack *func_scope_stack;
SymTableEntry *SymError;

// Generic SymTableEntry error

// Pushes an element onto the top of the stack
void push(int x)
{
    if (func_scope_stack->top == MAX_SCOPE_SIZE - 1)
    {
        printf("Error: Stack overflow\n");
        exit(EXIT_FAILURE);
    }
    func_scope_stack->top++;
    func_scope_stack->data[func_scope_stack->top] = x;
}

// Removes and returns the top element from the stack
int pop()
{
    if (func_scope_stack->top == -1)
    {
        printf("Error: Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    int x = func_scope_stack->data[func_scope_stack->top];
    func_scope_stack->top--;
    return x;
}

// Returns the top element of the stack without removing it
int top()
{
    return func_scope_stack->top;
}

/* Return a hash code for pcKey. */
static unsigned int hash(const char *pcKey)
{
    size_t ui;
    unsigned int uiHash = 0U;
    for (ui = 0U; pcKey[ui] != '\0'; ui++)
        uiHash = uiHash * HASH_MULTIPLIER + pcKey[ui];
    return uiHash % MAX_HASH_SIZE;
}

SymTable *symboltable_new()
{
    SymTable *symTable;
    int i;

    symTable = (struct SymTable_t *)malloc(sizeof(struct SymTable_t));
    for (i = 0; i < MAX_HASH_SIZE; i++)
    {
        symTable->hash_table[i] = NULL;
    }

    symTable->length = 0;

    ScopeNode_create();
    func_scope_stack = (Stack *)malloc(sizeof(Stack));
    func_scope_stack->top = -1;

    init_library_functions(symTable);

    initCanary();

    return symTable;
}

void initCanary()
{
    SymError = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    SymError->isActive = 0;
    SymError->type = 0;
    SymError->next = NULL;
    SymError->value.varVal = (Variable *)malloc(sizeof(Variable));
    SymError->value.varVal->name = (char *)malloc(sizeof(char) * MAX_NAME_LENGTH);
    strcpy(SymError->value.varVal->name, "Error");
}

void ScopeNode_insert(unsigned int scope, SymTableEntry *node)
{
    ScopesList *temp = scope_list;
    while (temp->scope != scope && temp->next != NULL)
    {
        temp = temp->next;
    }

    if (temp->scope == scope)
    {
        ScopeNode *innerList = temp->list;
        if (innerList == NULL)
        {
            ScopeNode *new_node = (ScopeNode *)malloc(sizeof(ScopeNode));
            new_node->node = node;
            new_node->next = NULL;
            temp->list = new_node; // Error?
            return;
        }
        while (innerList->next != NULL)
        {
            innerList = innerList->next;
        }
        ScopeNode *new_node = (ScopeNode *)malloc(sizeof(ScopeNode));
        new_node->node = node;
        new_node->next = NULL;
        innerList->next = new_node;
        // printf("Scope::Succesfully inserted %s scope: %d line: %d type: %d active:%d\n", node->value.varVal->name, node->value.varVal->scope, node->value.varVal->line, node->type, node->isActive);
    }
    else
    {
        ScopesList *new_scope = (ScopesList *)malloc(sizeof(ScopesList));
        new_scope->scope = scope;
        new_scope->next = NULL;
        new_scope->prev = temp;

        ScopeNode *new_node = (ScopeNode *)malloc(sizeof(ScopeNode));
        new_node->node = node;
        new_node->next = NULL;

        new_scope->list = new_node;
        temp->next = new_scope; // Error?
        tail = new_scope;       // Error?
        // printf("Scope::Succesfully inserted %s scope: %d line: %d type: %d active:%d\n", new_node->node->value.varVal->name, new_node->node->value.varVal->scope, new_node->node->value.varVal->line, new_node->node->type, new_node->node->isActive);
    }
}

void ScopeNode_print()
{
    ScopesList *temp = scope_list;
    while (temp != NULL)
    {
        printf("Scope: %d\n", temp->scope);
        ScopeNode *innerList = temp->list;
        while (innerList != NULL)
        {
            if (innerList->node->type == 0 || innerList->node->type == 1 || innerList->node->type == 2)
            {
                printf("Name: %s\n", innerList->node->value.varVal->name);
            }
            else
            {
                printf("Name: %s\n", innerList->node->value.funcVal->name);
            }
            innerList = innerList->next;
        }
        temp = temp->next;
    }
}

// Define a function to insert a new symbol into the symbol table
int SymTable_insert(const char *name, unsigned int scope, unsigned int line, types type, int isActive)
{
    // Check if the symbol name is too long
    if (strlen(name) >= MAX_NAME_LENGTH)
    {
        return 0;
    }
    if (is_library(name))
    {
        red();
        printf("ERROR:");
        reset();
        printf("The symbol  %s is a library function Line:%d\n", name, line);
        return 2;
    }
    // printf("Currently in insert function");
    //  Check if the scope and block numbers are valid
    if (scope >= MAX_SCOPE_SIZE)
    {
        return 0;
    }

    // Calculate the hash value of the symbol name
    unsigned int hash_val = hash(name);
    // printf("Currently in hashing value");
    //  Search for the symbol in the hash table
    // printf("Checking if symbol exists in the same scope");

    // printf("Entering new symbol");
    // Create a new symbol entry
    SymTableEntry *new_entry = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    if (type == GLOBAL || type == LOCALVAR || type == FORMAL)
    {
        new_entry->value.varVal = (Variable *)malloc(sizeof(Variable));
        new_entry->value.varVal->name = (char *)malloc(sizeof(char) * MAX_NAME_LENGTH);
        strcpy(new_entry->value.varVal->name, name);
        new_entry->value.varVal->scope = scope;
        new_entry->value.varVal->line = line;
        new_entry->type = type;
        if (hash_table[hash_val] == NULL)
        {
            new_entry->next = NULL;
            hash_table[hash_val] = new_entry;
        }
        else
        {
            new_entry->next = hash_table[hash_val]->next;
            hash_table[hash_val]->next = new_entry;
        }
        new_entry->isActive = isActive;
        // printf("Succesfully inserted %s scope: %d line: %d type: %d active:%d\n", new_entry->value.varVal->name, new_entry->value.varVal->scope, new_entry->value.varVal->line, new_entry->type, new_entry->isActive);
    }
    else
    {
        new_entry->value.funcVal = (Function *)malloc(sizeof(Function));
        new_entry->value.funcVal->name = (char *)malloc(sizeof(char) * MAX_NAME_LENGTH);
        strcpy(new_entry->value.funcVal->name, name);
        new_entry->value.funcVal->scope = scope;
        new_entry->value.funcVal->line = line;
        new_entry->type = type;
        if (hash_table[hash_val] == NULL)
        {
            new_entry->next = NULL;
            hash_table[hash_val] = new_entry;
        }
        else
        {
            new_entry->next = hash_table[hash_val]->next;
            hash_table[hash_val]->next = new_entry;
        }
        new_entry->isActive = isActive;
        // printf("Succesfully inserted %s scope: %d line: %d type: %d active:%d\n", new_entry->value.funcVal->name, new_entry->value.funcVal->scope, new_entry->value.funcVal->line, new_entry->type, new_entry->isActive);
    }
    ScopeNode_insert(scope, new_entry);
    return 1;
}

SymTableEntry *SymTable_lookup_current(const char *name, unsigned int current_scope)
{
    unsigned int hash_val = hash(name);
    SymTableEntry *entry = hash_table[hash_val];
    while (entry != NULL)
    {
        if (entry->type == GLOBAL || entry->type == LOCALVAR || entry->type == FORMAL)
        {
            if ((strcmp(entry->value.varVal->name, name) == 0 && entry->value.varVal->scope == current_scope) && (entry->isActive == 1))
            {
                return entry;
            }
        }

        else if (entry->type == USERFUNC || entry->type == LIBFUNC) // Error?
        {
            if ((strcmp(entry->value.funcVal->name, name) == 0 && entry->value.funcVal->scope == current_scope) && (entry->isActive == 1))
            {
                return entry;
            }
        }
        entry = entry->next;
    }
    return NULL;
}

SymTableEntry *SymTable_lookup_global(const char *name)
{
    // TODO monh diafora einai oti sto current elegxoume gia ta libfunction
}

SymTableEntry *SymTable_lookup_all(const char *name, int func_scope, int current_scope)
{
    // printf("Lookupall\n");
    int i;
    ScopesList *temp = tail;
    if (temp == NULL)
    {
        return NULL;
    }

    for (i = current_scope; i >= 0; i--)
    {
        // printf("Lookup with name %s func_scope %d current_scope %d\n", name, func_scope, i);
        // printf("Scope %d\n", temp->scope);
        while (temp->scope >= 0)
        {

            ScopeNode *temp2 = temp->list;

            while (temp2 != NULL)
            {
                SymTableEntry *entry = temp2->node;
                // if (temp->scope != 0)
                // {
                //     printf("Entry name %s type %d\n", entry->value.varVal->name, entry->type);
                // }
                if (entry->type == GLOBAL || entry->type == LOCALVAR || entry->type == FORMAL)
                {

                    if (strcmp(entry->value.varVal->name, name) == 0 && (entry->isActive == 1))
                    {
                        // printf("entry scope : %d func_scope: %d\n ",entry->value.varVal->scope,func_scope);
                        if (entry->value.varVal->scope >= func_scope || entry->value.varVal->scope == 0) // Mporei na exei 8ema to >=
                        {
                            // printf("Found %s in scope %d\n", name, current_scope);
                            return entry;
                        }
                        else
                        {
                            printf("Cannot access %s in scope %d\n", name, current_scope);
                            return SymError; // Error? Na doume ti 8a epistrefoume
                        }
                    }
                }
                else if (entry->type == USERFUNC || entry->type == LIBFUNC)
                {
                    if (strcmp(entry->value.funcVal->name, name) == 0 && (entry->isActive == 1))
                    {

                        if (entry->value.funcVal->scope >= func_scope || entry->value.funcVal->scope == 0) // Mporei na exei 8ema to >=
                        {

                            return entry;
                        }
                        else
                        {
                            printf("Cannot access %s in scope %d\n", name, current_scope);
                            return NULL; // Error? Na doume ti 8a epistrefoume
                        }
                    }
                }
                temp2 = temp2->next;
            }
            // printf("Hello\n");
            if (temp->prev == NULL)
            {
                break;
            }
            temp = temp->prev;
        }
    }
    // printf("Return NULL\n");
    return NULL;
}

void ScopeNode_create()
{
    scope_list = (ScopesList *)malloc(sizeof(ScopesList));
    scope_list->list = NULL;
    scope_list->scope = 0;
    scope_list->next = NULL;
    scope_list->prev = NULL;
    tail = scope_list;

    // printf("Scope list created\n");
}

// Define a function to initialize the library functions
void init_library_functions()
{
    // Initialize the print function
    SymTable_insert_lib("print", 0, 0, LIBFUNC, 1);

    // Initialize the input function
    SymTable_insert_lib("input", 0, 0, LIBFUNC, 1);

    // Initialize the objectmemberkeys function
    SymTable_insert_lib("objectmemberkeys", 0, 0, LIBFUNC, 1);

    // Initialize the objecttotalmembers function
    SymTable_insert_lib("objecttotalmembers", 0, 0, LIBFUNC, 1);

    // Initialize the objectcopy function
    SymTable_insert_lib("objectcopy", 0, 0, LIBFUNC, 1);

    // Initialize the totalarguments function
    SymTable_insert_lib("totalarguments", 0, 0, LIBFUNC, 1);

    // Initialize the argument function
    SymTable_insert_lib("argument", 0, 0, LIBFUNC, 1);

    // Initialize the typeof function
    SymTable_insert_lib("typeof", 0, 0, LIBFUNC, 1);

    // Initialize the strtonum function
    SymTable_insert_lib("strtonum", 0, 0, LIBFUNC, 1);

    // Initialize the sqrt function
    SymTable_insert_lib("sqrt", 0, 0, LIBFUNC, 1);

    // Initialize the cos function
    SymTable_insert_lib("cos", 0, 0, LIBFUNC, 1);

    // Initialize the sin function
    SymTable_insert_lib("sin", 0, 0, LIBFUNC, 1);
}

/*Function to compare name to library functions*/
int is_library(const char *name)
{
    if (!strcmp(name, "print") ||
        !strcmp(name, "input") ||
        !strcmp(name, "objectmemberkeys") ||
        !strcmp(name, "objecttotalmembers") ||
        !strcmp(name, "objectcopy") ||
        !strcmp(name, "totalarguments") ||
        !strcmp(name, "argument") ||
        !strcmp(name, "typeof") ||
        !strcmp(name, "strtonum") ||
        !strcmp(name, "sqrt") ||
        !strcmp(name, "cos") ||
        !strcmp(name, "sin"))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void print_sym_table(SymTable *symTable, int max_scope)
{
    SymTableEntry *entry = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    int i;
    int scope = 0;
    // Edw exw balei 5 prepei na perasoyme to max scope apo to main
    while (scope <= max_scope)
    {
        printf("----------------- Scope #%d -----------------\n", scope);
        for (i = 0; i < MAX_HASH_SIZE; i++)
        {
            entry = hash_table[i];
            while (entry != NULL)
            {
                if (entry->value.funcVal->scope == scope || entry->value.varVal->scope == scope)
                {
                    if (entry->type == GLOBAL)
                    {
                        printf("\"%s\" [global variable] (line %d) (scope %d) (active %d)\n", entry->value.varVal->name, entry->value.varVal->line, entry->value.varVal->scope, entry->isActive);
                    }
                    else if (entry->type == LOCALVAR)
                    {
                        printf("\"%s\" [local variable] (line %d) (scope %d) (active %d)\n", entry->value.varVal->name, entry->value.varVal->line, entry->value.varVal->scope, entry->isActive);
                    }
                    else if (entry->type == FORMAL)
                    {
                        printf("\"%s\" [formal arguement] (line %d) (scope %d)\n", entry->value.varVal->name, entry->value.varVal->line, entry->value.varVal->scope);
                    }
                    else if (entry->type == USERFUNC)
                    {
                        printf("\"%s\" [user function] (line %d) (scope %d)\n", entry->value.funcVal->name, entry->value.funcVal->line, entry->value.funcVal->scope);
                    }
                    else if (entry->type == LIBFUNC)
                    {
                        // printf("\"%s\" [library function] (line %d) (scope %d)\n", entry->value.funcVal->name, entry->value.funcVal->line, entry->value.funcVal->scope);
                    }
                }
                entry = entry->next;
            }
        }
        scope++;
    }
}

void SymTable_hide(unsigned int scope)
{
    ScopesList *temp = scope_list;
    while (temp != NULL)
    {
        if (temp->scope == scope)
        {
            while (temp->list != NULL)
            {
                temp->list->node->isActive = 0;
                temp->list = temp->list->next;
            }
            break;
        }
        temp = temp->next;
    }
}

// Define a function to insert a new symbol into the symbol table
int SymTable_insert_lib(const char *name, unsigned int scope, unsigned int line, types type, int isActive)
{
    // Check if the symbol name is too long
    if (strlen(name) >= MAX_NAME_LENGTH)
    {
        return 0;
    }
    // printf("Currently in insert function");
    //  Check if the scope and block numbers are valid
    if (scope >= MAX_SCOPE_SIZE)
    {
        return 0;
    }

    // Calculate the hash value of the symbol name
    unsigned int hash_val = hash(name);
    // printf("Currently in hashing value");
    //  Search for the symbol in the hash table
    // printf("Checking if symbol exists in the same scope");
    // printf("Entering new symbol");
    //  Create a new symbol entry
    SymTableEntry *new_entry = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    new_entry->value.funcVal = (Function *)malloc(sizeof(Function));
    new_entry->value.funcVal->name = (char *)malloc(sizeof(char) * MAX_NAME_LENGTH);
    strcpy(new_entry->value.funcVal->name, name);
    new_entry->value.funcVal->scope = scope;
    new_entry->value.funcVal->line = line;
    new_entry->type = type;
    if (hash_table[hash_val] == NULL)
    {
        new_entry->next = NULL;
        hash_table[hash_val] = new_entry;
    }
    else
    {
        new_entry->next = hash_table[hash_val]->next;
        hash_table[hash_val]->next = new_entry;
    }
    new_entry->isActive = isActive;
    // printf("Succesfully inserted %s scope: %d line: %d type: %d block:%d active:%d\n",new_entry->name,new_entry->scope,new_entry->line,new_entry->type,new_entry->block,new_entry->isActive);
    ScopeNode_insert(scope, new_entry);
    return 1;
}