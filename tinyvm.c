#include <stdio.h>
#include <stdint.h>
    
enum{HALT, LDI, ADD, PRINT, JMP, SUB, XOR, JZ};
/*
Instruction Meaning
HALT - Stop. The program comes to a complete stop. Performs the function of return 0.
LDI - 
ADD - adds the value in the destination address to the value provided.
PRINT - displays the result upon code execution. Performs the same function as printf.
JMP - Literaly jumps to the specified instruction irresepective of where in the program it is.
SUB - subtracts the value provided from the one stored in the destination address.
XOR - compares two values together and changes dissimilar one to 1 and same ones to 0.
JZ (JUMP IF ZERO)- 

Instruction Syntax
Instruction | Destination Register | Immediate Value
    INS     ,         r            ,        v    
e.g LDI     ,         0            ,        5
e.g PRINT   ,         0 
Exceptions (not really exceptions though) like the addition instruction exist where it's not a value being
added to a register but a register being added to another register.
*/

int bad_reg(int r){
    if(r > 3){fprintf(stderr, "error: bad register %d\n", r); return 1;}
    return 0;
}

int main(void){
    uint8_t reg[4] ={0};   //4 8-bit register for storing the results of the operations performed
    uint8_t mem[256] = {0};
    uint8_t prog[] = { LDI, 0, 5, PRINT, 0 }; //Test program to evaluate the initial vm
    // uint8_t prog[] = {LDI, 0, 5, LDI, 1, 3, XOR, 0, 1, PRINT, 0, HALT};
    // uint8_t prog[] = {LDI,0,3, LDI,1,1, PRINT,0, SUB,0,1, JZ,0,16, JMP,6, HALT};

    for(int i = 0; i < (int)sizeof(prog); i++){mem[i] = prog[i];}

    int pc = 0;     //index used to keep track of what opcode and operand needs to be executed in the program
    int cycles = 0; //ensures that a limiter exists on the JMP instruction

    while(1){
        cycles++;   //the limiter starts counting from 1
        //the max number of times any instruction is allowed to run 
        if(cycles > 1000){fprintf(stderr, "error: cycle limit exceeded\n"); return 1;}
        
        //The value of the pc should not be equal or greater than the program size. Since pc is a measure of index and the program size is the number of bytes
        //in the program array. Index starts from zero, counting from 1, so they'd always be off by 1 meaning both being equal should not happen.
        if(pc > 253){fprintf(stderr, "error: program counter (%d) exceeded program size (253)\n", pc); return 1;} 

        if(mem[pc] != HALT && mem[pc] != JMP && bad_reg(mem[pc+1])){return 1;}
        if((mem[pc] == ADD || mem[pc] == SUB || mem[pc] == XOR) && bad_reg(mem[pc+2])){return 1;}

        switch(mem[pc]){
            case LDI:   reg[mem[pc+1]] = mem[pc+2]; pc+=3; break;
            case ADD:   reg[mem[pc+1]] = reg[mem[pc+1]] + reg[mem[pc+2]]; pc+=3; break;
            case PRINT: printf("%d\n", reg[mem[pc+1]]); pc+=2; break;
            case JMP:   pc = mem[pc+1]; break;
            case SUB:   reg[mem[pc+1]] = reg[mem[pc+1]] - reg[mem[pc+2]]; pc+=3; break;
            case XOR:   reg[mem[pc+1]] = reg[mem[pc+1]] ^ reg[mem[pc+2]]; pc+=3; break;
            case JZ:    if((reg[mem[pc+1]]) == 0){pc = mem[pc+2];} else{pc+=3;} break;
            case HALT:  return 0;
            default: fprintf(stderr, "error: unknown opcode - %d at pc - %d\n", mem[pc], pc); return 1;   
        }
    }
}