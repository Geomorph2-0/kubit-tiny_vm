#include <stdio.h>
#include <stdint.h>
    
enum{HALT, LDI, ADD, PRINT};

//Instruction Syntax
//Instruction | Destination Register | Immediate Value
//    INS     ,         r            ,        v    
//e.g LDI     ,         0            ,        5
//e.g PRINT   ,         0 
//Exceptions (not really exceptions though) like the addition instruction exist where it's not a value being
//added to a register but a register being added to another register.

int main(void){
    uint8_t reg[4];   //4 8-bit register for storing the results of the operations performed
    uint8_t prog[] = { LDI, 0, 5,  LDI, 1, 253,  ADD, 0, 1,  PRINT, 0,  HALT }; //Test program to evaluate the initial vm

    int pc = 0;

    while(1){
        switch(prog[pc]){
            case LDI:   reg[prog[pc+1]] = prog[pc+2]; pc+=3; break;
            case ADD:   reg[prog[pc+1]] = reg[prog[pc+1]] + reg[prog[pc+2]]; pc+=3; break;
            case PRINT: printf("%d\n", reg[prog[pc+1]]); pc+=2; break;
            case HALT:  return 0;
            
        }
    }

    return 0;
}