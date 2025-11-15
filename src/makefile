CC=gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -pedantic
LIB_FLAGS = $(shell pkg-config --libs check)
BACK_DIR = brick_game/tetris
BUILD_DIR = build
FRONT_DIR = gui/cli
TESTS_CFILES = tests/test.c

all: tetris.a gcov_report dvi 

tetris.a: 
	mkdir -p $(BUILD_DIR)
	${CC} -c $(CFLAGS) $(BACK_DIR)/*.c
	ar rcs $(BUILD_DIR)/tetris.a  *.o
	mv *.o $(BUILD_DIR)

test: tetris.a
	${CC} -Wall -Werror -Wextra -std=c11 -o test $(TESTS_CFILES) $(BUILD_DIR)/tetris.a $(LIB_FLAGS)
	./test

tetris: tetris.a
	${CC} $(CFLAGS) main.c  gui/cli/frontend.c build/tetris.a -lncurses -o build/tetris
	./build/tetris

gcov_report:
	gcc --coverage tests/test.c brick_game/tetris/backend.c brick_game/tetris/specification.c -o test $(LIB_FLAGS) 
	./test
	lcov -t "test" -o test.info -c -d .
	genhtml -o report test.info
	open report/index.html

install: tetris.a
	gcc -Wall -Wextra -Werror main.c  gui/cli/frontend.c build/tetris.a -lncurses -o build/tetris
	cp $(BUILD_DIR)/tetris ../../tetris

uninstall:
	rm -rf ../../tetris ../../record_score.txt

dvi:
	doxygen
	open doxygen/html/index.html

dist: $(BACK_DIR)/*.c $(FRONT_DIR)/*.c main.c 
	mkdir tetris
	doxygen
	cp -r  brick_game gui main.c main.h makefile doxygen tests FSM.png tetris 
	tar -cf tetris.tar tetris 
	rm -rf tetris
	gzip tetris.tar

clean:
	-rm -rf *.gcda *.gcno *.gcov test.info test build report doxygen tetris.tar.gz

clang:
	cp ../materials/linters/.clang-format .
	clang-format -n -i -style=Google $(BACK_DIR)/*.c $(BACK_DIR)/*.h $(FRONT_DIR)/*.c $(FRONT_DIR)/*.h *.c *.h $(TESTS_CFILES) tests/*.h
	rm .clang-format

rebuild: clean all
