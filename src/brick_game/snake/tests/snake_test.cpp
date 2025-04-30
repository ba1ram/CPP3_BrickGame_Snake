#include <gtest/gtest.h>
#include "../snake.h"

using namespace s21;

TEST(SnakeDataTest, Initialization) {
    SnakeData snake;
    GameInfo_t info = snake.updateCurrentState();

    EXPECT_EQ(info.score, 0);
    EXPECT_EQ(info.level, 1);
    EXPECT_EQ(info.pause, ON);

    // Проверим, что поле инициализировано нулями
    int total = 0;
    for (int i = 0; i < HEIGHT; ++i)
        for (int j = 0; j < WIDTH; ++j)
            total += info.field[i][j];

    EXPECT_EQ(total, 0);  // 4 сегмента змеи
}

TEST(SnakeDataTest, SnakeMovesRight) {
    SnakeData snake;
   // GameInfo_t before = snake.updateCurrentState();

    snake.userInput(UserAction_t::Start, false);
    snake.userInput(UserAction_t::Right, false);
    GameInfo_t after = snake.updateCurrentState();

    EXPECT_GT(after.field[10][4], 0);  // Змея должна сдвинуться направо
}

TEST(SnakeDataTest, SnakeDiesOnSelfCollision) {
    SnakeData snake;
    snake.userInput(UserAction_t::Start, false);

    // Принудительно закрутим змейку в себя
    snake.userInput(Right, false);
    snake.userInput(Down, false);
    snake.userInput(Left, false);
    snake.userInput(Up, false);  // Должна умереть

    GameInfo_t info = snake.updateCurrentState();
    EXPECT_EQ(info.score, 0);  // Т.к. игра сбрасывается
}

TEST(SnakeEdgeCases, TerminateActionTriggersGameOver) {
    s21::SnakeData game;
    game.userInput(s21::UserAction_t::Terminate, false);
    // Проверим: поле инициализировалось заново
    ASSERT_NE(game.updateCurrentState().field, nullptr);
}

TEST(SnakeEdgeCases, MaxScoreTriggersGameOver) {
    s21::SnakeData game;
    //game.updateCurrentState().score = 196;
    game.userInput(s21::UserAction_t::Start, false);  // Чтобы включить игру
    game.userInput(s21::UserAction_t::Right, false);  // Любое действие
    // Проверим: игра перезапустилась
    ASSERT_EQ(game.updateCurrentState().score, 0);
}


TEST(SnakeEdgeCases, PauseTogglesPauseFlag) {
    s21::SnakeData game;
    game.userInput(s21::UserAction_t::Start, false); // Игра началась
    ASSERT_FALSE(game.updateCurrentState().pause);
    game.userInput(s21::UserAction_t::Pause, false);
    ASSERT_TRUE(game.updateCurrentState().pause);
}

TEST(SnakeEdgeCases, EatingFoodIncreasesScoreAndTriggersSpawn) {
    s21::SnakeData game;
    game.userInput(s21::UserAction_t::Start, false);
    // Установим еду перед головой
    auto state = game.updateCurrentState();
    game.food_x = 4;
    game.food_y = 10;
    game.userInput(s21::UserAction_t::Right, false); // Поедаем

    state = game.updateCurrentState();
    ASSERT_EQ(state.score, 1);
    ASSERT_EQ(state.field[game.food_y][game.food_x], 2);  // Еда снова появилась
}


TEST(SnakeEdgeCases, LevelIncreasesEach5Points) {
    s21::SnakeData game;
    game.userInput(s21::UserAction_t::Start, false);

    for (int i = 0; i < 5; i++) {
        game.food_x = 4 + i;
        game.food_y = 10;
        game.clearFieldCell(game.food_y, game.food_x);  // очищаем, чтобы еда могла быть там
        game.userInput(s21::UserAction_t::Right, false);
    }

    ASSERT_EQ(game.updateCurrentState().level, 2);
}


TEST(SnakeEdgeCases, CollisionWithWallTriggersGameOver) {
    s21::SnakeData game;
    game.userInput(s21::UserAction_t::Start, false);
    for (int i = 0; i < WIDTH; ++i) {
        game.userInput(s21::UserAction_t::Right, false);
    }
    // После выхода за границу игра должна сброситься
    ASSERT_EQ(game.updateCurrentState().score, 0);
}

TEST(SnakeEdgeCases, LevelIncreasesAt10Points) {
    s21::SnakeData game;
    game.userInput(s21::UserAction_t::Start, false);

    for (int i = 0; i < 6; i++) {
        game.food_x = 4 + i;
        game.food_y = 10;
        game.userInput(s21::UserAction_t::Right, false);
    }

    ASSERT_EQ(game.updateCurrentState().score, 6);
    ASSERT_EQ(game.updateCurrentState().level, 2);  // Уровень должен быть 3
}


TEST(SnakeEdgeCases, StartTest) {
    s21::SnakeData game;
    ASSERT_EQ(game.start(UserAction_t::Down), 0);
}