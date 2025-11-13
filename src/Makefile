STDFLAGS=-std=c11 -Wall -Werror -Wextra
LIBFLAGS=-lncurses
TARGET=Tetris
COMPILER=gcc
UI_CODE=ui
UI_CODE_DIR=./gui/cli/
TETRIS_CODE_DIR=./brick_game/tetris/
TETRIS_CODE=s21_tetris
MAIN_CODE=brick_game
CONF_FILE_DIR=/home/$(USER)
CONF_FILE_NAME=.tetris
VARS=-DCONF_FILE_NAME='"$(CONF_FILE_DIR)/$(CONF_FILE_NAME)"'
INSTALLATION_DIR=/usr/bin/
TEST_FILE_NAME = $(TETRIS_CODE_DIR)s21_tetris_test.c
TEST_LIBS = -lcheck -lpthread -lm
TEST=test
LDFLAGS=$(shell pkg-config --libs check)  -lgcov
OS=$(shell uname)
VERSION=1

ifeq ($(shell uname), Linux)
	TEST_LIBS += -lrt -lsubunit
endif


all: $(MAIN_CODE)

rebuild: clean brick_game

install: $(MAIN_CODE) move_to_path clean

move_to_path:
	sudo cp ./$(TARGET) $(INSTALLATION_DIR).
	bash -c "echo 0 > $(CONF_FILE_DIR)/$(CONF_FILE_NAME)"

uninstall:
	sudo rm -rf $(INSTALLATION_DIR)$(TARGET)
	sudo rm -rf $(CONF_FILE_DIR)/$(CONF_FILE_NAME)

$(MAIN_CODE): tetris.o
	$(COMPILER) $(STDFLAGS) $(TETRIS_CODE).o $(UI_CODE).o $(MAIN_CODE).c $(LIBFLAGS) -o $(TARGET)

tetris.o: cli.o
	$(COMPILER) $(VARS) $(STDFLAGS) -c $(TETRIS_CODE_DIR)$(TETRIS_CODE).c -o $(TETRIS_CODE).o

cli.o:
	$(COMPILER) $(STDFLAGS) -c $(UI_CODE_DIR)$(UI_CODE).c -o $(UI_CODE).o


lib_coverage:
	$(COMPILER) $(CFLAGS) $(VARS) --coverage -c $(TETRIS_CODE_DIR)$(TETRIS_CODE).c -o $(TETRIS_CODE).o

compile_test: lib_coverage
	$(COMPILER) $(CFLAGS) $(TEST_FILE_NAME) $(TETRIS_CODE).o -o $(TEST) $(TEST_LIBS) -L. --coverage

gcov_report:
	lcov -t "$(TEST)" -o $(TEST).info -c -d .
	genhtml -o report $(TEST).info


test: compile_test
	./$(TEST)
	# valgrind --tool=memcheck --leak-check=yes ./$(TEST)

dist: $(MAIN_CODE)
	mkdir ./$(TETRIS_CODE)-$(VERSION)
	cp ./Tetris ./$(TETRIS_CODE)-$(VERSION)
	cp ../README.md ./$(TETRIS_CODE)-$(VERSION)
	tar cfvz $(TETRIS_CODE)-$(VERSION).tgz ./$(TETRIS_CODE)-$(VERSION)

style-test:
	cp ../materials/linters/.clang-format ./
	clang-format -n *.c $(UI_CODE_DIR)*.c $(UI_CODE_DIR)*.h $(TETRIS_CODE_DIR)*.c $(TETRIS_CODE_DIR)*.h
	rm -rf .clang-format

dvi:
	open ../README.md

clean:
	rm -rf *.o $(TARGET) ./report $(TEST)* $(TETRIS_CODE)* $(CONF_FILE_DIR)/$(CONF_FILE_NAME) $(TETRIS_CODE)-$(VERSION).tgz