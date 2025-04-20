#include "snake.h"


namespace s21{

SnakeData::SnakeData(){
    field_init();
    nextField_init();
    reset_data();
}

SnakeData::~SnakeData(){
    delete_field();
}

void SnakeData::userInput(UserAction_t action, bool hold) {
    int startFlag = start(action);
    if(action == Pause) GameInfo.pause = !GameInfo.pause;
    if(action == Terminate) game_over();

    if (!GameInfo.pause) {
        if(startFlag) spawn();

        // Обновляем направление с проверкой на "разворот"
        if(action == UserAction_t::Up && dir != DOWN) dir = UP;
        else if(action == UserAction_t::Down && dir != UP) dir = DOWN;
        else if(action == UserAction_t::Left && dir != RIGHT) dir = LEFT;
        else if(action == UserAction_t::Right && dir != LEFT) dir = RIGHT;

        if(moving()) {
            if(attaching()) {
                game_over();
            } else {
                spawn();
            }
        }
    }
}

int SnakeData::moving() {
    SnakeSegment head = snake[0];
    SnakeSegment new_head = head;
    
    switch (dir) {  // Используем сохранённое направление
        case UP:    new_head.y--; break;
        case DOWN:  new_head.y++; break;
        case LEFT:  new_head.x--; break;
        case RIGHT: new_head.x++; break;
    }

    // Проверка коллизий ДО перемещения
    if (new_head.x < 0 || new_head.x >= WIDTH || 
        new_head.y < 0 || new_head.y >= HEIGHT ||
        GameInfo.field[new_head.y][new_head.x] == 1) {
        return 1;  // Коллизия
    }

    // Добавляем новую голову
    snake.insert(snake.begin(), new_head);
    GameInfo.field[new_head.y][new_head.x] = 1;
    
    return 0;
}

int SnakeData::attaching() {
    SnakeSegment head = snake[0];
    bool ate_food = (head.x == food_x && head.y == food_y);
    
    if (!ate_food) {
        // Удаляем хвост
        SnakeSegment tail = snake.back();
        snake.pop_back();
        GameInfo.field[tail.y][tail.x] = 0;
        return 0;
    } else {
        // Еда съедена - змея растёт
        GameInfo.score++;
        return 0;
    }
}

void SnakeData::spawn(){
    while (true) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (GameInfo.field[y][x] == 0) {
            food_x = x;
            food_y = y;
            GameInfo.field[y][x] = 2;
            break;
        }
    }
}


GameInfo_t SnakeData::updateCurrentState(){
    return GameInfo;
}

int SnakeData::start(UserAction_t action){
    double minInterval = 0.001; // Минимальное время между движениями
    double maxInterval = 0.01;  // Максимальное время между движениями
    if(action == Start){
        reset_data();
        GameInfo.pause = OFF;
        
        last_time = clock();
        interval = maxInterval - (GameInfo.speed - 1.0) * (maxInterval - minInterval) / 9.0;
        return 1;
    }
    return 0;
}

void SnakeData::game_over(){
    delete_field();
    //update_high_score(GameInfo.high_score); 
}


int SnakeData::field_init() {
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

int SnakeData::nextField_init(){
    try {
        GameInfo.next = new int*[4];
        for (int i = 0; i < 4; i++) {
            GameInfo.next[i] = new int[4](); // Инициализация нулями
        }
        return 0;
    } catch (...) {
        // Освобождаем память при исключении
        if (GameInfo.next) {
            for (int i = 0; i < 4 && GameInfo.field[i]; i++) {
                delete[] GameInfo.field[i];
            }
            delete[] GameInfo.field;
            GameInfo.field = nullptr;
        }
        return 1;
    }
}

void SnakeData::reset_data(){
    GameInfo.score = 0;
    //write_high_score();
    GameInfo.level = 1;
    GameInfo.speed = 1;
    GameInfo.pause = ON;
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            GameInfo.field[i][j] = OFF;
        }
    }
    snake = {
        {5, 10},  // Голова
        {4, 10},  // Тело
        {3, 10},
        {2, 10}   // Хвост
    };
    // Начальное направление
    dir = Direction::RIGHT;
}

void SnakeData::delete_field(){
    for (int i = 0; i < HEIGHT; i++) {
        delete GameInfo.field[i]; // Освобождаем память для каждой строки
    }
    delete GameInfo.field; // Освобождаем основной массив
}

}