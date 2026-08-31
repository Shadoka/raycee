#include <stdio.h>
#include <stdlib.h>
#include "raymath.c"

int main() {
    Tuple* p = createPoint(1.0, 1.0, 1.0);
    Tuple* p2 = createPoint(1.0, 1.0, 1.0);
    Tuple* sum = addTuple(p, p2);
    printf("x: %.1f, y: %.1f, z: %.1f\n", sum->x, sum->y, sum->z);
    printf("equals? %d\n", equalsTuple(p, p2));
    free(p);
    free(p2);
    free(sum);
    return 0;
}