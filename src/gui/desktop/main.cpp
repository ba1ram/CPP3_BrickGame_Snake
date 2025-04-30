// #include <QtWidgets/QApplication>
// #include <QtWidgets/QLabel>

// int main(int argc, char *argv[]) {
//     QApplication app(argc, argv);

//     QLabel label("Hello from WSLg + Qt!");
//     label.setWindowTitle("Test Window");
//     label.resize(300, 100);
//     label.show();

//     return app.exec();
// }


#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>
#include <QtGui/QPainter>
#include <QtGui/QKeyEvent>
#include <QtWidgets/QLabel>
#include <QtCore/QTimer>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtCore/QDateTime> 


// Подключаем заголовки игр
extern "C" {
    #include "../../brick_game/tetris/source_code/tetris.h"
}
#include "../../brick_game/snake/snake.h"



class GameWidget : public QWidget {
public:
    enum GameType { Tetris, Snake };

    GameWidget(QWidget *parent = nullptr) : QWidget(parent) {
        setFixedSize(620, 750);
        setFocusPolicy(Qt::StrongFocus);

        gameTimer = new QTimer(this);
        connect(gameTimer, &QTimer::timeout, this, &GameWidget::gameUpdate);

        infoTimer = new QTimer(this);
        connect(infoTimer, &QTimer::timeout, this, QOverload<>::of(&QWidget::update));
        infoTimer->start(16); // ~60 FPS
    }

    void startGame(GameType type) {
        gameType = type;
        if (gameType == Tetris) {
            game_state_init();
            speed = 100;
        } else {
            snake = std::make_unique<s21::SnakeData>();
            speed = 400;
        }
        lastMoveTime = QDateTime::currentMSecsSinceEpoch();
        gameTimer->start(16);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.fillRect(rect(), QColor(30, 30, 30));

        if (gameType == Tetris) {
            drawTetris(painter);
        } else if (snake) {
            drawSnake(painter);
        }
        drawGameInfo(painter);
    }

    void keyPressEvent(QKeyEvent *event) override {
        UserAction_t action = NONE;
        bool hold = false;

        switch (event->key()) {
            case Qt::Key_Left: action = Left; break;
            case Qt::Key_Right: action = Right; break;
            case Qt::Key_Up: action = Up; break;
            case Qt::Key_Down: action = Down; break;
            case Qt::Key_Space: action = Action; break;
            case Qt::Key_P: action = Pause; break;
            case Qt::Key_Q: action = Terminate; break;
            case Qt::Key_Enter:
            case Qt::Key_Return: action = Start; break;
            default: QWidget::keyPressEvent(event); return;
        }

        processInput(action, hold);
    }

private:
    void gameUpdate() {
        qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
        if (currentTime - lastMoveTime >= speed) {
            processInput(NONE, false);
            lastMoveTime = currentTime;
        }
    }

    void processInput(UserAction_t action, bool hold) {
        if (gameType == Tetris) {
            userInput(action, hold);
            GameInfo_t state = updateCurrentState();
            // if (state.speed != speed) {
            //     speed = state.speed;
            // }
        } else if (snake) {
            snake->userInput(static_cast<s21::UserAction_t>(action), hold);
            auto state = snake->updateCurrentState();
            //speed = 200 - (state.level * 10);
        }
        update();
    }

    void drawTetris(QPainter &painter) {
        GameInfo_t state = updateCurrentState();
        if (!state.field) return;

        int cellSize = 30;
        int fieldX = 50;
        int fieldY = 50;

        // Сетчатый фон поля 
        painter.setPen(QColor(60, 60, 60));
        for (int x = 0; x <= WIDTH; ++x)
            painter.drawLine(fieldX + x * cellSize, fieldY, fieldX + x * cellSize, fieldY + HEIGHT * cellSize);
        for (int y = 0; y <= HEIGHT; ++y)
            painter.drawLine(fieldX, fieldY + y * cellSize, fieldX + WIDTH * cellSize, fieldY + y * cellSize);

        // Рисуем блоки
        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                if (state.field[y][x]) {
                    QColor color = getTetrisColor(state.field[y][x]);
                    painter.fillRect(fieldX + x * cellSize, fieldY + y * cellSize, cellSize, cellSize, color);
                    painter.setPen(Qt::black);
                    painter.drawRect(fieldX + x * cellSize, fieldY + y * cellSize, cellSize, cellSize);
                }
            }
        }

        // Следующая фигура
        if (state.next) {
            painter.setPen(Qt::white);
            painter.setFont(QFont("Arial", 14));
            painter.drawText(400, 170, "NEXT:");
            for (int y = 0; y < 4; ++y)
                for (int x = 0; x < 4; ++x)
                    if (state.next[y][x])
                        painter.fillRect(400 + x * 20, 190 + y * 20, 20, 20, Qt::cyan);
        }
    }

    void drawSnake(QPainter &painter) {
        auto state = snake->updateCurrentState();
        int cellSize = 30;
        int fieldX = 50;
        int fieldY = 50;

        // Сетчатый фон поля 
        painter.setPen(QColor(60, 60, 60));
        for (int x = 0; x <= WIDTH; ++x)
            painter.drawLine(fieldX + x * cellSize, fieldY, fieldX + x * cellSize, fieldY + HEIGHT * cellSize);
        for (int y = 0; y <= HEIGHT; ++y)
            painter.drawLine(fieldX, fieldY + y * cellSize, fieldX + WIDTH * cellSize, fieldY + y * cellSize);

        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                if (state.field[y][x] == 1)
                    painter.fillRect(fieldX + x * cellSize, fieldY + y * cellSize, cellSize, cellSize, Qt::darkGray);
                else if (state.field[y][x] == 2)
                    painter.fillRect(fieldX + x * cellSize, fieldY + y * cellSize, cellSize, cellSize, Qt::green);
                else if (state.field[y][x] == 3)
                    painter.fillRect(fieldX + x * cellSize, fieldY + y * cellSize, cellSize, cellSize, Qt::red);
            }
        }
    }

    void drawGameInfo(QPainter &painter) {
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 14));

        if (gameType == Tetris) {
            GameInfo_t state = updateCurrentState();

            // Фон табло
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setBrush(QColor(50, 50, 50, 220));
            painter.setPen(Qt::gray);
            painter.drawRoundedRect(380, 30, 200, 210, 10, 10);
            painter.setPen(Qt::white);

            painter.drawText(400, 50, "Tetris");
            painter.drawText(400, 80, QString("LEVEL: %1").arg(state.level));
            painter.drawText(400, 110, QString("RECORD: %1").arg(state.high_score));
            painter.drawText(400, 140, QString("SCORE: %1").arg(state.score));
            if (state.pause) {
                painter.setFont(QFont("Arial", 24, QFont::Bold));
                painter.drawText(130, 340, "PAUSED");
            }
        } else if (snake) {
            auto state = snake->updateCurrentState();

            // Фон табло
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setBrush(QColor(50, 50, 50, 220));
            painter.setPen(Qt::gray);
            painter.drawRoundedRect(380, 30, 200, 140, 10, 10);
            painter.setPen(Qt::white);

            painter.drawText(400, 50, "Snake");
            painter.drawText(400, 80, QString("LEVEL: %1").arg(state.level));
            painter.drawText(400, 110, QString("RECORD: %1").arg(state.high_score));
            painter.drawText(400, 140, QString("SCORE: %1").arg(state.score));
            if (state.pause) {
                painter.setFont(QFont("Arial", 24, QFont::Bold));
                painter.drawText(130, 340, "PAUSED");
            }
        }
    }

    QColor getTetrisColor(int blockType) {
        switch(blockType) {
            case 1: return Qt::cyan;
            case 2: return Qt::blue;
            case 3: return Qt::magenta;
            case 4: return Qt::yellow;
            case 5: return Qt::green;
            case 6: return Qt::red;
            case 7: return Qt::darkYellow;
            default: return Qt::white;
        }
    }

    GameType gameType;
    QTimer *gameTimer;
    QTimer *infoTimer;
    qint64 lastMoveTime;
    int speed;
    std::unique_ptr<s21::SnakeData> snake;
};

class MainWindow : public QMainWindow {
public:
    MainWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
        setFixedSize(620, 750);
        setWindowTitle("Brick Games");

        gameWidget = new GameWidget();

        auto *panel = new QWidget();
        auto *layout = new QHBoxLayout(panel);

        auto *tetrisBtn = new QPushButton("Tetris");
        auto *snakeBtn = new QPushButton("Snake");

        connect(tetrisBtn, &QPushButton::clicked, [this](){
            gameWidget->startGame(GameWidget::Tetris);
        });

        connect(snakeBtn, &QPushButton::clicked, [this](){
            gameWidget->startGame(GameWidget::Snake);
        });

        layout->addWidget(tetrisBtn);
        layout->addWidget(snakeBtn);

        auto *mainLayout = new QVBoxLayout();
        mainLayout->addWidget(panel);
        mainLayout->addWidget(gameWidget);

        auto *central = new QWidget();
        central->setLayout(mainLayout);
        setCentralWidget(central);
    }

private:
    GameWidget *gameWidget;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}