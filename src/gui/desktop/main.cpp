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
            setFixedSize(800, 900);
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
                speed = 500; // Начальная скорость для тетриса
            } else {
                snake = std::make_unique<s21::SnakeData>();
                speed = 200; // Начальная скорость для змейки
            }
            lastMoveTime = QDateTime::currentMSecsSinceEpoch();
            gameTimer->start(16); // Частота проверки движения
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
                processInput(NONE, false); // Автоматическое движение
                lastMoveTime = currentTime;
            }
        }
    
        void processInput(UserAction_t action, bool hold) {
            if (gameType == Tetris) {
                userInput(action, hold);
                GameInfo_t state = updateCurrentState();
                if (state.speed != speed) {
                    speed = state.speed;
                }
            } else if (snake) {
                snake->userInput(static_cast<s21::UserAction_t>(action), hold);
                auto state = snake->updateCurrentState();
                speed = 200 - (state.level * 10); // Уменьшаем интервал с уровнем
            }
            update();
        }
    
        void drawTetris(QPainter &painter) {
            GameInfo_t state = updateCurrentState();
            if (!state.field) return;
    
            // Рисуем игровое поле
            int cellSize = 30;
            int fieldX = 50;
            int fieldY = 50;
            
            for (int y = 0; y < HEIGHT; ++y) {
                for (int x = 0; x < WIDTH; ++x) {
                    if (state.field[y][x]) {
                        QColor color = getTetrisColor(state.field[y][x]);
                        painter.fillRect(fieldX + x * cellSize, fieldY + y * cellSize, 
                                       cellSize, cellSize, color);
                        painter.setPen(Qt::black);
                        painter.drawRect(fieldX + x * cellSize, fieldY + y * cellSize, 
                                       cellSize, cellSize);
                    }
                }
            }
    
            // Рисуем следующую фигуру
            if (state.next) {
                painter.setPen(Qt::white);
                painter.drawText(400, 150, "Next:");
                
                for (int y = 0; y < 4; ++y) {
                    for (int x = 0; x < 4; ++x) {
                        if (state.next[y][x]) {
                            painter.fillRect(400 + x * 20, 170 + y * 20, 20, 20, Qt::cyan);
                        }
                    }
                }
            }
        }
    
        void drawSnake(QPainter &painter) {
            auto state = snake->updateCurrentState();
            int cellSize = 30;
            int fieldX = 50;
            int fieldY = 50;
    
            for (int y = 0; y < HEIGHT; ++y) {
                for (int x = 0; x < WIDTH; ++x) {
                    if (state.field[y][x] == 1) { // Стена
                        painter.fillRect(fieldX + x * cellSize, fieldY + y * cellSize, 
                                       cellSize, cellSize, Qt::darkGray);
                    } else if (state.field[y][x] == 2) { // Змейка
                        painter.fillRect(fieldX + x * cellSize, fieldY + y * cellSize, 
                                       cellSize, cellSize, Qt::green);
                    } else if (state.field[y][x] == 3) { // Еда
                        painter.fillRect(fieldX + x * cellSize, fieldY + y * cellSize, 
                                       cellSize, cellSize, Qt::red);
                    }
                }
            }
        }
    
        void drawGameInfo(QPainter &painter) {
            painter.setPen(Qt::white);
            painter.setFont(QFont("Arial", 14));
    
            if (gameType == Tetris) {
                GameInfo_t state = updateCurrentState();
                
                painter.drawText(400, 50, "Tetris");
                painter.drawText(400, 80, QString("Score: %1").arg(state.score));
                painter.drawText(400, 110, QString("High Score: %1").arg(state.high_score));
                painter.drawText(400, 140, QString("Level: %1").arg(state.level));
                painter.drawText(400, 170, QString("Speed: %1").arg(state.speed));
                
                if (state.pause) {
                    painter.setFont(QFont("Arial", 24, QFont::Bold));
                    painter.drawText(250, 400, "PAUSED");
                }
            } else if (snake) {
                auto state = snake->updateCurrentState();
                
                painter.drawText(400, 50, "Snake");
                painter.drawText(400, 80, QString("Score: %1").arg(state.score));
                painter.drawText(400, 110, QString("Level: %1").arg(state.level));
                painter.drawText(400, 140, QString("Speed: %1").arg(200 - speed));
                
                if (state.pause) {
                    painter.setFont(QFont("Arial", 24, QFont::Bold));
                    painter.drawText(250, 400, "PAUSED");
                }
                
                // if (state.game_over) {
                //     painter.setFont(QFont("Arial", 24, QFont::Bold));
                //     painter.drawText(250, 450, "GAME OVER");
                // }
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
            setWindowTitle("Brick Games");
            
            gameWidget = new GameWidget();
            setCentralWidget(gameWidget);
            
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