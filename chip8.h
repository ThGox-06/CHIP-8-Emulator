#include <stdint.h>
#include <stdbool.h>

#define DISPLAY_WIDTH 64
#define DISPLAY_HEIGHT 32

typedef struct
{
    uint8_t memory[4096];
    uint16_t PC;
    uint16_t I;
    uint16_t stack[16];
    uint8_t SP;
    uint8_t delay_timer;
    uint8_t sound_timer;
    uint8_t V[16];
    bool screen[DISPLAY_HEIGHT][DISPLAY_WIDTH];
} Chip8;

int readRom(Chip8 *Chip, char *path);
void fetch(Chip8 *Chip, uint8_t *frstNibble, uint8_t *scndNibble, uint8_t *thrdNibble, uint8_t *frthNibble);