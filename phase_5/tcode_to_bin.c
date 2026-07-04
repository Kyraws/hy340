#include "./lib/tcode.h"

#include <stdio.h>
void read_binary();
static void printtables(FILE *write_To,userfunc_t *userfunc_a, double *numConsts_a, char **stringConsts_a, char **nameLibFuncs_a, instruction *instructions_Array_a);

extern unsigned magicnumber;
extern userfunc_t *userfunc_array;
extern unsigned int userfunc_array_size;
extern unsigned int userfunc_curr_size;
extern char **stringConsts_array;
extern unsigned int stringConsts_curr_size;
extern double *numConsts_array;
extern unsigned int numConsts_curr_size;
extern char **nameLibFuncs_array;
extern unsigned int nameLibFuncs_curr_size;
extern instruction *instructions;
extern unsigned int currInstr;

void create_binary()
{
    userfunc_t *userfunc = userfunc_array;
    double *numConsts = numConsts_array;
    char **stringConsts = stringConsts_array;
    char **nameLibFuncs = nameLibFuncs_array;
    instruction *instructions_Array = instructions;
    unsigned length;
    char delimiter = '#';
    FILE *fp;
    fp = fopen("binary.ab", "wb");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    // Write magic number
    fwrite(&magicnumber, sizeof(char), 9, fp);
    fwrite(&delimiter, sizeof(char), 1, fp);

    // Write userfunc array
    printf("userfunc_curr_size: %d\n", userfunc_curr_size);
    fwrite(&userfunc_curr_size, 1, sizeof(unsigned), fp); // TODO idk
    printf("stringConsts_curr_size: %d\n", stringConsts_curr_size);
    fwrite(&stringConsts_curr_size, 1, sizeof(unsigned), fp);
    printf("numConsts_curr_size: %d\n", numConsts_curr_size);
    fwrite(&numConsts_curr_size, 1, sizeof(unsigned), fp);
    printf("nameLibFuncs_curr_size: %d\n", nameLibFuncs_curr_size);
    fwrite(&nameLibFuncs_curr_size, 1, sizeof(unsigned), fp);
    printf("currInstr: %d\n", currInstr);
    fwrite(&currInstr, 1, sizeof(unsigned), fp);

    fwrite(&delimiter, sizeof(char), 1, fp);
    // printf("userfunc_curr_size %d\n", userfunc_curr_size);
    for (int i = 0; i < userfunc_curr_size; i++)
    {
        fwrite(&userfunc[i].address, 1, sizeof(unsigned), fp);
        fwrite(&userfunc[i].localSize, 1, sizeof(unsigned), fp);
        length = strlen(userfunc[i].id) + 1;
        fwrite(&length, 1, sizeof(unsigned), fp);
        fwrite(&userfunc[i].id, length, sizeof(char), fp);
    }
    // printf("stringConsts_curr_size %d\n", stringConsts_curr_size);
    // Write stringConsts array

    fwrite(&delimiter, sizeof(char), 1, fp);

    for (int i = 0; i < stringConsts_curr_size; i++)
    {
        printf("%s\n", stringConsts[i]);
        length = strlen(stringConsts[i]) + 1;
        fwrite(&length, 1, sizeof(unsigned), fp);
        fwrite(stringConsts[i], length, sizeof(char), fp);
    }
    // Write numConsts array
    fwrite(&delimiter, sizeof(char), 1, fp);
    for (int i = 0; i < numConsts_curr_size; i++)
    {
        fwrite(&numConsts[i], 1, sizeof(double), fp);
        printf("%f\n", numConsts[i]);
    }
    // Write nameLibFuncs array
    // printf("nameLibFuncs_curr_size %d\n", nameLibFuncs_curr_size);
    fwrite(&delimiter, sizeof(char), 1, fp);
    for (int i = 0; i < nameLibFuncs_curr_size; i++)
    {
        length = strlen(nameLibFuncs[i]) + 1;
        printf("%d\n", length);
        fwrite(&length, 1, sizeof(unsigned), fp);
        fwrite(nameLibFuncs[i], length, sizeof(char), fp);
        printf("%s\n", nameLibFuncs[i]);
        
    }
    // Write instructions array
    fwrite(&delimiter, sizeof(char), 1, fp);
    for (int i = 0; i < currInstr; i++)
    {
        fwrite(&instructions_Array[i].opcode, sizeof(vmopcode), 1, fp);
        fwrite(&instructions_Array[i].result.type, sizeof(vmargs), 1, fp);
        fwrite(&instructions_Array[i].result.val, sizeof(unsigned), 1, fp);

        fwrite(&instructions_Array[i].arg1.type, sizeof(vmargs), 1, fp);
        fwrite(&instructions_Array[i].arg1.val, sizeof(unsigned), 1, fp);

        fwrite(&instructions_Array[i].arg2.type, sizeof(vmargs), 1, fp);
        fwrite(&instructions_Array[i].arg2.val, sizeof(unsigned), 1, fp);
        fwrite(&instructions_Array[i].srcLine, sizeof(unsigned), 1, fp);
    }
    // Write total globals

    fclose(fp);

    // read_binary();
}

void read_binary()
{
    printf("Entered read binary\n\n");
    userfunc_t *userfunc_a;
    double *numConsts_a;
    char **stringConsts_a;
    char **nameLibFuncs_a;
    instruction *instructions_Array_a;
    unsigned length;
    char delimiter;
    FILE *fp;
    fp = fopen("binary.ab", "rb");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    // Write magic number
    fread(&magicnumber, sizeof(char), 9, fp);
    fread(&delimiter, sizeof(char), 1, fp);

    // Write userfunc array
    fread(&userfunc_curr_size, 1, sizeof(unsigned), fp); // TODO idk
    fprintf(stderr, "userfunc_curr_size = %d\n", userfunc_curr_size);
    fread(&stringConsts_curr_size, 1, sizeof(unsigned), fp);
    fprintf(stderr, "stringConsts_curr_size = %d\n", stringConsts_curr_size);
    fread(&numConsts_curr_size, 1, sizeof(unsigned), fp);
    fprintf(stderr, "numConsts_curr_size = %d\n", numConsts_curr_size);
    fread(&nameLibFuncs_curr_size, 1, sizeof(unsigned), fp);
    fprintf(stderr, "nameLibFuncs_curr_size = %d\n", nameLibFuncs_curr_size);
    fread(&currInstr, 1, sizeof(unsigned), fp);
    fprintf(stderr, "currInstr = %d\n", currInstr);

    fread(&delimiter, sizeof(char), 1, fp);
    userfunc_a = malloc(userfunc_curr_size * sizeof(userfunc_t));
    for (int i = 0; i < userfunc_curr_size; i++)
    {
        fread(&userfunc_a[i].address, 1, sizeof(unsigned), fp);
        fread(&userfunc_a[i].localSize, 1, sizeof(unsigned), fp);
        fread(&userfunc_a[i].id, 1, sizeof(char), fp);
    }
    fread(&delimiter, sizeof(char), 1, fp);
    // Write stringConsts array

    stringConsts_a = malloc(stringConsts_curr_size * sizeof(char *));
    for (int i = 0; i < stringConsts_curr_size; i++)
    {
        fread(&length, sizeof(unsigned), 1, fp);
        stringConsts_a[i] = malloc(length * sizeof(char));
        fread(stringConsts_a[i], sizeof(char), strlen(stringConsts_a[i]), fp);
    }
    // Write numConsts array
    fread(&delimiter, sizeof(char), 1, fp);
    numConsts_a = malloc(numConsts_curr_size * sizeof(double));
    for (int i = 0; i < numConsts_curr_size; i++)
    {
        fread(&numConsts_a[i], 1, sizeof(double), fp);
        printf("%f\n", numConsts_a[i]);
    }
    // Write nameLibFuncs array
    fread(&delimiter, sizeof(char), 1, fp);
    nameLibFuncs_a = malloc(nameLibFuncs_curr_size * sizeof(char *));
    for (int i = 0; i < nameLibFuncs_curr_size; i++)
    {
        fread(nameLibFuncs_a[i], sizeof(char), strlen(nameLibFuncs_a[i]), fp);
    }
    // Write instructions array
    fread(&delimiter, sizeof(char), 1, fp);
    instructions_Array_a = malloc(currInstr * sizeof(instruction));
    for (int i = 1; i < currInstr; i++)
    {
        fread(&instructions_Array_a[i].opcode, sizeof(vmopcode), 1, fp);
        fread(&instructions_Array_a[i].result.type, sizeof(vmargs), 1, fp);
        fread(&instructions_Array_a[i].result.val, sizeof(unsigned), 1, fp);

        fread(&instructions_Array_a[i].arg1.type, sizeof(vmargs), 1, fp);
        fread(&instructions_Array_a[i].arg1.val, sizeof(unsigned), 1, fp);

        fread(&instructions_Array_a[i].arg2.type, sizeof(vmargs), 1, fp);
        fread(&instructions_Array_a[i].arg2.val, sizeof(unsigned), 1, fp);
        fread(&instructions_Array_a[i].srcLine, sizeof(unsigned), 1, fp);
    }
    fclose(fp);
    //printtables(stdout, userfunc_a, numConsts_a, stringConsts_a, nameLibFuncs_a, instructions_Array_a);
}

static void printtables(FILE *write_To,userfunc_t *userfunc_a, double *numConsts_a, char **stringConsts_a, char **nameLibFuncs_a, instruction *instructions_Array_a)
{
    printf("Entered print tables\n\n");
    int i;
    fprintf(write_To, "total globals %d\n", 1);
    if (numConsts_a != NULL)
    {
        fprintf(write_To, "nums size %d :\n", numConsts_curr_size);
    }
    for (i = 0; i < numConsts_curr_size; ++i)
    {
        fprintf(write_To, "numConsts_array[%d] = %f\n", i, numConsts_a[i]);
    }
    if (stringConsts_a != NULL)
    {
        fprintf(write_To, "strings size %d :\n", stringConsts_curr_size);
    }
    for (i = 0; i < stringConsts_curr_size; ++i)
    {
        fprintf(write_To, "stringConsts_array[%d] = %s\n", i, stringConsts_a[i]);
    }
    if (nameLibFuncs_a != NULL)
    {
        fprintf(write_To, "Lib funcs size %d :\n", nameLibFuncs_curr_size);
    }
    for (i = 0; i < nameLibFuncs_curr_size; ++i)
    {
        fprintf(write_To, "libFuncs_array[%d] = %s\n", i, nameLibFuncs_a[i]);
    }
    // if (userfunc_array != NULL)
    // {
    //     fprintf(print_tables, "User funcs size %d :\n", userfunc_array);
    // }
    // for (i = 0; i < userFuncs_array_size; ++i)
    // {
    //     fprintf(print_tables, "userFuncs_array[%d].id = %s , args %d\n", i, userFuncs_array[i].id, userFuncs_array[i].totalFormals);
    // }
    if (instructions_Array_a != NULL)
    {
        fprintf(write_To, "t_code size %d :\n", currInstr);
    }
    for (i = 1; i <= currInstr; i++)
    {
        fprintf(write_To, "t_code[%d] op: %d\n", i, instructions_Array_a[i].opcode);
    }
}
