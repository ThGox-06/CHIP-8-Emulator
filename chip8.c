#include "chip8.h"
#include "debug.h"

int readRom(Chip8* Chip, char* path){
  FILE* fp = fopen(path, "rb");
  if (fp == NULL)
    return -1;

  fread(&Chip->memory[0x200], 1, sizeof(Chip->memory) - 0x200, fp);
  return 0;
}

Instruction fetch(Chip8* Chip){
  Instruction inst;
  inst.instruction = (Chip->memory[Chip->PC] << 8) + Chip->memory[Chip->PC + 1];

  inst.x = (inst.instruction >> 8) & 0xF;
  inst.y = (inst.instruction >> 4) & 0xF;
  inst.nnn = inst.instruction & 0xFFF;
  inst.nn = inst.instruction & 0xFF;
  inst.n = inst.instruction & 0xF;

  Chip->PC += 2;

  // printf("Instruction: %X, %X, %X, %X\n", (inst.instruction >> 12), inst.x, inst.y, inst.n);

  return inst;
}

void updateTimers(Chip8* Chip){
  if(Chip->delayTimer > 0){
    Chip->delayTimer--;
  }

  if(Chip->soundTimer > 0){
      Chip->soundTimer--;
  }
}

bool isSoundTimerZero(Chip8* Chip){
  return Chip->soundTimer == 0;
}

static void op_0(Chip8* Chip, Instruction instruction){
  switch (instruction.instruction){
    case 0x00E0: /*00E0: Clear screen*/
      memset(Chip->screen, 0, sizeof(Chip->screen));
      #ifdef DEBUG
        for (int r = 0; r < 31; r++){
            char row[64];
            for (int c = 0; c < 63; c++)
            {
              row[c] = Chip->screen[r][c] ? '1' : '0';
            }
            row[63] = '\0';
            DEBUG_PRINT("%s", row);
          }
      #endif
      break;
    case 0x00EE: /*00EE Return from a subroutine*/
      DEBUG_PRINT("(before)| SP=%X | Stack[%X]=%X | PC=%X",Chip->SP,Chip->SP,Chip->stack[Chip->SP],Chip->PC);
      Chip->PC = Chip->stack[Chip->SP];
      Chip->SP+=2;
      DEBUG_PRINT("(after)| SP=%X | Stack[%X]=%X | PC=%X",Chip->SP,Chip->SP,Chip->stack[Chip->SP],Chip->PC);
      break;
  }
}

static void op_1(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("Instruction:%4X(PC <- nnn) | nnn:%3X | PC(before):%3X", instruction.instruction, instruction.nnn, Chip->PC);
  Chip->PC = instruction.nnn;
  DEBUG_PRINT("PC(now): %3X", Chip->PC);
}

static void op_2(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)| SP=%X | Stack[%X]=%X | PC=%X",Chip->SP,Chip->SP,Chip->stack[Chip->SP],Chip->PC);
  Chip->SP-=2;
  Chip->stack[Chip->SP] = Chip->PC;
  Chip->PC=instruction.nnn;
  DEBUG_PRINT("(after)| SP=%X | Stack[%X]=%X | PC=%X",Chip->SP,Chip->SP,Chip->stack[Chip->SP],Chip->PC);
}

static void op_3(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)| V[%X] | NN=%X | PC=%X",instruction.x,instruction.nn,Chip->PC);
  if(Chip->V[instruction.x] == instruction.nn){Chip->PC+=2;}
  DEBUG_PRINT("(after)| V[%X] | NN=%X | PC=%X",instruction.x,instruction.nn,Chip->PC);
}

static void op_4(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)| V[%X] | NN=%X | PC=%X",instruction.x,instruction.nn,Chip->PC);
  if(Chip->V[instruction.x] != instruction.nn){Chip->PC+=2;}
  DEBUG_PRINT("(after)| V[%X] | NN=%X | PC=%X",instruction.x,instruction.nn,Chip->PC);
}

static void op_5(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)| V[%X] | NN=%X | PC=%X",instruction.x,instruction.nn,Chip->PC);
  if(Chip->V[instruction.x] == Chip->V[instruction.y]){Chip->PC+=2;}
  DEBUG_PRINT("(after)| V[%X] | NN=%X | PC=%X",instruction.x,instruction.nn,Chip->PC);
}

static void op_6(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)Instruction:%4X(V[x] <- nn) | V[%X] = %X", instruction.instruction, instruction.x, Chip->V[instruction.x]);
  Chip->V[instruction.x] = instruction.nn;
  DEBUG_PRINT("(after)Instruction:%4X(V[x] <- nn) | V[%X] = %X", instruction.instruction, instruction.x, Chip->V[instruction.x]);

}

static void op_7(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)Instruction:%4X(V[x] += nn) | V[%X] = %X", instruction.instruction, instruction.x, Chip->V[instruction.x]);
  Chip->V[instruction.x] += instruction.nn;
  DEBUG_PRINT("(after)Instruction:%4X(V[x] += nn) | V[%X] = %X", instruction.instruction, instruction.x, Chip->V[instruction.x]);
}

static void op_8(Chip8* Chip, Instruction instruction){
  uint8_t carry = 0;
  switch(instruction.n){
    case 0x0: /* 8XY0 Store the value of register VY in register VX */
      Chip->V[instruction.x] = Chip->V[instruction.y];
      break;
    case 0x1: /* 8XY1 Set VX to VX OR VY */
      Chip->V[instruction.x] = Chip->V[instruction.x] | Chip->V[instruction.y];
      Chip->V[0xF] = 0;
      break;
    case 0x2: /* 8XY2 Set VX to VX AND VY */
      Chip->V[instruction.x] = Chip->V[instruction.x] & Chip->V[instruction.y];
      Chip->V[0xF] = 0;
      break;
    case 0x3: /* 8XY3 Set VX to VX XOR VY */
      Chip->V[instruction.x] = Chip->V[instruction.x] ^ Chip->V[instruction.y];
      Chip->V[0xF] = 0;
    break;
    case 0x4: /* 8XY4 Add Vy to Vx, if carry => VF=01, else => VF=00 */
      carry = (Chip->V[instruction.x] + Chip->V[instruction.y]) > 255 ? 0x01 : 0x00;
      Chip->V[instruction.x] += Chip->V[instruction.y];
      Chip->V[0xF] = carry;
      break;
    case 0x5: /* 8XY5 Vx = Vy - Vx, if borrow then Vf=00, else Vf=01 */
      carry = Chip->V[instruction.x] >= Chip->V[instruction.y] ? 0x01 : 0x00; 
      Chip->V[instruction.x] -= Chip->V[instruction.y];
      Chip->V[0x0F] = carry;
      break;
    case 0x6: /* 8XY6 Vx = Vy shifted right one bit, VF = least significant bit prior to the shift  */
      carry = Chip->V[instruction.y] & 0x01; 
      Chip->V[instruction.x] = Chip->V[instruction.y] >> 1;
      Chip->V[0x0F] = carry;
      break;
    case 0x7: /* 8XY7 Vx = Vy - Vx, if borrow then Vf=00, else Vf=01 */
      carry = Chip->V[instruction.y] < Chip->V[instruction.x] ? 0x00 : 0x01;
      Chip->V[instruction.x] = Chip->V[instruction.y] - Chip->V[instruction.x];
      Chip->V[0x0F] = carry;
      break;
    case 0xE: /* 8XYE Vx = Vy shifted left one bit, VF = most significant bit prior to the shift */
      carry = (Chip->V[instruction.y] & 0x80) > 0 ? 0x01 : 0x00 ;
      Chip->V[instruction.x] = Chip->V[instruction.y] << 1;
      Chip->V[0x0F] = carry;
      break;
  }
}

static void op_9(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)| V[%X] | NN=%X | PC=%X",instruction.x,instruction.nn,Chip->PC);
  if(Chip->V[instruction.x] != Chip->V[instruction.y]){Chip->PC+=2;}
  DEBUG_PRINT("(after)| V[%X] | NN=%X | PC=%X",instruction.x,instruction.nn,Chip->PC);
}

static void op_A(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)Instruction:%4X(I <- nnn) | I:%X", instruction.instruction, Chip->I);
  Chip->I = instruction.nnn;
  DEBUG_PRINT("(after)Instruction:%4X(I <- nnn) | I:%X", instruction.instruction, Chip->I);
}

static void op_B(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)V[0]=%X|NNN=%X|PC=%X",Chip->V[0],instruction.nnn,Chip->PC);
  Chip->PC = Chip->V[0] + instruction.nnn;
  DEBUG_PRINT("(after )V[0]=%X|NNN=%X|PC=%X",Chip->V[0],instruction.nnn,Chip->PC);
}

static void op_C(Chip8* Chip, Instruction instruction){
  /* CXNN Set VX to a random number with a mask of NN */
  DEBUG_PRINT("(before)Vx=%X,NN=%X",Chip->V[instruction.x],instruction.nn);
  Chip->V[instruction.x] = (rand() % instruction.nn) & instruction.nn;
  DEBUG_PRINT("(after)Vx=%X,NN=%X",Chip->V[instruction.x],instruction.nn);
}

static void op_D(Chip8* Chip, Instruction instruction){
  uint8_t guide;
  uint8_t index = 0;
  uint8_t height = instruction.n;
  uint8_t width = 0x08;
  Chip->V[0xF] = 0;
  DEBUG_PRINT("(before)VF=%X",Chip->V[0x0F]);

  Chip->V[instruction.y] = (Chip->V[instruction.y] & 31);
  Chip->V[instruction.x] = (Chip->V[instruction.x] & 63);
  
  for (uint8_t y = Chip->V[instruction.y] ; y < (Chip->V[instruction.y] + height) ; y++)
  {
    guide = 7;
    for (uint8_t x = Chip->V[instruction.x]; x < (Chip->V[instruction.x] + width) ; x++)
    {
      if (((Chip->memory[Chip->I+index] >> guide) & 0x01))
      {
        if(x < DISPLAY_WIDTH && y < DISPLAY_HEIGHT){
          // if(Chip->screen[Rango_32(y)][Rango_64(x)] > 0) { Chip->V[0xF] = 1;}
          // Chip->screen[Rango_32(y)][Rango_64(x)] ^= 1;

          if(Chip->screen[y][x] > 0) { Chip->V[0xF] = 1;}
          Chip->screen[y][x] ^= 1;
        }
           
      }
      guide--;
    }

    index += 0x01;
  }

  #ifdef DEBUG
  for (int r = 0; r < 31; r++)
  {
    char row[64];
    for (int c = 0; c < 63; c++)
    {
      row[c] = Chip->screen[r][c] ? '1' : '0';
    }
    row[63] = '\0';
    printf("%s\n", row);
  }
  #endif
  DEBUG_PRINT("(after )VF=%X",Chip->V[0x0F]);
}

static void op_E(Chip8* Chip, Instruction instruction){
  DEBUG_PRINT("(before)|KeyPressed=%d|V[%X]=%d|PC=%X",
  Chip->key_pressed,
  instruction.x,
  Chip->V[instruction.x],
  Chip->PC);

  #ifdef DEBUG
  for(int key = 0; key < 15; key++){
    DEBUG_PRINT("(before)V[%X]=%d",key,Chip->keys[key]);
  }
  #endif

  switch(instruction.nn){
    case 0x9E: /* Skip the following instruction if the key corresponding to the hex value currently stored in register VX is pressed */
      if(Chip->keys[Chip->V[instruction.x]]) {
        Chip->PC += 2;
      }
      break;
    case 0xA1:
      if(!Chip->keys[Chip->V[instruction.x]]) {
        Chip->PC += 2;
      }
      break;
  }

  DEBUG_PRINT("(after )|KeyPressed=%d|V[%X]=%d|PC=%X",
  Chip->key_pressed,
  instruction.x,
  Chip->V[instruction.x],
  Chip->PC);

  #ifdef DEBUG
    for(int key = 0; key < 15; key++){
      DEBUG_PRINT("(before)V[%X]=%d",key,Chip->keys[key]);
    }
  #endif
}

static void op_F(Chip8* Chip, Instruction instruction){
  switch(instruction.nn)
  {
	  case 0x0A: /* FX0A Vx = keypress*/
	    DEBUG_PRINT("(before)KeyPressed=%d|V%X=%d",Chip->key_pressed,instruction.x,Chip->V[instruction.x]);
      if(Chip->key_pressed == 0xFF || Chip->keys[Chip->key_pressed]){
        Chip->PC -= 2;
        break;
      }
      Chip->V[instruction.x] = Chip->key_pressed;
      Chip->key_pressed = 0xFF;
      DEBUG_PRINT("(after)KeyPressed=%d|V%X=%d",Chip->key_pressed,instruction.x,Chip->V[instruction.x]);
	    break;
    case 0x07: /* FX07 Vx = delayTimer */
      Chip->V[instruction.x] = Chip->delayTimer;
      break;
    case 0x15: /* FX15 Set the delay timer to the value of register VX */
      Chip->delayTimer = Chip->V[instruction.x];
      break;
    case 0x18: /* FX18 Set the sound timer to the value of register VX */
      DEBUG_PRINT("(before)SoundTimer=%X | Vx=%X",Chip->soundTimer,Chip->V[instruction.x]);
      Chip->soundTimer = Chip->V[instruction.x];
      DEBUG_PRINT("(after)SoundTimer=%X | Vx=%X",Chip->soundTimer,Chip->V[instruction.x]);
      break;
    case 0x1E: /* FX1E Add the value stored in register VX to register I */
      Chip->I += Chip->V[instruction.x];
      break;
    case 0X29: /* FX29 I = Vx */
      Chip->I = Chip->V[instruction.x];
      break;
    case 0x33: /* FX33  I:Hundreds (I + 1):tens (I + 2):units <- binary-coded decimal Vx value*/

      uint8_t num = Chip->V[instruction.x];

      DEBUG_PRINT("(before)num=%d;mem[%X]=%d;mem[%X]=%d;mem[%X]=%d",
        num,
        Chip->I,Chip->memory[Chip->I],
        Chip->I+1,Chip->memory[Chip->I+1],
        Chip->I+2,Chip->memory[Chip->I+2]);

      uint8_t units = num % 10;

      num = (num - units)/10;
      uint8_t tens = num % 10;

      num = (num - tens)/10;
      uint8_t hundreds = num % 10;

      Chip->memory[Chip->I]   = hundreds;
      Chip->memory[Chip->I+1] = tens;
      Chip->memory[Chip->I+2] = units;

      DEBUG_PRINT("(after)num=%d;mem[%X]=%d;mem[%X]=%d;mem[%X]=%d",
        num,
        Chip->I,Chip->memory[Chip->I],
        Chip->I+1,Chip->memory[Chip->I+1],
        Chip->I+2,Chip->memory[Chip->I+2]);

      break;
    case 0x55: /* FX55  Store the values of registers V0 to VX inclusive in memory starting at address. I is set to I + X + 1 after operation I */
      for(int register_index = 0; register_index <=instruction.x; register_index++){
        DEBUG_PRINT("(before)V[%d]=%X",register_index,Chip->V[register_index]);
        Chip->memory[Chip->I] = Chip->V[register_index];
        DEBUG_PRINT("(after)V[%d]=%X",register_index,Chip->V[register_index]);
        Chip->I++;
      }
      break;
    case 0x65: /* FX65 Fill V0 to Vx inclusive with values stored in memory starting at address I. I is set to I+X+1 after operation */

      for(int register_index = 0; register_index <=instruction.x; register_index++){
        DEBUG_PRINT("(before)V[%d]=%X",register_index,Chip->V[register_index]);
        Chip->V[register_index] = Chip->memory[Chip->I];
        DEBUG_PRINT("(after)V[%d]=%X",register_index,Chip->V[register_index]);
        Chip->I++;
      }
      break;
  }

}

static InstructionFunc InstructionTable[16] =
    { op_0, op_1, op_2, op_3, op_4,op_5, op_6, op_7, op_8, op_9, op_A, op_B, op_C, op_D, op_E, op_F };

void decodeExecute(Chip8* Chip, Instruction instruction){
  uint8_t opcode = (instruction.instruction >> 12) & 0xF;

  if (InstructionTable[opcode])
  {
    DEBUG_PRINT("F: %04X, %X", instruction.instruction, opcode);
    InstructionTable[opcode](Chip, instruction);
  }
  else
  {
    DEBUG_PRINT("NOF: %02X, %X", instruction.instruction, opcode);
  }
}
