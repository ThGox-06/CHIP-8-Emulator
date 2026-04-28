#include "chip8.h"

#define LOOP_DELAY_NS 1428571 /*Delay in nanoseconds - 700 instructions per second*/

int main(int argc, char *argv[])
{
    Chip8 Chip;
    Chip8 *ChipPtr = &Chip;
    Chip.PC = 0x200;
    Chip.SP = 0x00F;

    uint16_t instruction;

    // === Read Rom ===

    if (readRom(ChipPtr, argv[1]) != 0)
    {
        printf("\nError trying to read the ROM\n");
        return 1;
    }
    else
    {
        printf("\nROM readed successfully\n");
    }

    // for (int i = 0x200; i < 0x5FF; i++)
    // {
    //     printf("%02X ", Chip.memory[i]);
    //     if (i != 0x200 && i % 8 == 0)
    //         printf("\n");
    // }

    //  === Fetch-Decode-Execute Cicle ===
    while (1)
    {
        if (Chip.PC > 4095)
        {
            printf("Error Program Counter out of range\n");
            return 1;
        }

        // === Fetch ===
        instruction = fetch(ChipPtr);

        // === Decode & Execute ===
        decodeExecute(ChipPtr, instruction);
        break;
    }
    return 0;
}
