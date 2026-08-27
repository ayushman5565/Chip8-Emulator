#include "utils.h"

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

void handle_input(chip8_t *chip8, config_t *config)
{
    uint16_t key_press = GetKeyPressed();
}

void init_chip8(chip8_t *chip8, char *rom_name)
{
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
    size_t bytes_read = fread(&chip8->ram[entry_point],1,rom_size,rom);
    assert(bytes_read == rom_size);
    fclose(rom);
    /* Loading Font in the RAM */
    memcpy(&(chip8->ram[0x00]), &font, sizeof(font));
}

void update_screen(chip8_t *chip8, config_t *config)
{
    for (int i = 0; i < sizeof(chip8->display); i++)
    {
        uint32_t pos_x = (i % config->WINDOW_WIDTH) * config->scale_factor;
        uint32_t pos_y = (i / config->WINDOW_WIDTH) * config->scale_factor;
        if (chip8->display[i])
        {
            DrawRectangleLines(pos_x, pos_y, config->scale_factor, config->scale_factor, FG_COLOR);
            DrawRectangle(pos_x, pos_y, config->scale_factor, config->scale_factor, FG_COLOR);
        }
        else
        {
            DrawRectangleLines(pos_x, pos_y, config->scale_factor, config->scale_factor, BG_COLOR);
            DrawRectangle(pos_x, pos_y, config->scale_factor, config->scale_factor, BG_COLOR);
        }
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
    case 0x06:
        /* 6XNN : Sets VX to NN */
        chip8->V[inst->X] = inst->NN;
        break;
    case 0x07:
        /* 7XNN : Add NN to VX */
        chip8->V[inst->X] += inst->NN;
        break;
    case 0x0A:
        /* ANNN : Sets I to address NNN */
        chip8->I = inst->NNN;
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
    default:
        break;
    }
}