#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 256
#define MAX_INSTRUCTIONS 1000
#define MAX_LABELS 500

typedef struct {
    char mnemonic[10];
    int opcode;
    char mode[10];
    int bytes;
} Instruction;

typedef struct {
    char name[50];
    int address;
} Label;

typedef struct {
    char label[50];
    char mnemonic[10];
    char operand[50];
    int address;
    int line_num;
} ParsedLine;

Instruction instructions[MAX_INSTRUCTIONS];
int instruction_count = 0;
Label labels[MAX_LABELS];
int label_count = 0;
ParsedLine parsed_lines[MAX_INSTRUCTIONS];
int parsed_count = 0;
int current_address = 0x0000;

void add_instruction(char *mnem, char *mode, int opc, int bytes) {
    strcpy(instructions[instruction_count].mnemonic, mnem);
    strcpy(instructions[instruction_count].mode, mode);
    instructions[instruction_count].opcode = opc;
    instructions[instruction_count].bytes = bytes;
    instruction_count++;
}

void init_instructions() {
    add_instruction("LDA", "IMM", 0xA9, 2);
    add_instruction("LDA", "ZP", 0xA5, 2);
    add_instruction("LDA", "ZPX", 0xB5, 2);
    add_instruction("LDA", "ABS", 0xAD, 3);
    add_instruction("LDA", "ABSX", 0xBD, 3);
    add_instruction("LDA", "ABSY", 0xB9, 3);
    add_instruction("LDA", "INDX", 0xA1, 2);
    add_instruction("LDA", "INDY", 0xB1, 2);
    
    add_instruction("STA", "ZP", 0x85, 2);
    add_instruction("STA", "ZPX", 0x95, 2);
    add_instruction("STA", "ABS", 0x8D, 3);
    add_instruction("STA", "ABSX", 0x9D, 3);
    add_instruction("STA", "ABSY", 0x99, 3);
    add_instruction("STA", "INDX", 0x81, 2);
    add_instruction("STA", "INDY", 0x91, 2);
    
    add_instruction("LDX", "IMM", 0xA2, 2);
    add_instruction("LDX", "ZP", 0xA6, 2);
    add_instruction("LDX", "ZPY", 0xB6, 2);
    add_instruction("LDX", "ABS", 0xAE, 3);
    add_instruction("LDX", "ABSY", 0xBE, 3);
    
    add_instruction("LDY", "IMM", 0xA0, 2);
    add_instruction("LDY", "ZP", 0xA4, 2);
    add_instruction("LDY", "ZPX", 0xB4, 2);
    add_instruction("LDY", "ABS", 0xAC, 3);
    add_instruction("LDY", "ABSX", 0xBC, 3);
    
    add_instruction("STX", "ZP", 0x86, 2);
    add_instruction("STX", "ZPY", 0x96, 2);
    add_instruction("STX", "ABS", 0x8E, 3);
    
    add_instruction("STY", "ZP", 0x84, 2);
    add_instruction("STY", "ZPX", 0x94, 2);
    add_instruction("STY", "ABS", 0x8C, 3);
    
    add_instruction("ADC", "IMM", 0x69, 2);
    add_instruction("ADC", "ZP", 0x65, 2);
    add_instruction("ADC", "ZPX", 0x75, 2);
    add_instruction("ADC", "ABS", 0x6D, 3);
    add_instruction("ADC", "ABSX", 0x7D, 3);
    add_instruction("ADC", "ABSY", 0x79, 3);
    add_instruction("ADC", "INDX", 0x61, 2);
    add_instruction("ADC", "INDY", 0x71, 2);
    
    add_instruction("SBC", "IMM", 0xE9, 2);
    add_instruction("SBC", "ZP", 0xE5, 2);
    add_instruction("SBC", "ZPX", 0xF5, 2);
    add_instruction("SBC", "ABS", 0xED, 3);
    add_instruction("SBC", "ABSX", 0xFD, 3);
    add_instruction("SBC", "ABSY", 0xF9, 3);
    add_instruction("SBC", "INDX", 0xE1, 2);
    add_instruction("SBC", "INDY", 0xF1, 2);
    
    add_instruction("AND", "IMM", 0x29, 2);
    add_instruction("AND", "ZP", 0x25, 2);
    add_instruction("AND", "ZPX", 0x35, 2);
    add_instruction("AND", "ABS", 0x2D, 3);
    add_instruction("AND", "ABSX", 0x3D, 3);
    add_instruction("AND", "ABSY", 0x39, 3);
    add_instruction("AND", "INDX", 0x21, 2);
    add_instruction("AND", "INDY", 0x31, 2);
    
    add_instruction("ORA", "IMM", 0x09, 2);
    add_instruction("ORA", "ZP", 0x05, 2);
    add_instruction("ORA", "ZPX", 0x15, 2);
    add_instruction("ORA", "ABS", 0x0D, 3);
    add_instruction("ORA", "ABSX", 0x1D, 3);
    add_instruction("ORA", "ABSY", 0x19, 3);
    add_instruction("ORA", "INDX", 0x01, 2);
    add_instruction("ORA", "INDY", 0x11, 2);
    
    add_instruction("EOR", "IMM", 0x49, 2);
    add_instruction("EOR", "ZP", 0x45, 2);
    add_instruction("EOR", "ZPX", 0x55, 2);
    add_instruction("EOR", "ABS", 0x4D, 3);
    add_instruction("EOR", "ABSX", 0x5D, 3);
    add_instruction("EOR", "ABSY", 0x59, 3);
    add_instruction("EOR", "INDX", 0x41, 2);
    add_instruction("EOR", "INDY", 0x51, 2);
    
    add_instruction("CMP", "IMM", 0xC9, 2);
    add_instruction("CMP", "ZP", 0xC5, 2);
    add_instruction("CMP", "ZPX", 0xD5, 2);
    add_instruction("CMP", "ABS", 0xCD, 3);
    add_instruction("CMP", "ABSX", 0xDD, 3);
    add_instruction("CMP", "ABSY", 0xD9, 3);
    add_instruction("CMP", "INDX", 0xC1, 2);
    add_instruction("CMP", "INDY", 0xD1, 2);
    
    add_instruction("CPX", "IMM", 0xE0, 2);
    add_instruction("CPX", "ZP", 0xE4, 2);
    add_instruction("CPX", "ABS", 0xEC, 3);
    
    add_instruction("CPY", "IMM", 0xC0, 2);
    add_instruction("CPY", "ZP", 0xC4, 2);
    add_instruction("CPY", "ABS", 0xCC, 3);
    
    add_instruction("INC", "ZP", 0xE6, 2);
    add_instruction("INC", "ZPX", 0xF6, 2);
    add_instruction("INC", "ABS", 0xEE, 3);
    add_instruction("INC", "ABSX", 0xFE, 3);
    
    add_instruction("DEC", "ZP", 0xC6, 2);
    add_instruction("DEC", "ZPX", 0xD6, 2);
    add_instruction("DEC", "ABS", 0xCE, 3);
    add_instruction("DEC", "ABSX", 0xDE, 3);
    
    add_instruction("INX", "IMP", 0xE8, 1);
    add_instruction("INY", "IMP", 0xC8, 1);
    add_instruction("DEX", "IMP", 0xCA, 1);
    add_instruction("DEY", "IMP", 0x88, 1);
    
    add_instruction("ASL", "ACC", 0x0A, 1);
    add_instruction("ASL", "ZP", 0x06, 2);
    add_instruction("ASL", "ZPX", 0x16, 2);
    add_instruction("ASL", "ABS", 0x0E, 3);
    add_instruction("ASL", "ABSX", 0x1E, 3);
    
    add_instruction("LSR", "ACC", 0x4A, 1);
    add_instruction("LSR", "ZP", 0x46, 2);
    add_instruction("LSR", "ZPX", 0x56, 2);
    add_instruction("LSR", "ABS", 0x4E, 3);
    add_instruction("LSR", "ABSX", 0x5E, 3);
    
    add_instruction("ROL", "ACC", 0x2A, 1);
    add_instruction("ROL", "ZP", 0x26, 2);
    add_instruction("ROL", "ZPX", 0x36, 2);
    add_instruction("ROL", "ABS", 0x2E, 3);
    add_instruction("ROL", "ABSX", 0x3E, 3);
    
    add_instruction("ROR", "ACC", 0x6A, 1);
    add_instruction("ROR", "ZP", 0x66, 2);
    add_instruction("ROR", "ZPX", 0x76, 2);
    add_instruction("ROR", "ABS", 0x6E, 3);
    add_instruction("ROR", "ABSX", 0x7E, 3);
    
    add_instruction("JMP", "ABS", 0x4C, 3);
    add_instruction("JMP", "IND", 0x6C, 3);
    add_instruction("JSR", "ABS", 0x20, 3);
    add_instruction("RTS", "IMP", 0x60, 1);
    add_instruction("RTI", "IMP", 0x40, 1);
    
    add_instruction("BCC", "REL", 0x90, 2);
    add_instruction("BCS", "REL", 0xB0, 2);
    add_instruction("BEQ", "REL", 0xF0, 2);
    add_instruction("BNE", "REL", 0xD0, 2);
    add_instruction("BMI", "REL", 0x30, 2);
    add_instruction("BPL", "REL", 0x10, 2);
    add_instruction("BVC", "REL", 0x50, 2);
    add_instruction("BVS", "REL", 0x70, 2);
    
    add_instruction("CLC", "IMP", 0x18, 1);
    add_instruction("CLD", "IMP", 0xD8, 1);
    add_instruction("CLI", "IMP", 0x58, 1);
    add_instruction("CLV", "IMP", 0xB8, 1);
    add_instruction("SEC", "IMP", 0x38, 1);
    add_instruction("SED", "IMP", 0xF8, 1);
    add_instruction("SEI", "IMP", 0x78, 1);
    
    add_instruction("TAX", "IMP", 0xAA, 1);
    add_instruction("TAY", "IMP", 0xA8, 1);
    add_instruction("TXA", "IMP", 0x8A, 1);
    add_instruction("TYA", "IMP", 0x98, 1);
    add_instruction("TSX", "IMP", 0xBA, 1);
    add_instruction("TXS", "IMP", 0x9A, 1);
    
    add_instruction("PHA", "IMP", 0x48, 1);
    add_instruction("PHP", "IMP", 0x08, 1);
    add_instruction("PLA", "IMP", 0x68, 1);
    add_instruction("PLP", "IMP", 0x28, 1);
    
    add_instruction("BIT", "ZP", 0x24, 2);
    add_instruction("BIT", "ABS", 0x2C, 3);
    
    add_instruction("NOP", "IMP", 0xEA, 1);
    add_instruction("BRK", "IMP", 0x00, 1);
}

void to_upper(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void trim(char *str) {
    int start = 0;
    int end = strlen(str) - 1;
    while (isspace(str[start])) start++;
    while (end >= start && isspace(str[end])) end--;
    int i;
    for (i = 0; start <= end; i++, start++) {
        str[i] = str[start];
    }
    str[i] = '\0';
}

void add_label(char *name, int address) {
    strcpy(labels[label_count].name, name);
    labels[label_count].address = address;
    label_count++;
}

int find_label(char *name) {
    for (int i = 0; i < label_count; i++) {
        if (strcmp(labels[i].name, name) == 0) {
            return labels[i].address;
        }
    }
    return -1;
}

void get_addressing_mode(char *operand, char *mnemonic, char *mode) {
    if (operand[0] == '\0') {
        if (strcmp(mnemonic, "ASL") == 0 || strcmp(mnemonic, "LSR") == 0 ||
            strcmp(mnemonic, "ROL") == 0 || strcmp(mnemonic, "ROR") == 0) {
            strcpy(mode, "ACC");
        } else {
            strcpy(mode, "IMP");
        }
    } else if (operand[0] == 'A' && operand[1] == '\0') {
        strcpy(mode, "ACC");
    } else if (operand[0] == '#') {
        strcpy(mode, "IMM");
    } else if (operand[0] == '(' && strstr(operand, ",X)")) {
        strcpy(mode, "INDX");
    } else if (operand[0] == '(' && strstr(operand, "),Y")) {
        strcpy(mode, "INDY");
    } else if (operand[0] == '(' && operand[strlen(operand)-1] == ')') {
        strcpy(mode, "IND");
    } else if (strstr(operand, ",X")) {
        char *comma = strchr(operand, ',');
        int len = comma - operand;
        if (operand[0] == '$' && len <= 3) {
            strcpy(mode, "ZPX");
        } else {
            strcpy(mode, "ABSX");
        }
    } else if (strstr(operand, ",Y")) {
        char *comma = strchr(operand, ',');
        int len = comma - operand;
        if (operand[0] == '$' && len <= 3) {
            strcpy(mode, "ZPY");
        } else {
            strcpy(mode, "ABSY");
        }
    } else if (operand[0] == '$') {
        int len = strlen(operand);
        if (len <= 3) {
            strcpy(mode, "ZP");
        } else {
            strcpy(mode, "ABS");
        }
    } else {
        if (strcmp(mnemonic, "BCC") == 0 || strcmp(mnemonic, "BCS") == 0 ||
            strcmp(mnemonic, "BEQ") == 0 || strcmp(mnemonic, "BNE") == 0 ||
            strcmp(mnemonic, "BMI") == 0 || strcmp(mnemonic, "BPL") == 0 ||
            strcmp(mnemonic, "BVC") == 0 || strcmp(mnemonic, "BVS") == 0) {
            strcpy(mode, "REL");
        } else {
            strcpy(mode, "ABS");
        }
    }
}

Instruction* find_instruction(char *mnemonic, char *mode) {
    for (int i = 0; i < instruction_count; i++) {
        if (strcmp(instructions[i].mnemonic, mnemonic) == 0 &&
            strcmp(instructions[i].mode, mode) == 0) {
            return &instructions[i];
        }
    }
    return NULL;
}

int hex_to_int(char *hex) {
    int value = 0;
    if (hex[0] == '$' || hex[0] == '#') hex++;
    if (hex[0] == '(') hex++;
    char temp[50];
    strcpy(temp, hex);
    char *end = strchr(temp, ',');
    if (end) *end = '\0';
    end = strchr(temp, ')');
    if (end) *end = '\0';
    sscanf(temp, "%x", &value);
    return value;
}

int parse_value(char *operand) {
    if (operand[0] == '$' || operand[0] == '#') {
        return hex_to_int(operand);
    }
    int addr = find_label(operand);
    if (addr != -1) return addr;
    return atoi(operand);
}

int first_pass(char *input_file) {
    FILE *in = fopen(input_file, "r");
    if (!in) {
        printf("Error: Cannot open input file %s\n", input_file);
        return 1;
    }
    
    char line[MAX_LINE];
    int line_number = 0;
    
    while (fgets(line, sizeof(line), in)) {
        line_number++;
        line[strcspn(line, "\n")] = 0;
        
        char *comment = strchr(line, ';');
        if (comment) *comment = '\0';
        
        trim(line);
        if (line[0] == '\0') continue;
        
        char label[50] = "";
        char mnemonic[10] = "";
        char operand[50] = "";
        char *ptr = line;
        
        if (line[0] == '.') {
            char *space = strchr(line, ' ');
            if (space) {
                *space = '\0';
                strcpy(mnemonic, line);
                to_upper(mnemonic);
                strcpy(operand, space + 1);
                trim(operand);
            } else {
                strcpy(mnemonic, line);
                to_upper(mnemonic);
            }
            
            if (strcmp(mnemonic, ".ORG") == 0) {
                current_address = hex_to_int(operand);
            } else if (strcmp(mnemonic, ".EQU") == 0) {
                char name[50], value[50];
                sscanf(operand, "%s %s", name, value);
                add_label(name, hex_to_int(value));
            }
            continue;
        }
        
        if (strchr(line, ':')) {
            char *colon = strchr(line, ':');
            *colon = '\0';
            strcpy(label, line);
            trim(label);
            to_upper(label);
            add_label(label, current_address);
            ptr = colon + 1;
            trim(ptr);
            if (ptr[0] == '\0') continue;
        }
        
        char *token = strtok(ptr, " \t");
        if (token) {
            strcpy(mnemonic, token);
            to_upper(mnemonic);
            token = strtok(NULL, "");
            if (token) {
                strcpy(operand, token);
                trim(operand);
            }
        }
        
        if (strcmp(mnemonic, ".BYTE") == 0) {
            current_address++;
        } else if (strcmp(mnemonic, ".WORD") == 0) {
            current_address += 2;
        } else {
            char mode[10];
            get_addressing_mode(operand, mnemonic, mode);
            Instruction *inst = find_instruction(mnemonic, mode);
            if (inst) {
                strcpy(parsed_lines[parsed_count].label, label);
                strcpy(parsed_lines[parsed_count].mnemonic, mnemonic);
                strcpy(parsed_lines[parsed_count].operand, operand);
                parsed_lines[parsed_count].address = current_address;
                parsed_lines[parsed_count].line_num = line_number;
                parsed_count++;
                current_address += inst->bytes;
            } else {
                printf("Warning line %d: Unknown instruction %s %s\n", line_number, mnemonic, operand);
            }
        }
    }
    
    fclose(in);
    return 0;
}

int second_pass(char *output_file) {
    FILE *out = fopen(output_file, "wb");
    if (!out) {
        printf("Error: Cannot create output file %s\n", output_file);
        return 1;
    }
    
    unsigned char buffer[65536];
    int buffer_size = 0;
    int start_addr = parsed_lines[0].address;
    
    for (int i = 0; i < parsed_count; i++) {
        char *mnemonic = parsed_lines[i].mnemonic;
        char *operand = parsed_lines[i].operand;
        int addr = parsed_lines[i].address;
        
        char mode[10];
        get_addressing_mode(operand, mnemonic, mode);
        Instruction *inst = find_instruction(mnemonic, mode);
        
        if (!inst) {
            printf("Error line %d: Cannot find instruction %s %s\n", 
                   parsed_lines[i].line_num, mnemonic, operand);
            continue;
        }
        
        buffer[buffer_size++] = inst->opcode;
        
        if (inst->bytes == 2) {
            int value;
            if (strcmp(mode, "REL") == 0) {
                int target = parse_value(operand);
                value = target - (addr + 2);
                if (value < -128 || value > 127) {
                    printf("Error line %d: Branch out of range\n", parsed_lines[i].line_num);
                }
            } else {
                value = parse_value(operand);
            }
            buffer[buffer_size++] = value & 0xFF;
        } else if (inst->bytes == 3) {
            int value = parse_value(operand);
            buffer[buffer_size++] = value & 0xFF;
            buffer[buffer_size++] = (value >> 8) & 0xFF;
        }
    }
    
    fwrite(buffer, 1, buffer_size, out);
    fclose(out);
    return 0;
}

int assemble(char *input_file, char *output_file) {
    printf("Pass 1: Parsing and building symbol table...\n");
    if (first_pass(input_file) != 0) return 1;
    
    printf("Found %d labels\n", label_count);
    for (int i = 0; i < label_count; i++) {
        printf("  %s = $%04X\n", labels[i].name, labels[i].address);
    }
    
    printf("\nPass 2: Generating machine code...\n");
    if (second_pass(output_file) != 0) return 1;
    
    printf("\nAssembly complete! Output written to %s\n", output_file);
    printf("Total bytes: %d\n", current_address - parsed_lines[0].address);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input.asm> <output.bin>\n", argv[0]);
        return 1;
    }
    
    init_instructions();
    return assemble(argv[1], argv[2]);
}
