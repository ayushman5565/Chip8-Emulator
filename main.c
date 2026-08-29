#include "utils.h"

int main(int argc, char *argv[])
{
    assert(argc >= 2);

    // Initialization
    //--------------------------------------------------------------------
    config_t *config = malloc(sizeof(config_t));
    chip8_t *chip8 = calloc(1, sizeof(chip8_t));
    inst_t *inst = malloc(sizeof(inst_t));

    set_config_from_args(config);
    init_window(config);
    init_chip8(chip8, argv[1]);

    SetTargetFPS(60); // Set our emulator to 60FPS
    //----------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update
        //--------------------------------------------------------------------
        handle_input(chip8);
        
        // Draw
        BeginDrawing();
        ClearBackground(BG_COLOR);
        if(chip8->is_running)
        {
            emulate_instruction(chip8, inst, config);
            update_timers(chip8);
        }
        update_screen(chip8, config);
        EndDrawing();
    }

    // De-Initialization
    //---------------------------------------------------------------------------
    free(config);
    free(chip8);
    free(inst);
    CloseWindow();
    //---------------------------------------------------------------------------

    return 0;
}
