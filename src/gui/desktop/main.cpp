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


// Подключаем заголовки игр
extern "C" {
    #include "../../brick_game/tetris/source_code/tetris.h"
}
#include "../../brick_game/snake/snake.h"

class GameWidget : public QWidget {
    public:
        enum GameType { Tetris, Snake };
        
        GameWidget(QWidget *parent = nullptr) : QWidget(parent) {
            setFixedSize(600, 800); // Фиксированный размер окна
            setFocusPolicy(Qt::StrongFocus);
            
            timer = new QTimer(this);
            connect(timer, &QTimer::timeout, this, [this](){
                update(); // Принудительное обновление отрисовки
            });
        }
    
        void startGame(GameType type) {
            gameType = type;
            if (gameType == Tetris) {
                game_state_init();
            } else {
                snake = std::make_unique<s21::SnakeData>();
            }
            timer->start(100); // Обновление каждые 100 мс
        }
    
    protected:
        void paintEvent(QPaintEvent *) override {
            QPainter painter(this);
            painter.fillRect(rect(), Qt::black); // Черный фон
            
            if (gameType == Tetris) {
                drawTetris(painter);
            } else if (snake) {
                drawSnake(painter);
            }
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
    
            if (gameType == Tetris) {
                userInput(action, hold);
            } else if (snake) {
                snake->userInput(static_cast<s21::UserAction_t>(action), hold);
            }
            update(); // Обновляем после каждого нажатия
        }
    
    private:
        void drawTetris(QPainter &painter) {
            GameInfo_t state = updateCurrentState();
            if (!state.field) return;
    
            int cellSize = 30;
            for (int y = 0; y < 20; ++y) {
                for (int x = 0; x < 10; ++x) {
                    if (state.field[y][x]) {
                        painter.fillRect(x * cellSize + 50, y * cellSize + 50, 
                                       cellSize, cellSize, Qt::blue);
                    }
                }
            }
            
            painter.setPen(Qt::white);
            painter.drawText(400, 50, "Score: " + QString::number(state.score));
            painter.drawText(400, 80, "Level: " + QString::number(state.level));
        }
    
        void drawSnake(QPainter &painter) {
            auto state = snake->updateCurrentState();
            int cellSize = 30;
    
            for (int y = 0; y < HEIGHT; ++y) {
                for (int x = 0; x < WIDTH; ++x) {
                    if (state.field[y][x] == 1) { // Стена
                        painter.fillRect(x * cellSize + 50, y * cellSize + 50, 
                                       cellSize, cellSize, Qt::darkGray);
                    } else if (state.field[y][x] == 2) { // Змейка
                        painter.fillRect(x * cellSize + 50, y * cellSize + 50, 
                                       cellSize, cellSize, Qt::green);
                    } else if (state.field[y][x] == 3) { // Еда
                        painter.fillRect(x * cellSize + 50, y * cellSize + 50, 
                                       cellSize, cellSize, Qt::red);
                    }
                }
            }
            
            painter.setPen(Qt::white);
            painter.drawText(400, 50, "Score: " + QString::number(state.score));
        }
    
        GameType gameType;
        QTimer *timer;
        std::unique_ptr<s21::SnakeData> snake;
    };
    
    class MainWindow : public QMainWindow {
    public:
        MainWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
            setWindowTitle("Brick Games");
            
            gameWidget = new GameWidget();
            setCentralWidget(gameWidget);
            
            auto *tetrisBtn = new QPushButton("Tetris");
            auto *snakeBtn = new QPushButton("Snake");
            
            connect(tetrisBtn, &QPushButton::clicked, [this](){
                gameWidget->startGame(GameWidget::Tetris);
            });
            
            connect(snakeBtn, &QPushButton::clicked, [this](){
                gameWidget->startGame(GameWidget::Snake);
            });
            
            auto *panel = new QWidget();
            auto *layout = new QHBoxLayout(panel);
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