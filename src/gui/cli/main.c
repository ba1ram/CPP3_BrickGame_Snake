#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>  // Для функции sleep
#include "interface.h"
// #include "../../brick_game/tetris/source_code/tetris.h"
#include "../../brick_game/snake/snake.h"
#include <cstring>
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

void snake(){
    s21::SnakeData snake;
    bool keyHold = 0;
    while(true) {
        // Явное преобразование типов
        s21::GameInfo_t snake_state = snake.updateCurrentState();
        GameInfo_t draw_state;

        // Копируем необходимые данные из snake_state в draw_state
        memcpy(&draw_state, &snake_state, sizeof(GameInfo_t));
        draw_interface(draw_state);
        
        // Преобразуем UserAction_t в s21::UserAction_t
        UserAction_t input = entered_key(&keyHold);
        snake.userInput(static_cast<s21::UserAction_t>(input), keyHold);
        
        napms(100);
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


