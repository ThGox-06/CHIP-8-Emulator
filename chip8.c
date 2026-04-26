#include "chip8.h"
#include <stdio.h>

int readRom(Chip8 *Chip, char *path)
{
  FILE *fp = fopen(path, "rb");
  if (fp == NULL)
    return -1;

  fread(&Chip->memory[0x200], 1, sizeof(Chip->memory) - 0x200, fp);
  return 0;
}

uint16_t fetch(Chip8 *Chip)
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

void decodeExecute(Chip8 *Chip, uint8_t *frstNibble, uint8_t *scndNibble, uint8_t *thrdNibble, uint8_t *frthNibble)
{
  switch (*frstNibble)
  {
    break;
  }
}