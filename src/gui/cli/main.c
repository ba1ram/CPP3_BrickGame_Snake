#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>  // Для функции sleep
#include "interface.h"
// #include "../../brick_game/tetris/source_code/tetris.h"
#include "../../brick_game/snake/snake.h"
#include <cstring>
#include <chrono>
#include <locale.h> // Для поддержки Unicode

#ifdef __cplusplus
extern "C" {
#endif




// void tetris(){
//     game_state_init();
//     bool keyHold = 0;
//     while(true){
//         draw_interface(updateCurrentState());
//         userInput(entered_key(&keyHold), keyHold);
//         napms(10);
//     }
//     game_state_remove();
// }

void snake() {
    s21::SnakeData snake;
    bool keyHold = 0;

    using clock = std::chrono::steady_clock;
    auto last_move_time = clock::now();

    while (true) {
        auto now = clock::now();
        double elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_move_time).count();

        s21::GameInfo_t snake_state = snake.updateCurrentState();
        GameInfo_t draw_state;
        memcpy(&draw_state, &snake_state, sizeof(GameInfo_t));
        draw_interface(draw_state);

        UserAction_t input = entered_key(&keyHold);

        // --- Немедленно обрабатываем действия, не связанные с движением ---
        if (input == Start || input == Pause || input == Terminate) {
            snake.userInput(static_cast<s21::UserAction_t>(input), keyHold);
        }

        // --- Движение обрабатываем по таймеру ---
        double interval = snake.getIntervalForLevel(snake_state.level, input == Action && keyHold);
        if (elapsed >= interval && !snake_state.pause) {
            // None — просто тик, без нового направления
            snake.userInput(s21::UserAction_t::None, keyHold);
            last_move_time = now;
        }

        // --- Обновляем направление, если была нажата стрелка ---
        if (input == Left || input == Right || input == Up || input == Down) {
            snake.userInput(static_cast<s21::UserAction_t>(input), keyHold);
        }

        napms(5);
    }
}



int main(){
    srand(time(NULL));
    setlocale(LC_ALL, "");

    initscr();
    curs_set(0); // Скрываем курсор
    noecho(); // Отключаем ввод символов в терминал
    cbreak(); // Включаем мгновенное чтение с клавиатуры
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE); // Ввод без блокировки

    //tetris();
    snake();


    endwin();

    return 0;
}


#ifdef __cplusplus
}
#endif


