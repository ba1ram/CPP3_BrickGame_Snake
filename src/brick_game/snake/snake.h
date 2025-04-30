#pragma once
#include <stdlib.h>
#include <time.h>
#include <vector>
#include <iostream>

namespace s21{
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
    Action,
    None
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

struct SnakeSegment {
    int x, y;  // Координаты сегмента
};


class SnakeData{
    GameInfo_t GameInfo;
    std::vector<SnakeSegment> snake; 
    enum Direction { UP, DOWN, LEFT, RIGHT } dir;
    
public:
    int food_x, food_y;

    SnakeData();

    ~SnakeData();


    void userInput(UserAction_t action, bool hold);

    GameInfo_t updateCurrentState();

    double getIntervalForLevel(int level, bool accelerated = false) {
        double base = 500.0; // базовая задержка в миллисекундах для 1 уровня
        double min = 100.0;   // минимальная задержка на 10 уровне
        double step = (base - min) / 9.0;
        double interval = base - (level - 1) * step;
    
        if (accelerated) interval = min;  // если ускорение, то всегда как 10 уровень
    
        return interval;
    }
    int start(UserAction_t action);
    void game_over();


    void clearFieldCell(int x, int y) {
        if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
            GameInfo.field[x][y] = 0;
        }
    }

private:
    int field_init();
    int nextField_init();
    void reset_data();
    void delete_field();
    void spawn();
    int moving();
    int attaching();
    void write_high_score();
    void update_high_score();
};


}