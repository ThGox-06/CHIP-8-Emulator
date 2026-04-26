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

void fetch(Chip8 *Chip, uint8_t *frstNibble, uint8_t *scndNibble, uint8_t *thrdNibble, uint8_t *frthNibble)
{
  *frstNibble = Chip->memory[Chip->PC] >> 4;
  *scndNibble = Chip->memory[Chip->PC] & 0x0F;
  ++Chip->PC;

  *thrdNibble = Chip->memory[Chip->PC] >> 4;
  *frthNibble = Chip->memory[Chip->PC] & 0x0F;
  ++Chip->PC;

  printf("Instruction: %X, %X, %X, %X\n", *frstNibble, *scndNibble, *thrdNibble, *frthNibble);
}