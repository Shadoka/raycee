main: src/main.c
	clang src/main.c -Wall -std=c23 -o raycee

test: test/raymath_test.c
	clang test/raymath_test.c -o raymath_unit_test -I/opt/homebrew/Cellar/cunit/2.1-3/include -L/opt/homebrew/Cellar/cunit/2.1-3/lib -lcunit