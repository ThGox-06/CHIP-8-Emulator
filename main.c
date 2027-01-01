#include "chip8.h"
#include <raylib.h>
#include <time.h>

Sound generateBeep();

int main(int argc, char* argv[]){
  Chip8 Chip = {0};
  Chip8* ChipPtr = &Chip;
  Chip.PC = 0x200;
  Chip.SP = 0x00F;
  srand(time(NULL));

  Instruction instruction;

  int raylib_keys[16] = {KEY_X,KEY_ONE,KEY_TWO,
                        KEY_THREE,KEY_Q,KEY_W,
                        KEY_E,KEY_A,KEY_S,
                        KEY_D,KEY_Z,KEY_C,
                        KEY_FOUR,KEY_R,KEY_F,KEY_V};

  Chip.key_pressed = 0xFF;

  InitWindow(640, 320, "CHIP-8");
  SetTargetFPS(60);
  SetExitKey(KEY_ESCAPE);

  Sound beep_sound = generateBeep();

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
  if (readRom(ChipPtr, argv[1]) != 0)    {
    printf("\nError trying to read the ROM\n");
    return 1;
  }
  else{
    printf("\nROM readed successfully\n");
  }

  //  === Fetch-Decode-Execute Cicle ===
  while(!WindowShouldClose()){
    if (Chip.PC > 0xFFE){
      printf("Error Program Counter out of range\n");
      return 1;
    }
    
    for(int k = 0; k < 16; k++){
      if(IsKeyDown(raylib_keys[k])){
        Chip.keys[k] = true;
      }
      else if(IsKeyUp(raylib_keys[k])){
        Chip.keys[k] = false;
      }
    }

    switch(GetKeyPressed()){
      case KEY_X:
        Chip.key_pressed = 0x00;
        break;
      case KEY_ONE: 
        Chip.key_pressed = 0x01; 
        break;
      case KEY_TWO:
        Chip.key_pressed = 0x02; 
        break;
      case KEY_THREE:
        Chip.key_pressed = 0x03;
        break;
      case KEY_Q:
        Chip.key_pressed = 0x04;
        break;
      case KEY_W: 
        Chip.key_pressed = 0x05; 
        break;
      case KEY_E:
        Chip.key_pressed = 0x06; 
        break;
      case KEY_A:
        Chip.key_pressed = 0x07;
        break;
      case KEY_S:
        Chip.key_pressed = 0x08;
        break;
      case KEY_D: 
        Chip.key_pressed = 0x09; 
        break;
      case KEY_Z:
        Chip.key_pressed = 0x0A; 
        break;
      case KEY_C: 
        Chip.key_pressed = 0x0B;
        break;
      case KEY_FOUR:
        Chip.key_pressed = 0x0C;
        break;
      case KEY_R: 
        Chip.key_pressed = 0x0D; 
        break;
      case KEY_F:
        Chip.key_pressed = 0x0E; 
        break;
      case KEY_V:
        Chip.key_pressed = 0x0F;
        break;
    }

    for(int x = 0; x < 11; x++){
      // === Fetch ===
      instruction = fetch(ChipPtr);
      // === Decode & Execute ===
      decodeExecute(ChipPtr, instruction);

      if(((instruction.instruction >> 12) & 0xF) == 0xD ){
        break;
      }
    }

    if(Chip.key_pressed != 0xFF && !Chip.keys[Chip.key_pressed]){
      Chip.key_pressed = 0xFF;
    }
    
    BeginDrawing();
    ClearBackground(BLACK);
    
    int const  size = 10;
    for (int y = 0; y < 32; y++){
      for (int x = 0; x < 64; x++){
        if (Chip.screen[y][x]) {
          DrawRectangle(x * size, y * size, size, size, WHITE);
        }
        else {
          DrawRectangle(x * size, y * size, size, size, BLACK);
        }
      }
    }

    


    if(isSoundTimerZero(ChipPtr)){
      StopSound(beep_sound);
    }
    else if(!IsSoundPlaying(beep_sound)){
      PlaySound(beep_sound);
    }

    updateTimers(ChipPtr);
    
    EndDrawing();
  }

  UnloadSound(beep_sound);
  CloseAudioDevice();
  CloseWindow();
  return 0;
}

Sound generateBeep(){
  short samples[SAMPLE_RATE];

  int amplitude = AMPLITUDE;
  for(int i = 0; i < SAMPLE_RATE ; i++){
    if(i % HALF_PERIOD  == 0){
      amplitude *= -1;
    }
    samples[i] = amplitude;
  }

  Wave beep_wave;

  beep_wave.frameCount = 44100;
  beep_wave.sampleRate = SAMPLE_RATE;
  beep_wave.sampleSize = 8;
  beep_wave.channels = 1;
  beep_wave.data = samples;

  InitAudioDevice();
  return LoadSoundFromWave(beep_wave);

}
