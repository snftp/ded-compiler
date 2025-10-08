#include <stdlib.h> // NOTE: do not look
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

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
    POPR = 42,
    PUSHR = 33
} Commands;

typedef enum {
    RAX = 1,
    RBX = 2,
    RCX = 3,
    RDX = 4
} Registers;

void WriteChangedOperand(char *operand_part, size_t operand, FILE *byte_code) {
    switch(operand) {
        case RAX:
            fprintf(byte_code, "%d ", RAX);
            break;
        case RBX:
            fprintf(byte_code, "%d ", RBX);
            break;
        case RCX:
            fprintf(byte_code, "%d ", RCX);
            break;
        case RDX:
            fprintf(byte_code, "%d ", RDX);
            break;
        default:
            fprintf(byte_code, "%s ", operand_part); // TODO: write normal verifier and dump
            break;
    }
    fputc('\n', byte_code);
}

void WriteChangedCommand(char *command_part, size_t command, FILE *byte_code) {
    switch (command) {
        case PUSH:
            fprintf(byte_code, "%d ", PUSH);
            break;
        case POP:
            fprintf(byte_code, "%d ", POP);
            break;
        case ADD:
            fprintf(byte_code, "%d ", ADD);
            break;
        case SUB:
            fprintf(byte_code, "%d ", SUB);
            break;
        case MUL:
            fprintf(byte_code, "%d ", MUL);
            break;
        case DIV:
            fprintf(byte_code, "%d ", DIV);
            break;
        case OUT:
            fprintf(byte_code, "%d ", OUT);
            break;
        case IN:
            fprintf(byte_code, "%d ", IN);
            break;
        case HLT:
            fprintf(byte_code, "%d ", HLT);
            break;
        case POPR:
            fprintf(byte_code, "%d ", POPR);
            break;
        case PUSHR:
            fprintf(byte_code, "%d ", PUSHR);
            break;
        default:
            printf("%s: Command not found\n", command_part); // TODO: write normal verifier and dump
            break;
    }
    fputc('\n', byte_code);
}

size_t FillPart(char *symbol, char *part, const char **arr, size_t size) {
    size_t enum_part = 0;
    size_t index = 0;

    while (*symbol != '\0' && *symbol != ' ' && *symbol != '\n') {
        part[index] = *symbol;
        index++;
        symbol++;
    }

    for (size_t i = 0; i < size; i++) {
        if (strcmp(part, arr[i]) == 0) {
            enum_part = i;
            break;
        }
    }
    return enum_part;
}

int ChangeCommand(char *line, ssize_t read_result, FILE *byte_code) {
    assert(line != NULL);

    const char *commands_arr[] = {"PUSH", "POP", "ADD", "SUB", "MUL", "DIV", "OUT", "IN", "HLT", "POPR", "PUSHR"};
    const char *registers_arr[] = {"RAX", "RBX", "RCX", "RDX"};
    char *symbol = line;

    char command_part[100] = {0};
    size_t command = FillPart(symbol, command_part, commands_arr, sizeof(commands_arr) / sizeof(commands_arr[0]));
    WriteChangedCommand(command_part, command, byte_code);

    if (read_result - 1 == (ssize_t)(strchr(command_part, '\0') - command_part)) {
        fputc('\n', byte_code);
        return 0;
    }

    char operand_part[100] = {0};
    size_t operand = FillPart(symbol, operand_part, registers_arr, sizeof(registers_arr) / sizeof(registers_arr[0]));
    WriteChangedOperand(operand_part, operand, byte_code);

    return 0;
}

void Translation(FILE *asm_code, FILE *byte_code) {
    char *line = NULL;

    size_t capacity = 0;
    ssize_t read_result = getline(&line, &capacity, asm_code);
    assert(read_result != 1);

    do {
        if (ChangeCommand(line, read_result, byte_code) == -1) {
            return ;
        }
    } while ((read_result = getline(&line, &capacity, asm_code)) != -1);
}

int main() {
    FILE *asm_code = fopen("user_cmds.asm", "r");
    assert(asm_code != NULL);
    FILE *byte_code = fopen("bytecode_cmds.txt", "w");
    assert(byte_code != NULL);

    Translation(asm_code, byte_code);

    fclose(asm_code);
    fclose(byte_code);
}
