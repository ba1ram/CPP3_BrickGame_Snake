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

struct SnakeSegment {
    int x, y;  // Координаты сегмента
};


class SnakeData{
    GameInfo_t GameInfo;
    std::vector<SnakeSegment> snake; 
    enum Direction { UP, DOWN, LEFT, RIGHT } dir;
    int food_x, food_y;

    double interval;
    time_t last_time;
    time_t current_time;


public:

    SnakeData();

    ~SnakeData();


    void userInput(UserAction_t action, bool hold);

    GameInfo_t updateCurrentState();

    int start(UserAction_t action);
    void game_over();

private:
    int field_init();
    int nextField_init();
    void reset_data();
    void delete_field();
    void spawn();
    int moving();
    int attaching();
};


}