#define EXPAND_SIZE 1024
#define CURR_SIZE (total * sizeof(quad))
#define NEW_SIZE (EXPAND_SIZE * sizeof(quad) + CURR_SIZE)
#include "symbol.h"

// Dwsmena aptis diafaneies (pithanos swsta)

typedef enum iopcode
{
    assign,
    add,
    sub,
    mul,
    div_alpha,
    mod,
    uminus,
        and,
    or
    ,
    not,
    if_eq,
    if_noteq,
    if_lesseq,
    if_greatereq,
    if_less,
    if_greater,
    call,
    param,
    ret,
    getretval,
    funcstart,
    funcend,
    tablecreate,
    tablegetelem,
    tablesetelem,
    /*Bale kai ena jump edw pasam*/ jump
} iopcode;

typedef enum scopeSpace_t
{
    PROGRAM_VAR,
    FUNCTION_LOCAL_VAR,
    FORMAL_ARGUMENT_VAR
} scopeSpace;

typedef enum expr_t
{
    var_e,
    tableitem_e,
    programfunc_e,
    libraryfunc_e,

    arith_expr_e,
    bool_expr_e,
    assign_expr_e,
    newtable_e,

    const_num_e,
    const_bool_e,
    const_string_e,
    nil_e
} expr_t;

typedef struct stmt_t
{
    unsigned int breakList;
    unsigned int continueList;
    unsigned int returnList;
    struct stmt_t *next;
} stmt_t;

typedef struct short_lists
{
    unsigned int label;
    struct short_lists *next;
} short_lists;

typedef struct Expr
{
    expr_t type;
    struct SymTableEntry *symbol;
    struct Expr *index;

    double numConst;
    char *strConst;
    unsigned char boolConst;
    unsigned int enter;
    unsigned int test;

    unsigned int falselist;
    unsigned int truelist;
    struct Expr *next;
} expr;

typedef struct call{
expr* elist;
unsigned char method;
char * name;
}call_node;

expr *create_new_expression(expr_t type, SymTableEntry *symbol, expr *index, double numConst, char *strConst, unsigned int boolConst);

void init_consts();

typedef struct quad
{
    iopcode op;
    expr *result;
    expr *arg1;
    expr *arg2;
    unsigned int label;
    unsigned int line;
} quad;

/**
 * Ousiastika mia insert se quad bazei ta stoixeia mesa kai ta apothikeyei
 */
void emit(iopcode op, expr *arg1, expr *arg2, expr *result, unsigned int label, unsigned int line);

/**
 * Apla megalwnei ton pinaka me ta quads ama gemisoyme
 */
void expand();

/**
 * Arketa perigrafikos titlos
 */
void print_quads_to_file();
/**
 * Dhmioyrgei kainoyrgio onoma gia temp metablhth
 * San thn 2h fash gia tis func apla me tempcounter
 */
char *newtempname();

/**
 *Epistrefei mia kainoyrgia krufh temp sto current scope
 * alliws dhmioyrgei mia kainoyiria me onoma temp"kati"
 */
SymTableEntry *newtemp(int scope, int line);

/**
 * Kanei reset tis temp kai tempcounter=0
 *
 */
void resettemp();

/**
 * Kanei reset to formal arguement offset
 *
 */
void resetformalargsoffeset();
/**
 * Kanei reset to local arguement offset
 *
 */
/**
 *KJanei restore to prohgmoyno scope offset*/
void restore_curr_scopeOffset(unsigned int Offset);

int curr_Scopespace();

void resetlocalargsoffeset();
/**
 * Epistrefoyn to current quad
 */
unsigned next_quad_label();
/**
 * @brief  Den kserw akomh ti kanei
 *
 * @param quad_no
 * @param label
 */
void patch_label(unsigned int quad_no, unsigned int label);



// Ftiaxnei ena lvalue apo ena symbolo
expr *lvalue_expr(struct SymTableEntry *symbol);

/**Gia nea expresson
 *Logika tha xreiastoyn kai gia alloys typoys ektos string*/
expr *new_expression(expr_t type);
expr *new_expression_constString(char *s);
// Den kserw pros to parwn
expr *emit_iftableitem(expr *e);
//---------------------Dika mas(sigoyra oxi swsta)-----------------

unsigned int mergelist(int l1, int l2);
void patch_list(int list, int label);
int check_expression(expr *e1, expr *e2, iopcode op);
void make_stmt(stmt_t *s);
int newlist(int i);

void printquads();
void writequads();
void writequads_compare();
char *printargstuff(expr *arg);
char *printargstuffcomp(expr *arg);
void create_quad_file();

int check_if_temp(expr *e);
int get_e_type(types type);

int new_list(int i);
