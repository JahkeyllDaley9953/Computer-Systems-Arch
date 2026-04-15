 /*
 ============================================================================
 Name        : Lab8.c
 Author      : Austin Tian
 Revised by  :
 Version     :
 Copyright   : Copyright 2020
 Description : Lab 8 in C, ANSI-C Style
 ============================================================================
 */

#include "header.h"

// Menu for the testing.
char *menu =    "\n" \
                " ***********Please select the following options**********************\n" \
                " *    This is the memory operation menu (Lab 8)                     *\n" \
                " ********************************************************************\n" \
                " *    1. Write a double-word (32-bit) to the memory                 *\n"  \
                " ********************************************************************\n" \
                " *    2. Read a byte (8-bit) data from the memory                   *\n" \
                " *    3. Read a double-word (32-bit) data from the memory           *\n" \
                " ********************************************************************\n" \
                " *    4. Generate a memory dump from any memory location            *\n" \
                " ********************************************************************\n" \
                " *    e. To Exit, Type 'e'  or 'E'                                  *\n" \
                " ********************************************************************\n";

//---------------------------------------------------------------
// Generate a random number between 0x00 and 0xFF.
unsigned char rand_generator()
{
    return rand()%255;  // generate a random number between 0 and 255.
}
//---------------------------------------------------------------
void free_memory(char *base_address)
{
    free(base_address);  // free memory after use to avoid memory leakage.
    return;
}
//---------------------------------------------------------------
char *init_memory()
{
    char *mem = malloc(MEM_SIZE);  // allocate the memory
   // Fill 1M bytes memory space with random numbers
    if (mem != NULL) {
    for (int i = 0; i < MEM_SIZE; ++i) {
        mem[i] = rand_generator();
    }
} else {
    printf("Memory allocation failed\n"); // If mem = NULL Print and exit
    exit(1);
}
    return mem;
}

//---------------------------------------------------------------
void write_dword(const char *base_address, const int offset, const unsigned int dword_data){
    // Step 2: write a double-word to address: "base_address + offset".
    // // move to the right memory location
    unsigned int *ptr = (unsigned int *)(base_address + offset);
    *ptr = dword_data; // store the double word in memory
    // show what got written and where it was written
    printf("Written 0x%08X to address: %p (base + 0x%X)\n",
           dword_data, (void *)(base_address + offset), offset);
}
//---------------------------------------------------------------
unsigned char read_byte(const char *base_address, const int offset){
    // Step 3: return and print the byte from address: "base_address + offset".
    // get one byte from the address
     unsigned char byte_data = (unsigned char)(*(base_address + offset));
     // print the byte in hex
    printf("Byte at address %p (base + 0x%X): 0x%02X\n",
           (void *)(base_address + offset), offset, byte_data);
    return byte_data;
}
//---------------------------------------------------------------
unsigned int read_dword(const char *base_address, const int offset){
    // Step 4: return and print the double-word from address: "base_address + offset".
    // go to the correct address and read 4 bytes as one double word
    unsigned int dword_data = *((unsigned int *)(base_address + offset));
    // print the value that was read
    printf("Double-word at address %p (base + 0x%X): 0x%08X\n",
           (void *)(base_address + offset), offset, dword_data);
    return dword_data;
}
//---------------------------------------------------------------
void memory_dump(const char *base_address, const int offset, unsigned int dumpsize){
    // Step 5: Generate a memory dump display starting from address "base_address + offset".
    //        i.e., Display the contents of dump_size bytes starting from  "base_address + offset"
    //        dump_size should be a parameter.
    //        The memory dump display should be similar to the screenshot on the lab manual.
    // if the user gives a dump size that is too small or big, just use the min size
    if (dumpsize < MIN_DUMP_SIZE || dumpsize > MEM_SIZE)
        dumpsize = MIN_DUMP_SIZE;  // make sure the min dumpsize is 256
    unsigned int i, j;
    // ptr will point to the place where the dump starts
    const unsigned char *ptr = (const unsigned char *)(base_address + offset);

    printf("\nMemory Dump starting at address: %p (base + 0x%X), Size: %d bytes\n\n",
           (void *)(base_address + offset), offset, dumpsize);

    // Print each row of DUMP_LINE (16) bytes
    for (i = 0; i < dumpsize; i += DUMP_LINE) {
        // Print the address of this row
        printf("%016llX ", (unsigned long long)(ptr + i));

        // Print hex values
        for (j = 0; j < DUMP_LINE; j++) {
            if (i + j < dumpsize)
                printf("%02X ", ptr[i + j]);
            else
                printf("   ");  // pad if last row is partial
        }

        printf(" ");

        // Print ASCII representation
        for (j = 0; j < DUMP_LINE; j++) {
            if (i + j < dumpsize) {
                unsigned char c = ptr[i + j];
                // Printable ASCII range: 0x20 to 0x7E
                printf("%c", (c >= 0x20 && c <= 0x7E) ? c : '.');
            }
        }
        printf("\n");
    }
    printf("\n");
    return;

}

/*
void clean_stdin(void)
{
    char c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}*/

//---------------------------------------------------------------
void setup_memory()
{
    // Now we need to setup the memory controller for the computer system we
    // will build. Basic requirements:
    // 1. Memory size needs to be 1M Bytes
    // 2. Memory is readable/writable with Byte and Double-Word Operations.
    // 3. Memory can be dumped and shown on screen.
    // 4. Memory needs to be freed (released) at the end of the code.
    // 6. For lab 8, we need to have a user interface to fill in memory,
    //                                      read memory and do memory dump.
    char *mem = init_memory();  // initialize the memory.
    char options =0;
    unsigned int offset, dumpsize;
    char byte_data;    // 8-bit operation.
    unsigned int dword_data;      // 32-bit operation.
    do{
        if (options != 0x0a)  // if options has a return key input, skip it.
        {
            puts(menu); /* prints Memory Simulation */
            printf ("\nThe base address of your memory is: %Xh (HEX)\n", (unsigned int) mem);  // output base memory first.
            puts("Please make a selection:");  // output base memory first.
        }
            options = getchar();

            switch (options)
            {
                case '1':  // write double word.
                    puts("Please input your memory's offset address (in HEX):");
                    scanf("%x", (unsigned int*)&offset);    // input an offset address (in HEX) to write.
                    puts("Please input your DOUBLE WORD data to be written (in HEX):");
                    scanf("%x", (unsigned int*)&dword_data);    // input data
                    write_dword (mem, offset, dword_data);  // write a double word to memory.
                    continue;
                case '2':  // read byte.
                    puts("Please input your memory's offset address (in HEX):");
                    scanf("%x", &offset);    // input an offset address (in HEX) to write.
                    read_byte(mem, offset);
                    continue;
                case '3':  // read double word.
                    puts("Please input your memory's offset address (in HEX):");
                    scanf("%x", &offset);    // input an offset address (in HEX) to write.
                    read_dword(mem, offset);
                    continue;
                case '4':  // generate memory dump starting at offset address (in HEX).
                    puts("Please input your memory's offset address (in HEX, should be a multiple of 0x10h):");
                    scanf("%x", &offset);    // input an offset address (in HEX) to start.
                    puts("Please input the size of the memory to be dumped (a number between 256 and 1024 ):");
                    scanf("%d", &dumpsize);    // The size of the memory dump
                    memory_dump(mem, offset, dumpsize);  // generate a memory dump display of dumpsize bytes.
                    continue;
                case 'e':
                case 'E':
                    puts("Code finished, exit now");
                    free_memory(mem);
                    getchar();
                    return;  // return to main program.
                default:
                    // puts("Not a valid entry, please try again");
                    continue;
            }
    }while (1);  // make sure the only exit is from 'e'.
    return;
}
