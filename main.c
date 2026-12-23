#include "chip8.h"
#include <raylib.h>

int main(int argc, char* argv[])
{
    Chip8 Chip;
    Chip8* ChipPtr = &Chip;
    Chip.PC = 0x200;
    Chip.SP = 0x00F;

    Instruction instruction;

    InitWindow(640, 320, "CHIP-8");
    SetTargetFPS(60);

    // Fonts:
    // 0
    Chip.memory[0x00] = 0b11110000;
    Chip.memory[0x01] = 0b10010000;
    Chip.memory[0x02] = 0b10010000;
    Chip.memory[0x03] = 0b10010000;
    Chip.memory[0x04] = 0b11110000;
    // 1
    Chip.memory[0x05] = 0b01100000;
    Chip.memory[0x06] = 0b11100000;
    Chip.memory[0x07] = 0b01100000;
    Chip.memory[0x08] = 0b01100000;
    Chip.memory[0x09] = 0b11110000;
    // 2
    Chip.memory[0x0A] = 0b11110000;
    Chip.memory[0x0B] = 0b00010000;
    Chip.memory[0x0C] = 0b11110000;
    Chip.memory[0x0D] = 0b10000000;
    Chip.memory[0x0E] = 0b11110000;
    // 3
    Chip.memory[0x0F] = 0b11110000;
    Chip.memory[0x10] = 0b00010000;
    Chip.memory[0x11] = 0b11110000;
    Chip.memory[0x12] = 0b00010000;
    Chip.memory[0x13] = 0b11110000;
    // 4
    Chip.memory[0x14] = 0b10010000;
    Chip.memory[0x15] = 0b10010000;
    Chip.memory[0x16] = 0b11110000;
    Chip.memory[0x17] = 0b00010000;
    Chip.memory[0x18] = 0b00010000;
    // 5
    Chip.memory[0x19] = 0b11110000;
    Chip.memory[0x1A] = 0b10000000;
    Chip.memory[0x1B] = 0b11110000;
    Chip.memory[0x1C] = 0b00010000;
    Chip.memory[0x1D] = 0b11110000;
    // 6
    Chip.memory[0x1E] = 0b11110000;
    Chip.memory[0x1F] = 0b10000000;
    Chip.memory[0x20] = 0b11110000;
    Chip.memory[0x21] = 0b10010000;
    Chip.memory[0x22] = 0b11110000;
    // 7
    Chip.memory[0x23] = 0b11110000;
    Chip.memory[0x24] = 0b00010000;
    Chip.memory[0x25] = 0b00100000;
    Chip.memory[0x26] = 0b01000000;
    Chip.memory[0x27] = 0b01000000;
    // 8
    Chip.memory[0x28] = 0b11110000;
    Chip.memory[0x29] = 0b10010000;
    Chip.memory[0x2A] = 0b11110000;
    Chip.memory[0x2B] = 0b10010000;
    Chip.memory[0x2C] = 0b11110000;
    // 9
    Chip.memory[0x2D] = 0b11110000;
    Chip.memory[0x2E] = 0b10010000;
    Chip.memory[0x2F] = 0b11110000;
    Chip.memory[0x30] = 0b00010000;
    Chip.memory[0x31] = 0b11110000;
    // A
    Chip.memory[0x32] = 0b11110000;
    Chip.memory[0x33] = 0b10010000;
    Chip.memory[0x34] = 0b11110000;
    Chip.memory[0x35] = 0b10010000;
    Chip.memory[0x36] = 0b10010000;
    // B
    Chip.memory[0x37] = 0b11100000;
    Chip.memory[0x38] = 0b10010000;
    Chip.memory[0x39] = 0b11100000;
    Chip.memory[0x3A] = 0b10010000;
    Chip.memory[0x3B] = 0b11100000;
    // C
    Chip.memory[0x3C] = 0b11110000;
    Chip.memory[0x3D] = 0b10000000;
    Chip.memory[0x3E] = 0b10000000;
    Chip.memory[0x3F] = 0b10000000;
    Chip.memory[0x40] = 0b11110000;
    // D
    Chip.memory[0x41] = 0b11100000;
    Chip.memory[0x42] = 0b10010000;
    Chip.memory[0x43] = 0b10010000;
    Chip.memory[0x44] = 0b10010000;
    Chip.memory[0x45] = 0b11100000;
    // E
    Chip.memory[0x46] = 0b11110000;
    Chip.memory[0x47] = 0b10000000;
    Chip.memory[0x48] = 0b11110000;
    Chip.memory[0x49] = 0b10000000;
    Chip.memory[0x4A] = 0b11110000;
    // F
    Chip.memory[0x4B] = 0b11110000;
    Chip.memory[0x4C] = 0b10000000;
    Chip.memory[0x4D] = 0b11110000;
    Chip.memory[0x4E] = 0b10000000;
    Chip.memory[0x4F] = 0b10000000;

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

      BeginDrawing();
      ClearBackground(BLACK);

      int const  size = 10;
      for (int y = 0; y < 32; y++)
      {
        for (int x = 0; x < 64; x++)
        {
          if (Chip.screen[y][x]) {
            DrawRectangle(x * size, y * size, size, size, WHITE);
          }
          else {
            DrawRectangle(x * size, y * size, size, size, BLACK);
          }
        }
      }
      EndDrawing();
    }

    CloseWindow();
    return 0;
}
