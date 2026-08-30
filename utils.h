#include <stdio.h>
#include <raylib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>
#include <stdint.h>
#include <malloc.h>
#include <time.h>
#include <math.h>

#define BG_COLOR CLITERAL(Color){0, 0, 0, 0}         // R8BG8A8 values of BG color
#define FG_COLOR CLITERAL(Color){255, 255, 255, 255} // R8BG8A8 values of FG color

#define SAMPLE_RATE 44100.0f
#define FREQUENCY 440.0f // Hz
#define PHASE_INCREMENT (2.0f * (float)PI * FREQUENCY / SAMPLE_RATE)
#define AMPLITUDE 0.5f

#define CPU_HZ  400.0f
#define CPU_STEP (1.0f / CPU_HZ)
#define TIMER_STEP (1.0f / 60.0f)

/* Configuration for CHIP8 emulator */
typedef struct
{
    uint32_t WINDOW_WIDTH;  // Window width
    uint32_t WINDOW_HEIGHT; // Window height
    uint8_t scale_factor;   // Scale factor for window size
    char WINDOW_NAME[16];   // Name of the window

} config_t;

/* CHIP8 emulator */
typedef struct
{
    uint8_t ram[4096];     // RAM of the machine (4Kb)
    uint8_t V[16];         // General Purpose Registers
    uint16_t PC;           // Program Counter
    uint16_t I;            // Index Register
    uint8_t delay_timer;   // Delay Timer
    uint8_t sound_timer;   // Sound Timer
    uint16_t stack[16];    // Stack for subroutines
    bool display[64 * 32]; // Original Chip8 resolution
    bool keypad[16];       // KeyPad of Chip8
    char rom_name[64];     // Current ROM being executed
    uint16_t *stack_ptr;
    bool is_running; // Flag to indicate if the emulator is running

} chip8_t;

/* Structure of a CHIP8 instruction */
typedef struct
{
    uint16_t OPCODE;
    uint16_t NNN; // The 2nd, 3rd and 4th nibble of instruction
    uint8_t NN;   // 3rd and 4th nibble of instruction
    uint8_t N;    // 4th nibble of instruction
    uint8_t X;    // 2nd nibble of instruction
    uint8_t Y;    // 3rd nibble of instruction
} inst_t;

/* Set configuration for Emulator */
void set_config_from_args(config_t *config);
/* Initializes window with set config */
void init_window(config_t *config);
/* Handles the user input */
void handle_input(chip8_t *chip8);
/* Initializes CHIP8 machine */
void init_chip8(chip8_t *chip8, char *rom_name);
/* Emulates CHIP8 instructions */
void emulate_instruction(chip8_t *chip8, inst_t *inst, config_t *config);
/* Updates screen pixels */
void update_screen(chip8_t *chip8, config_t *config);
/* Generates a random number between 0 and 255 */
int random_num();
/* Update delay and sound timers */
void update_timers(chip8_t *chip8, AudioStream stream);
/* Initailizes audio sub-systems */
AudioStream init_audio();
/* Callback to generate square wave sample */
void gen_square_wave(void *buffer, unsigned int frames);
