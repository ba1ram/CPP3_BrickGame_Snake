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
    if (action == Terminate || GameInfo.score >= 196) {
        game_over();
        return;
    }

    if (action == Start) {
        if (start(action)) {
            spawn();  // только один раз при старте
        }
        return;
    }

    if (action == Pause) {
        GameInfo.pause = !GameInfo.pause;
    }

    if (!GameInfo.pause) {
        // Обновляем направление
        if (action == UserAction_t::Up && dir != DOWN) dir = UP;
        else if (action == UserAction_t::Down && dir != UP) dir = DOWN;
        else if (action == UserAction_t::Left && dir != RIGHT) dir = LEFT;
        else if (action == UserAction_t::Right && dir != LEFT) dir = RIGHT;

        if (moving()) {
            game_over();
        } else {
            if (attaching()) {
                spawn();  // спавн еды — только если съели
            }
        }
    }
}


int SnakeData::moving() {
    SnakeSegment head = snake[0];
    SnakeSegment new_head = head;
    
    switch (dir) {
        case UP:    new_head.y--; break;
        case DOWN:  new_head.y++; break;
        case LEFT:  new_head.x--; break;
        case RIGHT: new_head.x++; break;
    }

    // Проверка коллизий
    if (new_head.x < 0 || new_head.x >= WIDTH || 
        new_head.y < 0 || new_head.y >= HEIGHT) {
        return 1;  // Выход за границы
    }

    // Проверка на укус себя (новая голова совпадает с любым сегментом змеи)
    for (const auto& segment : snake) {
        if (segment.x == new_head.x && segment.y == new_head.y) {
            return 1;  // Укусили себя
        }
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
        if (GameInfo.score % 5 == 0 && GameInfo.level < 10) {
            GameInfo.level++;
        }
        return 1;  // Возвращаем 1, чтобы вызвать spawn()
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
    if(action == Start){
        reset_data();
        GameInfo.pause = OFF;
        
        return 1;
    }
    return 0;
}

void SnakeData::game_over(){
    delete_field();
    //update_high_score(GameInfo.high_score); 
    field_init();
    reset_data();
    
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

void SnakeData::delete_field() {
    if (GameInfo.field) {
        for (int i = 0; i < HEIGHT; i++) {
            if (GameInfo.field[i]) {
                delete[] GameInfo.field[i];
                GameInfo.field[i] = nullptr;
            }
        }
        delete[] GameInfo.field;
        GameInfo.field = nullptr;
    }
}

}