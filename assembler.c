#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include "assembler.h"

void DefineOperand(Operand argument, second_part, int *labels, bytecode[i].operation) {
    const char **registers_arr = {"RAX", "RBX", "RCX", "RDX"};
    size_t size = sizeof(registers_arr) / sizeof(registers_arr[0]);
    size_t enum_part = 0;

    if (second_part[0] == ':') {

        return ;
    }
}

void DefineOperation(Command *operation, char *first_part) {
    const char **commands_arr = {"PUSH", "POP", "ADD", "SUB", "MUL", "DIV", "OUT", "IN", "HLT", "JB", "JBE", "JA", "JAE", "JE", "JNE", "JMP", "POPR", "PUSHR"};
    size_t size = sizeof(commands_arr) / sizeof(commands_arr[0]);
    size_t enum_part = 0;

    if (first_part[0] == ':') {
        return ;
    }

    for (size_t i = 0; i < size; i++) {
        if (strcmp(first_part, commands_arr[i]) == 0) {
            enum_part = i;
            break;
        }
    }

    switch (enum_part) {
        case PUSH:
            *operation = PUSH;
            break;
        case POP:
            *operation = POP;
            break;
        case ADD:
            *operation = ADD;
            break;
        case SUB:
            *operation = SUB;
            break;
        case MUL:
            *operation = MUL;
            break;
        case DIV:
            *operation = DIV;
            break;
        case OUT:
            *operation = OUT;
            break;
        case IN:
            *operation = IN;
            break;
        case HLT:
            *operation = HLT;
            break;
        case JB:
            *operation = JB;
            break;
        case JBE:
            *operation = JBE;
            break;
        case JA:
            *operation = JA;
            break;
        case JAE:
            *operation = JAE;
            break;
        case JE:
            *operation = JE;
            break;
        case JNE:
            *operation = JNE;
            break;
        case JMP:
            *operation = JMP;
            break;
        case POPR:
            *operation = POPR;
            break;
        case PUSHR:
            *operation = PUSHR;
            break;
        default:
            printf("%s: Command not found\n", first_part);
            break;
    }
}

void SplitParts(char **first_part, char **second_part, char *line) {
    char *space = strchr(line, ' ');
    if (space) {
        *space = '\0';
        *first_part  = line;
        *second_part = space + 1;
    } else {
        *first_part  = line;
    }
}

char *FindLine(char *pointer_on_symbol) {
    if (*pointer_on_symbol == '\0') {
        return NULL;
    }
    char *end = strchr(pointer_on_symbol, '\n');
    size_t length = end ? (size_t)(end - pointer_on_symbol) : strlen(pointer_on_symbol);
    char *line = (char*)calloc(length + 1, sizeof(char));
    assert(line != NULL);

    for (size_t i = 0; i < length; i++) {
        line[i] = pointer_on_symbol[i];
    }
    line[length] = '\0';

    return line;
}

void ConstructInstructions(Instruction *bytecode, size_t lines, char *buffer, int *labels) {
    char *pointer_on_symbol = buffer;
    assert(pointer_on_symbol != NULL);

    while (*pointer_on_symbol) {
        char *end_of_line = strchr(pointer_on_symbol, '\n');
        char *line = FindLine(pointer_on_symbol);

        for (size_t i = 0; i < lines; i++) {
            char *first_part = NULL;
            char *second_part = NULL;
            SplitParts(&first_part, &second_part, line);

            DefineOperation(&(bytecode[i].operation), first_part);
            free(first_part);

            if (second_part != NULL) {
                DefineOperand(&(bytecode[i].argument), second_part, labels, bytecode[i].operation);
                free(second_part)
            }
        }

        free(line);
        if (!end_of_line) {
            break;
        }
        pointer_on_symbol = end_of_line + 1;
    }
}

void ConstructBuffer(FILE *asm_code, char **buffer, size_t *lines, int *labels) {
    fseek(asm_code, 0, SEEK_END); // TODO: GetFileSize?
    size_t code_size = (size_t)ftell(asm_code);
    rewind(asm_code);

    *buffer = (char*)calloc(code_size + 1, sizeof(char));
    assert(*buffer != NULL);

    // TODO: asserts are usually disabled in production
    // You should never expect asserts to run
    assert(fread(*buffer, sizeof(char), code_size, asm_code) == code_size);
    (*buffer)[code_size] = '\0';

    char *pointer_on_symbol = *buffer;
    assert(pointer_on_symbol != NULL);
    size_t spaces_counter = 0;

    while (*pointer_on_symbol != '\0') {
        if (*pointer_on_symbol == ' ') {
            spaces_counter++;
        }
        if (*pointer_on_symbol == '\n') {
            (*lines)++;
        }
        if (*pointer_on_symbol == ':' && labels[*(pointer_on_symbol + 1) - '0'] == -1) {
            labels[*(pointer_on_symbol + 1) - '0'] = (int)(spaces_counter + (*lines));
        }
        pointer_on_symbol++;
    }

}

void FillDefaultLabels(int *labels) {
    assert(labels != NULL);
    for (int i = 0; i < 10; i++) {
        labels[i] = -1;
    }
}

int main() {
    FILE *asm_code = fopen("user_cmds.asm", "r");
    assert(asm_code != NULL);
    FILE *byte_code = fopen("bytecode_cmds.txt", "w");
    assert(byte_code != NULL);

    int labels[10] = {0};
    FillDefaultLabels(labels);

    char *buffer = NULL;
    size_t lines = 0;
    ConstructBuffer(asm_code, &buffer, &lines, labels); // NOTE: maybe make buffer+lines structure

    Instruction *bytecode = (Instruction*)calloc(lines, sizeof *bytecode);
    assert(bytecode != NULL);
    ConstructInstructions(bytecode, lines, buffer, labels);

    free(buffer);
    free(bytecode);
    fclose(asm_code);
    fclose(byte_code);
}
