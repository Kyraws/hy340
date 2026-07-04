#include "./lib/symbol.h"

SymTableEntry *hash_table[MAX_HASH_SIZE];
ScopesList *list;
ScopesList *tail;
Stack * func_scope_stack;
Stack * loop_scope_stack;
SymTableEntry *SymError;

/// @brief generates a hash code for the given key
/// @param pcKey the string based on which the hash value is generated
/// @return the generated hash value of the given key
static unsigned int hash(const char *pcKey)
{
    size_t ui;
    unsigned int uiHash = 0U;

    for (ui = 0U; pcKey[ui] != '\0'; ui++)
        uiHash = uiHash * HASH_MULTIPLIER + pcKey[ui];

    return uiHash % MAX_HASH_SIZE;
}

/// @brief creates an empty hash table and returns a pointer to it
/// @return a pointer to the hash table
SymTable *SymTable_new()
{
    SymTable *symTable;
    int i;
    symTable = (struct SymTable_t *)malloc(sizeof(struct SymTable_t));
    for (i = 0; i < MAX_HASH_SIZE; i++)
    {
        symTable->hash_table[i] = NULL;
    }

    symTable->length = 0;

    func_scope_stack = (Stack *)malloc(sizeof(Stack));
    func_scope_stack->top = -1;
    loop_scope_stack = (Stack *)malloc(sizeof(Stack));
    loop_scope_stack->top = -1;
    Symbol_in_scope_create();

    init_library_functions(symTable);

    initCanary();

    return symTable;
}

/// @brief inserts a new symbol to the hash table and returns a status code
/// @param name the name of the symbol
/// @param scope the scope of the symbol
/// @param line the line in the file the symbol appears
/// @param type 0 for global, 1 for local variable, 2 for formal, 3 for user-def function, 4 for library function
/// @param isActive indicates whether the symbol is active in the current scope, inactive symbols are ignored when checking for duplicates
/// @return -1 if symbol exists already, 0 for scope/block conflict, 1 for success, 2 if the inserted symbol is a library function
int SymTable_insert(const char *name, unsigned int scope, unsigned int line, types type, int isActive)
{
    // Check if the symbol name is too long
    if (strlen(name) >= MAX_NAME_LENGTH)
        return 0;

    if (is_library(name))
    {
        red();
        printf("ERROR:");
        reset();
        printf("The symbol  %s is a library function Line:%d\n", name, line);
        return 2;
    }
    //  Check if the scope and block numbers are valid
    if (scope >= MAX_SCOPE_SIZE)
        return 0;

    // Calculate the hash value of the symbol name
    unsigned int hash_val = hash(name);
    //  Search for the symbol in the hash table
    SymTableEntry *new_entry = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    if (type == GLOBAL || type == LOCALVAR || type == FORMAL)
    {
        new_entry->value.varVal = (Variable *)malloc(sizeof(Variable));
        new_entry->value.varVal->name = malloc(sizeof(char *) * MAX_NAME_LENGTH);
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
    }
    else
    {
        new_entry->value.funcVal = (Function *)malloc(sizeof(Function));
        new_entry->value.funcVal->name = malloc(sizeof(char *) * MAX_NAME_LENGTH);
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
    }
    Symbol_in_scope_insert(scope, new_entry);

    return 1;
}

/// @brief scans the hash tabel for a symbol with the same name in the same scope
/// @param name the name to be searched for duplicates
/// @param scope the scope to scan for the symbol
/// @return a pointer to the symbol that exists in the hash table, NULL if it doesn't
SymTableEntry *SymTable_lookup(const char *name, unsigned int scope)
{
    // Calculate the hash value of the symbol name
    unsigned int hash_val = hash(name);

    // Search for the symbol in the hash table
    SymTableEntry *entry = hash_table[hash_val];

    while (entry != NULL)
    {
        if (entry->type == GLOBAL || entry->type == LOCALVAR || entry->type == FORMAL)
        {

            if ((strcmp(entry->value.varVal->name, name) == 0 && entry->value.varVal->scope == scope && entry->isActive == 1))
                return entry;
        }
        else if (entry->type == USERFUNC || entry->type == LIBFUNC) // Error?
        {
            if (strcmp(entry->value.funcVal->name, name) == 0 && entry->value.funcVal->scope == scope && entry->isActive == 1)
                return entry;
        }
        entry = entry->next;
    }
    return NULL; // The symbol doesn't exist in the symbol table
}

/// @brief scans the whole hash table for an active symbol of the same name
/// @param name the name to be searched foor in nthe hash table
/// @param function_scope
/// @param currrent_scope the current scope we want to search, deincrementing
/// @return a pointer to the symbol that exists in the hash table, NULL if it doesn't
SymTableEntry *SymTable_lookup_all_scopes(const char *name, int function_scope, int current_scope)
{
    int i;
    ScopesList *temp = tail;

    if (temp == NULL)
        return NULL;

    for (i = current_scope; i >= 0; i--)
    {
        while (temp->scope >= 0)
        {
            Symbol_in_scope *temp2 = temp->list;

            while (temp2 != NULL)
            {
                SymTableEntry *entry = temp2->node;

                if (entry->type == GLOBAL || entry->type == LOCALVAR || entry->type == FORMAL)
                {

                    if (strcmp(entry->value.varVal->name, name) == 0 && (entry->isActive == 1))
                    {

                        if (entry->value.varVal->scope >= function_scope || entry->value.varVal->scope == 0)
                            return entry;
                        else
                        {
                            return SymError; // Error? Na doume ti 8a epistrefoume
                        }
                    }
                }
                else if (entry->type == USERFUNC || entry->type == LIBFUNC)
                {
                    if (strcmp(entry->value.funcVal->name, name) == 0 && (entry->isActive == 1))
                    {
                        return entry;
                    }
                }
                temp2 = temp2->next;
            }
            if (temp->prev == NULL)
                break;
            temp = temp->prev;
        }
    }

    return NULL;
}

/// @brief inits the library funcs and inserts them to the hash table
void init_library_functions()
{
    // Initialize the print function
    SymTable_insert_lib("print");
    // Initialize the input function
    SymTable_insert_lib("input");
    // Initialize the objectmemberkeys function
    SymTable_insert_lib("objectmemberkeys");
    // Initialize the objecttotalmembers function
    SymTable_insert_lib("objecttotalmembers");
    // Initialize the objectcopy function
    SymTable_insert_lib("objectcopy");
    // Initialize the totalarguments function
    SymTable_insert_lib("totalarguments");
    // Initialize the argument function
    SymTable_insert_lib("argument");
    // Initialize the typeof function
    SymTable_insert_lib("typeof");
    // Initialize the strtonum function
    SymTable_insert_lib("strtonum");
    // Initialize the sqrt function
    SymTable_insert_lib("sqrt");
    // Initialize the cos function
    SymTable_insert_lib("cos");
    // Initialize the sin function
    SymTable_insert_lib("sin");
}

/// @brief compares the name given with the names of all the library funcs
/// @param name the name given to compare with each library function's name
/// @return 1 if match is found
///         0 if not
int is_library(const char *name)
{
    if (!strcmp(name, "print") || !strcmp(name, "input") || !strcmp(name, "objectmemberkeys") || !strcmp(name, "objecttotalmembers") || !strcmp(name, "objectcopy") || !strcmp(name, "totalarguments") || !strcmp(name, "argument") || !strcmp(name, "typeof") || !strcmp(name, "strtonum") || !strcmp(name, "sqrt") || !strcmp(name, "cos") || !strcmp(name, "sin"))
        return 1;
    else
        return 0;
}

/// @brief prints the whole hash table, from scope 0 up to max_scope, along with info for each symbol
/// @param symTable the hash table
/// @param max_scope the max scope up to which we will print
void SymTable_print(SymTable *symTable, int max_scope)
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
                if (entry->value.funcVal->scope == scope // an edw douleuei swsta tote paizei oles oi if LIBFUNC na nai axrhstes
                    || entry->value.varVal->scope == scope)
                {
                    if (entry->type == GLOBAL)
                        printf("\"%s\" [global variable] (line %d) (scope %d)\n", entry->value.varVal->name, entry->value.varVal->line, entry->value.varVal->scope);
                    else if (entry->type == LOCALVAR)
                        printf("\"%s\" [local variable] (line %d) (scope %d)\n", entry->value.varVal->name, entry->value.varVal->line, entry->value.varVal->scope);
                    else if (entry->type == FORMAL)
                        printf("\"%s\" [formal arguement] (line %d) (scope %d)\n", entry->value.varVal->name, entry->value.varVal->line, entry->value.varVal->scope);
                    else if (entry->type == USERFUNC)
                        printf("\"%s\" [user function] (line %d) (scope %d)\n", entry->value.funcVal->name, entry->value.funcVal->line, entry->value.funcVal->scope);
                    else if (entry->type == LIBFUNC)
                        printf("\"%s\" [library function] (line %d) (scope %d)\n", entry->value.funcVal->name, entry->value.funcVal->line, entry->value.funcVal->scope);
                }
                entry = entry->next;
            }
        }
        scope++;
    }
}

/// @brief hides all the symbols that have the scope given
/// @param scope the scope of the symbbols to hide
void SymTable_hide(unsigned int scope)
{
    ScopesList *temp = list;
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

/// @brief inserts a new library function with the given params to the hash table
/// @param name the name of the library funcntion
/// @param scope the scope of the library function, always 0
/// @param line always 0
/// @param type always LIBFUNC
/// @param isActive always active, = 1
/// @return 1 for successful insertion
///         0 for failure
int SymTable_insert_lib(const char *name)
{
    // Check if the symbol name is too long
    if (strlen(name) >= MAX_NAME_LENGTH)
        return 0;

    // Calculate the hash value of the symbol name
    unsigned int hash_val = hash(name);

    //  Create a new symbol entry
    SymTableEntry *new_entry = (SymTableEntry *)malloc(sizeof(SymTableEntry));
    new_entry->value.funcVal = (Function *)malloc(sizeof(Function));
    new_entry->value.funcVal->name = malloc(sizeof(char *) * MAX_NAME_LENGTH);
    strcpy(new_entry->value.funcVal->name, name);
    new_entry->value.funcVal->scope = 0;
    new_entry->value.funcVal->line = 0;
    new_entry->type = LIBFUNC;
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
    new_entry->isActive = 1;
    Symbol_in_scope_insert(0, new_entry);

    return 1;
}

//------------------------SYMBOL LIST FUNCTIONS---------------------------

/// @brief inits the scopeslist
void Symbol_in_scope_create()
{
    list = (ScopesList *)malloc(sizeof(ScopesList));
    list->list = NULL;
    list->scope = 0;
    list->next = NULL;
    list->prev = NULL;
    tail = list;
}

/// @brief inserts a symbol into a list according to its scope
/// @param scope the scope of the list to insert the symbol to
/// @param node the symbol to insert
void Symbol_in_scope_insert(unsigned int scope, SymTableEntry *node)
{
    ScopesList *temp = list;
    while (temp->scope != scope && temp->next != NULL)
        temp = temp->next;

    if (temp->scope == scope)
    {
        Symbol_in_scope *innerList = temp->list;
        if (innerList == NULL)
        {
            Symbol_in_scope *new_node = (Symbol_in_scope *)malloc(sizeof(Symbol_in_scope));
            new_node->node = node;
            new_node->next = NULL;
            temp->list = new_node; // Error?
            return;
        }

        while (innerList->next != NULL)
            innerList = innerList->next;

        Symbol_in_scope *new_node = (Symbol_in_scope *)malloc(sizeof(Symbol_in_scope));
        new_node->node = node;
        new_node->next = NULL;
        innerList->next = new_node;
    }
    else
    {
        ScopesList *new_scope = (ScopesList *)malloc(sizeof(ScopesList));
        new_scope->scope = scope;
        new_scope->next = NULL;
        new_scope->prev = temp;

        Symbol_in_scope *new_node = (Symbol_in_scope *)malloc(sizeof(Symbol_in_scope));
        new_node->node = node;
        new_node->next = NULL;

        new_scope->list = new_node;
        temp->next = new_scope; // Error?
        tail = new_scope;       // Error?
    }
}

/// @brief prints the scopeslist
void Symbol_in_scope_print()
{
    ScopesList *temp = list;
    while (temp != NULL)
    {
        printf("Scope: %d\n", temp->scope);
        Symbol_in_scope *innerList = temp->list;
        while (innerList != NULL)
        {
            if (innerList->node->type == GLOBAL || innerList->node->type == LOCALVAR || innerList->node->type == FORMAL)
                printf("Name: %s\n", innerList->node->value.varVal->name);
            else
                printf("Name: %s\n", innerList->node->value.funcVal->name);

            innerList = innerList->next;
        }
        temp = temp->next;
    }
}

//------------------------STACK FUNCTIONS---------------------------------

/// @brief pushes a new function scope to the stack
/// @param x the functionn scope to be pushed
void push_Stack(int x)
{
    if (func_scope_stack->top == MAX_SCOPE_SIZE - 1)
    {
        printf("Error: Stack overflow\n");
        exit(EXIT_FAILURE);
    }
    func_scope_stack->top++;
    func_scope_stack->data[func_scope_stack->top] = x;
}

/// @brief removes the top element from the stack and returns it
/// @return the top element of the stack
int pop_Stack()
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

/// @brief returns the top element of the function scope stack
/// @return the top element
int top_Stack() { return func_scope_stack->top; }


/// @brief pushes a new function scope to the stack
/// @param x the functionn scope to be pushed
void push_Loop(int x)
{
    if (loop_scope_stack->top == MAX_SCOPE_SIZE - 1)
    {
        printf("Error: Stack overflow\n");
        exit(EXIT_FAILURE);
    }
    loop_scope_stack->top++;
    loop_scope_stack->data[loop_scope_stack->top] = x;
}

/// @brief removes the top element from the stack and returns it
/// @return the top element of the stack
int pop_Loop()
{
    if (loop_scope_stack->top == -1)
    {
        printf("Error: Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    int x = loop_scope_stack->data[loop_scope_stack->top];
    loop_scope_stack->top--;

    return x;
}

/// @brief returns the top element of the function scope stack
/// @return the top element
int top_Loop() { return loop_scope_stack->top; }

//------------------------ERROR FUNCTIONS---------------------------------

/// @brief Inits the Canary System (patent pending), our error designated node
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

/// @brief changes the colour of the text output to purple(warnings)
void purple() { printf("\033[0;35m"); }

/// @brief changes the colour of the text output to red(errors)
void red() { printf("\033[1;31m"); }

/// @brief resets the colour of the text output to the default(white)
void reset() { printf("\033[0m"); }













/*Offsets gia thn 4h fash*/
unsigned programVarOffset = 0;
unsigned functionLocalOffset = 0;
unsigned formalArgOffset = 0;
unsigned scopeSpaceCounter = 1;

scopespace_t currscopespace(){
    if(scopeSpaceCounter == 1){
        return programvar;
    }else if(scopeSpaceCounter % 2 == 0){
        return formalarg;
    }else{
        return functionlocal;
    }
}

unsigned currscopeoffset(){
    switch(currscopespace()){
        case programvar:
            return programVarOffset;
        case functionlocal:
            return functionLocalOffset;
        case formalarg:
            return formalArgOffset;
        default:
            assert(0);
    }
}

void inccurrscopeoffset(){
    switch(currscopespace()){
        case programvar:
            ++programVarOffset;
            break;
        case functionlocal:
            ++functionLocalOffset;
            break;
        case formalarg:
            ++formalArgOffset;
            break;
        default:
            assert(0);
    }
}

void enterscopespace(){
    ++scopeSpaceCounter;
}

void exitscopecounter(){
    assert(scopeSpaceCounter > 1);
    --scopeSpaceCounter;
}

void resetformalargsoffset(){
    formalArgOffset = 0;
}

void resetfunctionlocalsoffset(){
    functionLocalOffset = 0;
}

void restorecurrscopeoffset(unsigned n){
    switch(currscopespace()){
        case programvar:
            programVarOffset = n;
            break;
        case functionlocal:
            functionLocalOffset = n;
            break;
        case formalarg:
            formalArgOffset = n;
            break;
        default:
            assert(0);
    }
}