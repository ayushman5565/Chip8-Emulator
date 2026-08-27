#include "utils.h"

int main(int argc, char *argv[])
{
    assert(argc >= 2);


    config_t *config = malloc(sizeof(config_t));
    set_config_from_args(config);
    init_window(config);

    chip8_t* chip8 = calloc(1,sizeof(chip8_t));

    inst_t* inst = malloc(sizeof(inst_t));
    
    init_chip8(chip8, argv[1]);
    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(BG_COLOR);
        // handle_input(chip8,config);
        emulate_instruction(chip8,inst,config);
        update_screen(chip8,config);    

        EndDrawing();
    }

    free(config);
    free(chip8);
    free(inst);
    CloseWindow();

    return 0;
}
