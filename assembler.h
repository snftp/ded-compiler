#ifndef ASSEMBLER_H
#define ASSEMBLER_H

typedef enum {
    PUSH = 1,
    POP = 2,
    ADD = 3,
    SUB = 4,
    MUL = 5,
    DIV = 6,
    OUT = 7,
    IN = 8,
    HLT = 9,
    JB = 10,
    JBE = 11,
    JA = 12,
    JAE = 13,
    JE = 14,
    JNE = 15,
    JMP = 16,
    POPR = 42,
    PUSHR = 33
} Command;

typedef enum {
    ADDR,
    RAX,
    RBX,
    RCX,
    RDX
} Register;

typedef union {
    int number;
    Register reg;
} Operand;

typedef struct {
    Command operation;
    Operand argument;
} Instruction;

void FillDefaultLabels(int *labels);
void Translation(FILE *asm_code, FILE *byte_code, char **buffer, int *labels);
void ConstructBuffer(FILE *asm_code, char **buffer, size_t *lines, int *labels);

#endif
