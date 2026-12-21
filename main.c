#include "chip8.h"

int main(int argc, char* argv[])
{
    Chip8 Chip;
    Chip8* ChipPtr = &Chip;
    Chip.PC = 0x200;
    Chip.SP = 0x00F;

    Instruction instruction;

    InitWindow(640, 320, "CHIP-8");
    SetTargetFPS(60);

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

    //  === Fetch-Decode-Execute Cicle ===
    while (!WindowShouldClose())
    {
        if (Chip.PC > 0xFFF)
        {
            printf("Error Program Counter out of range\n");
            return 1;
        }

        // === Fetch ===
        instruction = fetch(ChipPtr);

        // === Decode & Execute ===
        decodeExecute(ChipPtr, instruction);
    }

    CloseWindow();
    return 0;
}
