#include <stdio.h>
#include <stdint.h>
#include <string.h>
    
enum{HALT, LDI, ADD, PRINT, JMP, SUB, XOR, JZ, GPIO_WRITE, WAIT};

const char *names[] = {"HALT", "LDI", "ADD", "PRINT", "JMP", "SUB", "XOR", "JZ", "GPIO_WRITE", "WAIT"}; 
/*
Instruction set. Each instruction is an opcode followed by its operands.
Registers are r0 to r3, and all values are 8-bit, so arithmetic wraps around.

Op  Name        Operands  What it does
0   HALT        none      Stops the program and exits with code 0.
1   LDI         r v       Loads the value v into register r.
2   ADD         a b       Adds register b to register a: ra = ra + rb.
3   PRINT       r         Prints the value in register r on its own line.
4   JMP         addr      Jumps to address addr, wherever it is in the program.
5   SUB         a b       Subtracts register b from register a: ra = ra - rb.
6   XOR         a b       Bitwise XOR: each bit of ra becomes 1 where the bits of ra and rb differ, 0 where they match.
7   JZ          r addr    Jumps to addr if register r is 0, otherwise moves on to the next instruction.
8   GPIO_WRITE  p r       Sets pin p (0 to 7) high if register r is not 0, low if it is 0. Prints only when the pin changes.
9   WAIT        n         Moves the simulated clock forward by n ticks. Nothing actually sleeps.

Example: "1 0 5" is LDI r0 5, and "2 0 1" is ADD r0 r1.
Most instructions take registers as operands. LDI is the one that takes a value.
*/

//Checks if a register defined along the instructions are valid
int bad_reg(int r){
    if(r > 3){fprintf(stderr, "error: bad register %d\n", r); return 1;} return 0;
}

//checks if a pin defined pin number is valid or not
int bad_pin(int p){
    if(p > 7){fprintf(stderr, "error: bad pin %d\n", p); return 1;} return 0;
}

int main(int argc, char *argv[]){
    char *filename = argv[argc -1]; //stores the filename irrespective of the number of arguments passed when executng the program
    //Ensures that commands used follow the recommended syntax
    if(!(argc == 2 || (argc == 3 && strcmp(argv[1],"--trace") == 0))){fprintf(stderr,"usage: ./tinyvm [--trace] program.txt\n"); return 1;}
    int trace = (argc == 3);

    /*Initialized mem before the file is opened to be read since the data from the file needs to be stored here
    and it might be inefficient to initialize immediately after the file is opened. It however does not make
    sense to initialize it after the file is opened and closed since the data needs to be loaded into it after
    after the file is open and before it is closed. Therefore intializing it after defeats its purpose.
    */ 
    uint8_t reg[4] ={0};    //4, 8-bit register for storing the results of the operations performed
    uint8_t mem[256] = {0}; //memory that loads the data/instructions from the program into it.
    uint8_t pins = 0;       //GPIO pins
    uint8_t new_pin = 0;    //new values for the gpio pin are stored here befre beng compared then written back to the pins variable.
    int tick = 0;
   
    //opens the file from the filename stored in the first argument, argv(1) and reads it "r"
    FILE *f = fopen(filename, "r"); 
    //if the operation above retuns NULL, the error below is passed
    if(f == NULL){fprintf(stderr, "error: cannot open %s\n", filename); return 1;}
    int v, n = 0;
    //reads the values from the files and stores it into the variable v
    while (fscanf(f, "%d", &v) == 1){
        if(n >= 256){fprintf(stderr, "error: program too large\n"); return 1;}
        if(v < 0 ||v > 255){fprintf(stderr, "error: value in file %s out of range\n", filename); return 1;}
        mem[n++] = v;
    }
    /*
    Checks if the result of fscanf is not EOF (the file was read in its entirerity) or 0, a value
    that's not a number was encountered
    */
    if(!feof(f)){fprintf(stderr, "error: invalid program file\n"); return 1;}
    //Checks if the program file is empty. If yes, prints an error and halts instead of failing silently. If no, continues running.
    if(n == 0){fprintf(stderr, "error: empty program\n"); return 1;}
    //Explicitly closes the file after it has been read and before the VM starts
    fclose(f);

    int pc = 0;     //index used to keep track of what opcode and operand needs to be executed in the program
    int cycles = 0; //ensures that a limiter exists on all the instruction
    while(1){
        cycles++;   //the limiter starts counting from 1
        //the max number of times any instruction is allowed to run 
        if(cycles > 1000){fprintf(stderr, "error: cycle limit exceeded\n"); return 1;}
        
        //The value of the pc should not be equal or greater than the program size. Since pc is a measure of index and the program size is the number of bytes
        //in the program array. Index starts from zero, counting from 1, so they'd always be off by 1 meaning both being equal should not happen.
        if(pc > 253){fprintf(stderr, "error: program counter (%d) exceeded program size (253)\n", pc); return 1;} 

        if(mem[pc]!=HALT && mem[pc]!=JMP && mem[pc]!=WAIT && mem[pc]!=GPIO_WRITE && bad_reg(mem[pc+1])){return 1;}
        if((mem[pc] == ADD || mem[pc] == SUB || mem[pc] == XOR) && bad_reg(mem[pc+2])){return 1;}

        /*
        This prints out each instrcution, where the program counter is and the values in all four registers.
        if(mem[pc] <= WAIT){names[mem[pc];]} else{"???"} is the long form of the tenary operator that serves
        as the third argument. The ternary operator was used instead of the string because fprintf expected
        arguments and not statements and that helps significantly with that
        */
        if(trace){fprintf(stderr, "pc = %d, op = %d (%s), r0 = %d, r1 = %d, r2 = %d, r3 = %d\n",
            pc, mem[pc], mem[pc] <= WAIT ? names[mem[pc]] : "???", reg[0], reg[1], reg[2], reg[3]);}

        switch(mem[pc]){
            case LDI:       reg[mem[pc+1]] = mem[pc+2]; pc+=3; break;
            case ADD:       reg[mem[pc+1]] = reg[mem[pc+1]] + reg[mem[pc+2]]; pc+=3; break;
            case PRINT:     printf("%d\n", reg[mem[pc+1]]); pc+=2; break;
            case JMP:       pc = mem[pc+1]; break;
            case SUB:       reg[mem[pc+1]] = reg[mem[pc+1]] - reg[mem[pc+2]]; pc+=3; break;
            case XOR:       reg[mem[pc+1]] = reg[mem[pc+1]] ^ reg[mem[pc+2]]; pc+=3; break;
            case JZ:        if((reg[mem[pc+1]]) == 0){pc = mem[pc+2];} else{pc+=3;} break;
            case WAIT:      tick += mem[pc+1]; pc+=2; break;
            case GPIO_WRITE:if(bad_pin(mem[pc+1]) || bad_reg(mem[pc+2])){return 1;}
                            if(reg[mem[pc+2]] != 0){new_pin = pins | (1 << mem[pc+1]);}
                            else{new_pin = pins & ~(1 << mem[pc+1]);} 
                            if(new_pin!=pins){pins = new_pin;
                                printf("t=%d pin%d=%d\n", tick, mem[pc+1], reg[mem[pc+2]]!=0);} pc+=3;  break;
            case HALT:  return 0;
            default: fprintf(stderr, "error: unknown opcode - %d at pc - %d\n", mem[pc], pc); return 1;   
        }
    }
}