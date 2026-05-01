#include "chip8.h"

int readRom(Chip8* Chip, char* path)
{
  FILE* fp = fopen(path, "rb");
  if (fp == NULL)
    return -1;

  fread(&Chip->memory[0x200], 1, sizeof(Chip->memory) - 0x200, fp);
  return 0;
}

uint16_t fetch(Chip8* Chip)
{

  uint16_t instruction = 0;
  instruction += Chip->memory[Chip->PC] << 8;
  instruction += Chip->memory[Chip->PC + 1];
  Chip->PC += 2;

  printf("Instruction: %X, %X, %X, %X\n",
    (instruction & 0xF000) >> 12,
    (instruction & 0x0F00) >> 8,
    (instruction & 0x00F0) >> 4,
    instruction & 0x000F);

  return instruction;
}

void decodeExecute(Chip8* Chip, uint16_t instruction)
{
  uint8_t scndN = (instruction & 0x0F00) >> 8;
  uint8_t thrdN = (instruction & 0x00F0) >> 4;
  uint8_t frthN = instruction & 0x000F;

  switch ((instruction & 0xF000) >> 12)
  {
  case 0x0: /*0NNN, 00E0, 00EE*/
  {
    switch (instruction)
    {
    case 0x00E0: /*00E0: Clear screen*/
    {
      int rows = sizeof(Chip->screen) / sizeof(Chip->screen[0]);
      int columns = sizeof(Chip->screen[0]) / sizeof(bool);
      for (int r = 0; r < rows; r++)
      {
        for (int c = 0; c < columns; c++)
        {
          Chip->screen[r][c] &= 0;
          // printf("%d", Chip->screen[r][c]);
        }
        // printf("\n");
        break;
      }
      break;
    }
    }
    break;
  }
  case 0x1: /*1NNN: Jump NNN*/
  {
    Chip->PC = 0x0;
    Chip->PC = scndN << 8;
    Chip->PC += thrdN << 4;
    Chip->PC += frthN;
    // printf("PC: %u \n", Chip->PC);
    break;
  }
  case 0x6: /*6XNN: Set VX, NN*/
  {
    Chip->V[scndN] = (thrdN << 4) | frthN;
    // printf("Register: %d | Value: %d\n", scndN, Chip->V[scndN]);
    break;
  }
  case 0x7: /*7XNN: Add VX, NN*/
  {
    // printf("Register: %X | OriginalValue: %d | Add: %d\n", scndN, Chip->V[scndN], (thrdN << 4) | frthN);
    Chip->V[scndN] += (thrdN << 4) | frthN;
    // printf("Register: %X | FinalValue: %d\n", scndN, Chip->V[scndN]);
    break;
  }
  case 0xA: /*ANNN: Set I, NNN*/
  {
    // printf("Index register original value: %03X\n", Chip->I);
    Chip->I = instruction & 0x0FFF;
    // printf("Index register final value: %d\n", Chip->I);
    break;
  }
  default:
  {
    printf("Instruction not founded\n");
    break;
  }
  break;
  }
}