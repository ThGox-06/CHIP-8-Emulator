#ifndef CHIP_H
#define CHIP_H
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>


#define DISPLAY_WIDTH 64
#define DISPLAY_HEIGHT 32
// ?!?!?
#define Rango_32(valor) ((valor) & 31)
#define Rango_64(valor) ((valor) & 63)

#define SAMPLE_RATE 44100
#define HALF_PERIOD 50
#define AMPLITUDE 3000

typedef struct
{
    uint8_t memory[4096];
    uint16_t PC;
    uint16_t I;
    uint16_t stack[16];
    uint8_t SP;
    uint8_t delayTimer;
    uint8_t soundTimer;
    uint8_t V[16];
    bool screen[DISPLAY_HEIGHT][DISPLAY_WIDTH];
    uint16_t key_pressed;
    bool keys[16];
} Chip8;

typedef struct
{
    uint16_t instruction;
    uint8_t x;
    uint8_t y;
    uint16_t nnn;
    uint8_t nn;
    uint8_t n;
} Instruction;

typedef void (*InstructionFunc)(Chip8* Chip, Instruction instruction);

int readRom(Chip8* Chip, char* path);
Instruction fetch(Chip8* Chip);
void decodeExecute(Chip8* Chip, Instruction instruction);
void updateTimers(Chip8* Chip);
bool isSoundTimerZero(Chip8* Chip);

#endif
