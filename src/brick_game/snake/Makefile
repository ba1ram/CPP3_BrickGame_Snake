# Компилятор и флаги
CXX := g++
CXXFLAGS := #-Wall -Wextra -Werror -std=c++20
AR := ar
ARFLAGS := rcs

# Исходные файлы
SRC_DIR := .
SRC := $(wildcard $(SRC_DIR)/*.cpp) \
       $(wildcard GameInfoData/*.cpp) \
       $(wildcard GameLogic/*.cpp)

# Объектные файлы
OBJ := $(SRC:.cpp=.o)

# Имя библиотеки
LIB_NAME := libsnake.a

# Правила сборки
all: $(LIB_NAME)

$(LIB_NAME): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(LIB_NAME)

.PHONY: all clean