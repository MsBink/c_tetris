CC = gcc
CFLAGS = -g -Wall -Werror -Wextra -std=c11 -I ./inc
OBJECTS = $(OBJDIR)/cli.o $(OBJDIR)/backend.o
OBJDIR = ./out
BUILDDIR = ./build
DIVDIR = ./div
LIBS = -lncurses -lsubunit -lcheck
GCOV = -fprofile-arcs -ftest-coverage

install: $(OBJECTS) | $(BUILDDIR) 
	$(CC) $(CFLAGS) $(OBJECTS) -o $(BUILDDIR)/tetris -lncurses

uninstall:
	rm -rf build

dvi: | $(DIVDIR)
	doxygen

dist: dvi install
	tar -c -f tetris.tar build/* ./div

test: clean $(OBJDIR)/backend.o
	$(CC) $(CFLAGS) $(OBJDIR)/backend.o tests/test.c -o tests/s21_test $(LIBS)
	valgrind --tool=memcheck --leak-check=yes --log-file=test_valgrind.txt ./tests/s21_test 
 
gcov_report: ./brick_game/tetris/backend.c clean
	$(CC) $(CFLAGS) tests/test.c $< -o test2 $(LIBS) $(GCOV)
	./test2
	lcov -o test.info -c -d .
	lcov -r test.info "*test.c" -o fin_cov.info
	genhtml -o gcov_report fin_cov.info

$(OBJDIR)/cli.o: ./gui/cli/cli.c ./inc/cli.h 
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/backend.o: ./brick_game/tetris/backend.c ./inc/backend.h
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/%.o: ./inc/defs.h

$(OBJECTS): | $(OBJDIR)

$(DIVDIR):
	mkdir $@

$(OBJDIR):
	mkdir $@

$(BUILDDIR):
	mkdir $@

clean: uninstall
	rm -rf *.o *.txt $(OBJDIR) *.info *.gcno *.gcda gcov_report test2 ./tests/s21_test ./div *.tar

clang:
	clang-format --style=google -n gui/cli/cli.c brick_game/tetris/backend.c inc/*.h 