CXX = g++
QT6_INC = /usr/include/x86_64-linux-gnu/qt6
QT6_LIB = /usr/lib/x86_64-linux-gnu
CXXFLAGS = -std=c++20 -I$(QT6_INC) -fPIC \
           -I$(QT6_INC)/QtWidgets -I$(QT6_INC)/QtCore -I$(QT6_INC)/QtGui \
           -I../../brick_game/tetris/source_code -I../../brick_game/snake
LDFLAGS = -L$(QT6_LIB) -lQt6Widgets -lQt6Core -lQt6Gui \
          -L../../brick_game/tetris/source_code -ltetris \
          -L../../brick_game/snake -lsnake

TARGET = brick_games_qt
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean