#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "interface.h"

#include "../../brick_game/tetris/source_code/tetris.h"
#include "../../brick_game/snake/snake.h"
#include <cstring>
#include <chrono>
#include <locale.h>

#ifdef __cplusplus
extern "C" {
#endif

void run_tetris() {
    game_state_init();
    bool keyHold = 0;
    while(true) {
        GameInfo_t state = updateCurrentState();
        draw_interface(state);
        UserAction_t input = entered_key(&keyHold);
        userInput(input, keyHold);
        napms(10);
    }
    game_state_remove();
}

void run_snake() {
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

        if (input == Start || input == Pause || input == Terminate) {
            snake.userInput(static_cast<s21::UserAction_t>(input), keyHold);
        }

        double interval = snake.getIntervalForLevel(snake_state.level, input == Action && keyHold);
        if (elapsed >= interval && !snake_state.pause) {
            snake.userInput(s21::UserAction_t::None, keyHold);
            last_move_time = now;
        }

        if (input == Left || input == Right || input == Up || input == Down) {
            snake.userInput(static_cast<s21::UserAction_t>(input), keyHold);
        }

        napms(5);
    }
}

int main() {
    srand(time(NULL));
    setlocale(LC_ALL, "");

    initscr();
    curs_set(0);
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    // Выбор игры
    printw("Выберите игру:\n1 - Тетрис\n2 - Змейка\n");
    refresh();
    
    int choice = getch();
    while (choice != '1' && choice != '2') {
        choice = getch();
    }
    
    clear();
    
    if (choice == '1') {
        run_tetris();
    } else {
        run_snake();
    }

    endwin();
    return 0;
}

#ifdef __cplusplus
}
#endif