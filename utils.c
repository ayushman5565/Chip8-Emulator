#include "utils.h"

static double phase = 0.0f;

void set_config_from_args(config_t *config)
{
    /* TODO -> Add functionality to take use user args passed in terminal */
    config->WINDOW_WIDTH = 64;
    config->WINDOW_HEIGHT = 32;
    config->scale_factor = 20;
    strcpy(config->WINDOW_NAME, "CHIP8 Emulator");
}

void init_window(config_t *config)
{
    InitWindow(config->WINDOW_WIDTH * config->scale_factor,
               config->WINDOW_HEIGHT * config->scale_factor,
               config->WINDOW_NAME);
}

void gen_square_wave(void *buffer, unsigned int frames)
{
    // LoadAudioStream() was created with 32-bit samples, so raylib provides
    // a buffer of 32-bit floats here.  Writing doubles would overrun it.
    float *samples = (float *)buffer;
    for (unsigned int i = 0; i < frames; i++)
    {
        // Square wave: 1 if phase < PI and -1 if phase >= PI
        samples[i] = (phase < PI) ? (float)AMPLITUDE : -(float)AMPLITUDE;
        phase += PHASE_INCREMENT;
        if (phase >= 2.0f * PI)
            phase -= 2.0f * PI;
    }
}

AudioStream init_audio()
{
    InitAudioDevice();
    if (!IsAudioDeviceReady())
    {
        fprintf(stderr, "Could not initialize audio device\n");
        // InitWindow() can fail independently (for example, in a headless
        // session).  Do not close a window that raylib never initialized.
        if (IsWindowReady())
            CloseWindow();
        exit(1);
    }
    // Lower the buffer lower the latency but higher the CPU usage.
    SetAudioStreamBufferSizeDefault(512);
    // Creating a mono audio stream
    AudioStream stream = LoadAudioStream(SAMPLE_RATE, 32, 1);
    SetAudioStreamVolume(stream, 1.0f);
    SetAudioStreamCallback(stream, gen_square_wave);

    return stream;
}

void handle_input(chip8_t *chip8)
{
    if (IsKeyPressed(KEY_SPACE))
    {
        chip8->is_running = !chip8->is_running;
    }
    /*
        Key-Mapping
        123C  ->  1234
        456D  ->  QWER
        789E  ->  ASDF
        A0BF  ->  ZXCV
    */

    if (IsKeyDown(KEY_ONE))
        chip8->keypad[0x1] = true;
    if (IsKeyUp(KEY_ONE))
        chip8->keypad[0x1] = false;
    if (IsKeyDown(KEY_TWO))
        chip8->keypad[0x2] = true;
    if (IsKeyUp(KEY_TWO))
        chip8->keypad[0x2] = false;
    if (IsKeyDown(KEY_THREE))
        chip8->keypad[0x3] = true;
    if (IsKeyUp(KEY_THREE))
        chip8->keypad[0x3] = false;
    if (IsKeyDown(KEY_FOUR))
        chip8->keypad[0xC] = true;
    if (IsKeyUp(KEY_FOUR))
        chip8->keypad[0xC] = false;

    if (IsKeyDown(KEY_Q))
        chip8->keypad[0x4] = true;
    if (IsKeyUp(KEY_Q))
        chip8->keypad[0x4] = false;
    if (IsKeyDown(KEY_W))
        chip8->keypad[0x5] = true;
    if (IsKeyUp(KEY_W))
        chip8->keypad[0x5] = false;
    if (IsKeyDown(KEY_E))
        chip8->keypad[0x6] = true;
    if (IsKeyUp(KEY_E))
        chip8->keypad[0x6] = false;
    if (IsKeyDown(KEY_R))
        chip8->keypad[0xD] = true;
    if (IsKeyUp(KEY_R))
        chip8->keypad[0xD] = false;

    if (IsKeyDown(KEY_A))
        chip8->keypad[0x7] = true;
    if (IsKeyUp(KEY_A))
        chip8->keypad[0x7] = false;
    if (IsKeyDown(KEY_S))
        chip8->keypad[0x8] = true;
    if (IsKeyUp(KEY_S))
        chip8->keypad[0x8] = false;
    if (IsKeyDown(KEY_D))
        chip8->keypad[0x9] = true;
    if (IsKeyUp(KEY_D))
        chip8->keypad[0x9] = false;
    if (IsKeyDown(KEY_F))
        chip8->keypad[0xE] = true;
    if (IsKeyUp(KEY_F))
        chip8->keypad[0xE] = false;

    if (IsKeyDown(KEY_Z))
        chip8->keypad[0xA] = true;
    if (IsKeyUp(KEY_Z))
        chip8->keypad[0xA] = false;
    if (IsKeyDown(KEY_X))
        chip8->keypad[0x0] = true;
    if (IsKeyUp(KEY_X))
        chip8->keypad[0x0] = false;
    if (IsKeyDown(KEY_C))
        chip8->keypad[0xB] = true;
    if (IsKeyUp(KEY_C))
        chip8->keypad[0xB] = false;
    if (IsKeyDown(KEY_V))
        chip8->keypad[0xF] = true;
    if (IsKeyUp(KEY_V))
        chip8->keypad[0xF] = false;
}

void init_chip8(chip8_t *chip8, char *rom_name)
{
    chip8->is_running = true;
    const uint32_t entry_point = 0x200; // CHIP8 Roms are usually loaded from 0x200 in RAM
    strcpy(chip8->rom_name, rom_name);
    chip8->PC = entry_point; // PC pointing at the entry point
    const uint64_t max_size = sizeof(chip8->ram) - entry_point;

    chip8->stack_ptr = &chip8->stack[0];

    const uint8_t font[] = {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    /* Finding the size of the ROM first. */
    FILE *rom = fopen(rom_name, "rb");
    fseek(rom, 0, SEEK_END);
    uint64_t rom_size = ftell(rom);
    rewind(rom);

    /* Loading the ROM in the memory */
    assert(rom_size <= max_size);
    size_t bytes_read = fread(&chip8->ram[entry_point], 1, rom_size, rom);
    assert(bytes_read == rom_size);
    fclose(rom);
    /* Loading Font in the RAM */
    memcpy(&(chip8->ram[0x00]), &font, sizeof(font));

    /* Initialize Audio systems */
}

void update_screen(chip8_t *chip8, config_t *config)
{
    for (uint64_t i = 0; i < sizeof(chip8->display); i++)
    {
        uint32_t pos_x = (i % config->WINDOW_WIDTH) * config->scale_factor;
        uint32_t pos_y = (i / config->WINDOW_WIDTH) * config->scale_factor;
        if (chip8->display[i])
        {

            /* TODO : The borders of individual rectangle are not drawn */
            DrawRectangle(pos_x, pos_y, config->scale_factor, config->scale_factor, FG_COLOR);
        }
        else
        {
            DrawRectangle(pos_x, pos_y, config->scale_factor, config->scale_factor, BG_COLOR);
        }
    }
}

int random_num()
{;
    return (rand() % 256);
}

void update_timers(chip8_t *chip8, AudioStream stream)
{
    if (chip8->delay_timer > 0)
    {
        chip8->delay_timer--;
    }
    if (chip8->sound_timer > 0)
    {
        chip8->sound_timer--;
        PlayAudioStream(stream);
    }
    else
    {
        PauseAudioStream(stream);
    }
}

void emulate_instruction(chip8_t *chip8, inst_t *inst, config_t *config)
{
    /* DXYN */
    uint16_t instruction = (chip8->ram[chip8->PC] << 8) | chip8->ram[chip8->PC + 1];
    chip8->PC += 2;
    inst->OPCODE = instruction;
    inst->NNN = instruction & 0x0FFF;
    inst->NN = instruction & 0x00FF;
    inst->N = instruction & 0x000F;
    inst->X = (instruction >> 8) & 0x0F;
    inst->Y = (instruction >> 4) & 0x0F;

    switch ((instruction >> 12) & 0x0F)
    {
    case 0x00:
        if (inst->NN == 0xE0)
        {
            /* 00E0 : Clears the screen */
            memset(&(chip8->display), false, sizeof(chip8->display));
        }
        else if (inst->NN == 0xEE)
        {
            /* 00EE : Returns from a subroutine */
            chip8->stack_ptr--;
            chip8->PC = *chip8->stack_ptr;
        }
        break;
    case 0x01:
        /* 1NNN : Sets PC to NNN */
        chip8->PC = inst->NNN;
        break;
    case 0x02:
        /* 2NNN : Calls the subroutine at NNN */
        *chip8->stack_ptr = chip8->PC;
        chip8->stack_ptr++;
        chip8->PC = inst->NNN;
        break;
    case 0x03:
        /* 3XNN : Skips the next instruction if VX equals NN */
        if (chip8->V[inst->X] == inst->NN)
        {
            chip8->PC += 2;
        }
        break;
    case 0x04:
        /* 4XNN : Skips the instruction if VX != NN */
        if (chip8->V[inst->X] != inst->NN)
        {
            chip8->PC += 2;
        }
        break;
    case 0x05:
        /* 5XY0 : Skips the instruction if VX == VY */
        if (chip8->V[inst->X] == chip8->V[inst->Y])
        {
            chip8->PC += 2;
        }
        break;
    case 0x06:
        /* 6XNN : Sets VX to NN */
        chip8->V[inst->X] = inst->NN;
        break;
    case 0x07:
        /* 7XNN : Add NN to VX */
        chip8->V[inst->X] += inst->NN;
        break;
    case 0x08:
        switch (inst->N)
        {
        case 0x0:
            /* 8XY0 : Sets VX to the value of VY */
            chip8->V[inst->X] = chip8->V[inst->Y];
            break;
        case 0x01:
            /* 8XY1 : Set VX to VX OR VY (Bitwise OR) */
            chip8->V[inst->X] |= chip8->V[inst->Y];
            break;
        case 0x02:
            /* 8XY2 : Sets VX to VX AND VY (Bitwise AND) */
            chip8->V[inst->X] &= chip8->V[inst->Y];
            break;
        case 0x03:
            /* 8XY3 : Sets VX to VX xor VY */
            chip8->V[inst->X] ^= chip8->V[inst->Y];
            break;
        case 0x04:
            /* 8XY4 : Adds VY to VX. VF is set to 1 when there's an overflow, and to 0 when there is not */
            if ((uint16_t)(chip8->V[inst->X] + chip8->V[inst->Y]) > 255)
            {
                chip8->V[0xF] = 1;
            }
            else
            {
                chip8->V[0xF] = 0;
            }
            chip8->V[inst->X] += chip8->V[inst->Y];
            break;
        case 0x05:
            /* 8XY5 : VY is subtracted from VX. VF is set to 0 when there's an underflow, and 1 when there is not. (i.e. VF set to 1 if VX >= VY and 0 if not). */
            if (chip8->V[inst->Y] > chip8->V[inst->X])
            {
                chip8->V[0xF] = 0;
            }
            else
            {
                chip8->V[0xF] = 1;
            }
            chip8->V[inst->X] -= chip8->V[inst->Y];
            break;
        case 0x06:
            /* 8XY6 : Shifts VX to the right by 1, then stores the least significant bit of VX prior to the shift into VF. */
            chip8->V[0xF] = chip8->V[inst->X] & (uint8_t)1;
            chip8->V[inst->X] >>= 1;
            break;
        case 0x07:
            /* 8XY7 : Sets VX to VY minus VX. VF is set to 0 when there's an underflow, and 1 when there is not. (i.e. VF set to 1 if VY >= VX). */
            chip8->V[inst->X] = chip8->V[inst->Y] - chip8->V[inst->X];
            if (chip8->V[inst->X] > chip8->V[inst->Y])
            {
                chip8->V[0xF] = 0;
            }
            else
            {
                chip8->V[0xF] = 1;
            }
            break;
        case 0x0E:
            /* 8XYE : Shifts VX to the left by 1, then sets VF to 1 if the most significant bit of VX prior to that shift was set, or to 0 if it was unset. */
            if (chip8->V[inst->X] & (uint8_t)(1 << 7))
            {
                chip8->V[0xF] = 1;
            }
            else
            {
                chip8->V[0xF] = 0;
            }
            chip8->V[inst->X] <<= 1;
            break;
        default:
            printf("Unimplemented or incorrect OPCODE!\n");
            break;
        }
        break;
    case 0x09:
        /* 9XY0 : Skips the next instruction if VX does not equal VY. */
        if (chip8->V[inst->X] != chip8->V[inst->Y])
        {
            chip8->PC += 2;
        }
        break;
    case 0x0A:
        /* ANNN : Sets I to address NNN */
        chip8->I = inst->NNN;
        break;
    case 0x0B:
        /* BNNN : Jumps to address NNN plus V0 */
        chip8->PC = chip8->V[0x0] + inst->NNN;
        break;
    case 0x0C:
        /* CXNN : Sets VX to bitwise AND operation on a random number (generally between 0 and 255) and NN */
        chip8->V[inst->X] = random_num() & inst->NN;
        break;
    case 0x0D:
        /* DXYN : Draws a sprite at coordinate (VX, VY) that has a width of 8 pixels and a height of N pixels. Each row of 8 pixels is read as bit-coded starting from memory location I; I value does not change after the execution of this instruction. As described above, VF is set to 1 if any screen pixels are flipped from set to unset when the sprite is drawn, and to 0 if that does not happen. */

        uint32_t x_pos = chip8->V[inst->X] % config->WINDOW_WIDTH;
        uint32_t y_pos = chip8->V[inst->Y] % config->WINDOW_HEIGHT;
        const uint32_t original_x_pos = x_pos;
        chip8->V[0xF] = 0;

        for (int i = 0; i < inst->N; i++)
        {
            x_pos = original_x_pos; // Reset X after every row drawn
            uint8_t sprite_data = chip8->ram[chip8->I + i];
            for (int j = 7; j >= 0; j--)
            {
                bool sprite_bit = sprite_data & (1 << j);
                if (sprite_bit && chip8->display[y_pos * config->WINDOW_WIDTH + x_pos])
                {
                    chip8->V[0xF] = 1;
                }
                chip8->display[y_pos * config->WINDOW_WIDTH + x_pos] ^= sprite_bit;
                x_pos++;
                if (x_pos >= config->WINDOW_WIDTH)
                    break;
            }
            y_pos++;
            if (y_pos >= config->WINDOW_HEIGHT)
                break;
        }
        break;
    case 0x0E:
        if (inst->NN == 0x9E)
        {
            /* EX9E : Skips the next instruction if the key stored in VX(only   consider the lowest nibble) is pressed. */
            uint8_t key = chip8->V[inst->X] & 0x0F;
            if (chip8->keypad[key])
            {
                chip8->PC += 2;
            }
        }
        else if (inst->NN == 0xA1)
        {
            /* EXA1 : Skips the next instruction if the key stored in VX(only consider the lowest nibble) is not pressed. */
            uint8_t key = chip8->V[inst->X] & 0x0F;
            if (!(chip8->keypad[key]))
            {
                chip8->PC += 2;
            }
        }
        else
        {
            printf("Unimplemented or Incorrect OPCODE!\n");
        }
        break;
    case 0x0F:
        switch (inst->NN)
        {
        case 0x07:
            /* FX07 : Sets VX to the value of the delay timer. */
            chip8->V[inst->X] = chip8->delay_timer;
            break;
        case 0x0A:
            /* A key press is awaited, and then stored in VX (blocking operation, all instruction halted until next key event, delay and sound timers should continue processing). */
            bool found = false;
            for (uint8_t i = 0; i < 16; i++)
            {
                if (chip8->keypad[i])
                {
                    chip8->V[inst->X] = i;
                    found = true;
                    break;
                }
            }
            if (!found)
                chip8->PC -= 2;
            break;
        case 0x15:
            /* FX15 : Sets the delay timer to VX. */
            chip8->delay_timer = chip8->V[inst->X];
            break;
        case 0x18:
            /* FX18 : Sets the sound timer to VX. */
            chip8->sound_timer = chip8->V[inst->X];
            break;
        case 0x1E:
            /* FX1E : Adds VX to I. VF is not affected. */
            chip8->I += chip8->V[inst->X];
            break;
        case 0x29:
            /* FX29 : Sets I to the location of the sprite for the character in VX.
            Characters 0-F (in hexadecimal) are represented by a 4x5 font. */
            uint8_t character = chip8->V[inst->X] & 0x0F; // Only consider the lowest nibble
            chip8->I = character * 5;                     // Each character is 5 bytes long
            break;
        case 0x33:
            /* FX33 : Stores the binary-coded decimal representation of VX, with the most significant of three digits at the address in I, the middle digit at I plus 1, and the least significant digit at I plus 2. (In other words, take the decimal representation of VX, place the hundreds digit in memory at location in I, the tens digit at location I+1, and the ones digit at location I+2.) */
            chip8->ram[chip8->I] = chip8->V[inst->X] / 100;
            chip8->ram[chip8->I + 1] = (chip8->V[inst->X] / 10) % 10;
            chip8->ram[chip8->I + 2] = chip8->V[inst->X] % 10;
            break;
        case 0x55:
            /* FX55 : Stores V0 to VX (including VX) in memory starting at address I. The offset from I is increased by 1 for each value written, but I itself is left unmodified. */
            for (uint8_t i = 0; i <= inst->X; i++)
            {
                chip8->ram[chip8->I + i] = chip8->V[i];
            }
            break;
        case 0x65:
            /* FX65 : Fills V0 to VX (including VX) with values from memory starting at address I. The offset from I is increased by 1 for each value written, but I itself is left unmodified. */
            for (uint8_t i = 0; i <= inst->X; i++)
            {
                chip8->V[i] = chip8->ram[chip8->I + i];
            }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}
