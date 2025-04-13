#pragma once
#include <stdlib.h>

#define ON 1
#define OFF 0

#define WIDTH 10
#define HEIGHT 20


typedef enum {
    Start,
    Pause,
    Terminate,
    Left,
    Right,
    Up,
    Down,
    Action
} UserAction_t;

typedef struct {
    int **field;
    int **next;
    int score;
    int high_score;
    int level;
    int speed;
    int pause;
} GameInfo_t;


class SnakeData{
    GameInfo_t GameInfo;

public:

    SnakeData(){
        field_init();
        GameInfo.score = 0;
        write_high_score();
        GameInfo.level = 1;
        GameInfo.speed = 1;
        GameInfo.pause = ON;
    }


    void userInput(UserAction_t action, bool hold);

    GameInfo_t updateCurrentState();


private:
    int field_init() {
        try {
            GameInfo.field = new int*[HEIGHT];
            for (int i = 0; i < HEIGHT; i++) {
                GameInfo.field[i] = new int[WIDTH](); // Инициализация нулями
            }
            return 0;
        } catch (...) {
            // Освобождаем память при исключении
            if (GameInfo.field) {
                for (int i = 0; i < HEIGHT && GameInfo.field[i]; i++) {
                    delete[] GameInfo.field[i];
                }
                delete[] GameInfo.field;
                GameInfo.field = nullptr;
            }
            return 1;
        }
    }


};