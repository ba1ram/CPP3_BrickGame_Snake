# Настройки компиляторов
CC := gcc
CXX := g++
CFLAGS := -Wall -Wextra -Werror -std=c11 -D_XOPEN_SOURCE=700
CXXFLAGS := -Wall -Wextra -Werror -std=c++20
LDFLAGS := -lncursesw

# Пути к библиотекам
#TETRIS_PATH := ../../brick_game/tetris/source_code/
SNAKE_PATH := ../../brick_game/snake/  # Укажите правильный путь
INCLUDES := -I$(TETRIS_PATH) -I$(SNAKE_PATH)

# Исходные файлы интерфейса (предполагается, что они на C)
INTERFACE_SRC := main.c entered_key.c \
                Draw_Interface/draw_interface.c Draw_Interface/outer_frame_draw.c \
                Draw_Interface/inner_frame_draw.c Draw_Interface/frame_for_tetris_label_draw.c \
                Draw_Interface/labels_draw.c Draw_Interface/display_game_data.c
INTERFACE_OBJ := $(INTERFACE_SRC:.c=.o)

# Библиотеки
LIBS := -L$(TETRIS_PATH) -ltetris -L$(SNAKE_PATH) -lsnake

# Имя выходного файла
TARGET := game_interface

.PHONY: all clean rebuild run

all: $(TARGET)

# Сборка интерфейса (C-код)
%.o: %.c
	$(CXX) $(CXXFLAGS) -x c++ $(INCLUDES) -c $< -o $@

# Линковка (учитываем C++ библиотеку)
$(TARGET): $(INTERFACE_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LIBS) $(LDFLAGS)

clean:
	rm -f $(INTERFACE_OBJ) $(TARGET)

rebuild: clean all

run: rebuild
	./$(TARGET)