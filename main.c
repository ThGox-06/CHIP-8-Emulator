#include "chip8.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
    Chip8 Chip;
    Chip.PC = 0x200;
    Chip.SP = 0x00F;

    if (readRom(&Chip, argv[1]) != 0)
    {
        printf("\nError trying to read the ROM\n");
        return 1;
    }
    else
    {
        printf("\nROM readed successfully\n");
    }

    for (int i = 0x200; i < 0x1000; i++)
    {
        printf("%02X ", Chip.memory[i]);
        if (i != 0x200 && i % 8 == 0)
            printf("\n");
    }

    return 0;
}
