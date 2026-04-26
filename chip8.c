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