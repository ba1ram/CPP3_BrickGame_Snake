# Компилятор и утилиты
CXX := g++
AR := ar
LCOV := lcov
GENHTML := genhtml

# Флаги компилятора
CXXFLAGS := -std=c++20
COVERAGE_FLAGS := --coverage -fprofile-arcs -ftest-coverage
LDFLAGS := 
TEST_LDFLAGS := $(COVERAGE_FLAGS) -lgtest -pthread
TEST_CXXFLAGS := $(CXXFLAGS) $(COVERAGE_FLAGS)

# Структура проекта
SRC_DIR := .
TEST_DIR := tests
GAME_LOGIC_DIR := GameLogic
GAME_DATA_DIR := GameInfoData

# Исходные файлы библиотеки
SRC := $(wildcard $(SRC_DIR)/*.cpp) \
       $(wildcard $(GAME_LOGIC_DIR)/*.cpp) \
       $(wildcard $(GAME_DATA_DIR)/*.cpp)

# Исходники тестов
TEST_SRC := $(wildcard $(TEST_DIR)/*.cpp)

# Объекты
OBJ := $(SRC:.cpp=.o)
TEST_OBJ := $(TEST_SRC:.cpp=.o)

# Выходные файлы
LIB := libsnake.a
TEST_EXE := test_runner

# Правило по умолчанию
all: $(LIB)

# Сборка статической библиотеки
$(LIB): $(OBJ)
	$(AR) rcs $@ $^

# Сборка тестов
$(TEST_EXE): CXXFLAGS := $(TEST_CXXFLAGS)
$(TEST_EXE): $(LIB) $(TEST_OBJ)
	$(CXX) -o $@ $(TEST_OBJ) -L. -lsnake $(TEST_LDFLAGS)

# Компиляция исходников
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Запуск тестов
test: $(TEST_EXE)
	./$(TEST_EXE)

# Отчёт покрытия
coverage: clean_coverage test
	$(LCOV) --capture --directory . --output-file coverage.info
	$(LCOV) --remove coverage.info '/usr/*' '*/tests/*' -o coverage_filtered.info
	$(GENHTML) -o coverage_report coverage_filtered.info
	@echo "HTML report generated in ./coverage_report/index.html"

# Очистка
clean:
	rm -f $(OBJ) $(TEST_OBJ) $(LIB) $(TEST_EXE)
	rm -f *.gcno *.gcda $(SRC_DIR)/*.gcno $(SRC_DIR)/*.gcda
	rm -f $(GAME_LOGIC_DIR)/*.gcno $(GAME_LOGIC_DIR)/*.gcda
	rm -f $(GAME_DATA_DIR)/*.gcno $(GAME_DATA_DIR)/*.gcda
	rm -rf coverage.info coverage_filtered.info coverage_report
	rm -rf ./tests/*.gcda ./tests/*.gcno

clean_coverage:
	rm -rf coverage.info coverage_filtered.info coverage_report

.PHONY: all clean test coverage clean_coverage
