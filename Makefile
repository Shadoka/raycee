main: main.c
	clang main.c -Wall -std=c23 -o test

test: raymath_test.c
	clang raymath_test.c -o raymath_test -I/opt/homebrew/Cellar/cunit/2.1-3/include -L/opt/homebrew/Cellar/cunit/2.1-3/lib -lcunit