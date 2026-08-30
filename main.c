#include "utils.h"

int main(int argc, char *argv[])
{
    assert(argc >= 2);

    // Accumulator for managing timers
    double cpu_accumulator = 0.0;
    double timer_accumulator = 0.0;

    // Initialization
    //--------------------------------------------------------------------
    uint64_t now = time(NULL);
    srand(now);
    config_t *config = malloc(sizeof(config_t));
    chip8_t *chip8 = calloc(1, sizeof(chip8_t));
    inst_t *inst = malloc(sizeof(inst_t));

    set_config_from_args(config);
    init_window(config);
    init_chip8(chip8, argv[1]);

    SetTargetFPS(60); // Set our emulator to 60FPS
    //----------------------------------------------------------------------

    // Initializing Audio sub-systems
    //----------------------------------------------------------------------
    AudioStream stream = init_audio();

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update
        //--------------------------------------------------------------------
        handle_input(chip8);

        // Draw
        BeginDrawing();
        ClearBackground(BG_COLOR);
        if (chip8->is_running)
        {
            double elasped = GetFrameTime();
            // Avoid a huge catch-up after the app was paused.
            if (elasped > 0.25)
                elasped = 0.25;
             
            cpu_accumulator += elasped;
            timer_accumulator += elasped;
            
            while (cpu_accumulator >= CPU_STEP)
            {
                emulate_instruction(chip8, inst, config);
                cpu_accumulator -= CPU_STEP;
            }

            while(timer_accumulator >= TIMER_STEP)
            {
                update_timers(chip8,stream);
                timer_accumulator -= TIMER_STEP;
            }
        }

        update_screen(chip8, config);
        EndDrawing();
    }

    // De-Initialization
    //---------------------------------------------------------------------------
    free(config);
    free(chip8);
    free(inst);
    UnloadAudioStream(stream);
    CloseAudioDevice();
    CloseWindow();
    //---------------------------------------------------------------------------

    return 0;
}
