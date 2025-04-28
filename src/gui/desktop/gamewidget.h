#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include <QtWidgets/QWidget>
#include <memory>

// Объявления классов игры
extern "C" {
    #include "../../brick_game/tetris/source_code/tetris.h"
}

#include "../../brick_game/snake/snake.h"

class GameWidget : public QWidget {
    Q_OBJECT
public:
    enum GameType { Tetris, Snake };
    
    GameWidget(QWidget *parent = nullptr);
    void startGame(GameType type);
    void stopGame();

protected:
    void paintEvent(QPaintEvent *) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void updateGame();

private:
    // ... остальные члены класса
};

#endif // GAMEWIDGET_H