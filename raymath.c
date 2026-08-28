#include <stdlib.h>
#include <math.h>
#include "raymath.h"

Point* createPoint(double x, double y, double z) {
    Point *p = (Point *) malloc(TUPLE_SIZE);
    p->x = x;
    p->y = y;
    p->z = z;
    p->w = 1.0;
    return p;
}

Vector* createVector(double x, double y, double z) {
    Vector *v = (Vector *) malloc(TUPLE_SIZE);
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 0.0;
    return v;
}

Color* createColor(double r, double g, double b) {
    Color *c = (Color *) malloc(TUPLE_SIZE);
    c->x = r;
    c->y = g;
    c->z = b;
    c->w = 0.0;
    return c;
}

Tuple* addTuple(Tuple *t1, Tuple *t2) {
    Tuple *sum = (Tuple *) malloc(TUPLE_SIZE);
    sum->x = t1->x + t2->x;
    sum->y = t1->y + t2->y;
    sum->z = t1->z + t2->z;
    sum->w = t1->w + t2->w;
    return sum;
}

Tuple* subtractTuple(Tuple *t1, Tuple *t2) {
    Tuple *sum = (Tuple *) malloc(TUPLE_SIZE);
    sum->x = t1->x - t2->x;
    sum->y = t1->y - t2->y;
    sum->z = t1->z - t2->z;
    sum->w = t1->w - t2->w;
    return sum;
}

Tuple* negateTuple(Tuple* t) {
    Tuple* negated = (Tuple*) malloc(TUPLE_SIZE);
    negated->x = 0.0 - t->x;
    negated->y = 0.0 - t->y;
    negated->z = 0.0 - t->z;
    negated->w = 0.0 - t->w;
    return negated;
}

Tuple* mulT(Tuple* t, double factor) {
    Tuple* mul = (Tuple*) malloc(TUPLE_SIZE);
    mul->x = t->x * factor;
    mul->y = t->y * factor;
    mul->z = t->z * factor;
    mul->w = t->w * factor;
    return mul;
}

Tuple* divT(Tuple* t, double div) {
    Tuple* divT = (Tuple*) malloc(TUPLE_SIZE);
    divT->x = t->x / div;
    divT->y = t->y / div;
    divT->z = t->z / div;
    divT->w = t->w / div;
    return divT;
}

double magnitude(Vector* v) {
    return sqrt(v->x * v->x +
        v->y * v->y +
        v->z * v->z +
        v->w * v->w);
}

Vector* normalize(Vector* v) {
    double mag = magnitude(v);
    Vector* n = (Vector*) malloc(TUPLE_SIZE);
    n->x = v->x / mag;
    n->y = v->y / mag;
    n->z = v->z / mag;
    n->w = v->w / mag;
    return n;
}

double dot(Vector* v, Vector* other) {
    return v->x * other->x +
        v->y * other->y +
        v->z * other->z +
        v->w * other->w;
}

Vector* cross(Vector* v, Vector* other) {
    double x = v->y * other->z - v->z * other->y;
    double y = v->z * other->x - v->x * other->z;
    double z = v->x * other->y - v->y * other->x;
    return createVector(x, y, z);
}

Color* blend(Color* c, Color* other) {
    double r = c->x * other->x;
    double g = c->y * other->y;
    double b = c->z * other->z;
    return createColor(r, g, b);
}

Vector* reflect(Vector* v, Vector* n) {
    double dotProduct = dot(v, n);
    Tuple* t = mulT(mulT(n, 2.0), dotProduct);
    return subtractTuple(v, t);
}

Tuple* absT(Tuple* t) {
    Tuple* result = (Tuple*) malloc(TUPLE_SIZE);
    result->x = fabs(t->x);
    result->y = fabs(t->y);
    result->z = fabs(t->z);
    result->w = fabs(t->w);
    return result;
}

Matrix* createMatrix(double* data, short dimension) {
    Matrix* m = (Matrix*) malloc(sizeof(MATRIX_SIZE));
    m->data = data;
    m->dimension = dimension;
    return m;
}

void deleteMatrix(Matrix* m) {
    free(m->data);
    free(m);
}

double getM(Matrix* m, int x, int y) {
    return m->data[x*m->dimension + y];
}

int doubleEquals(double a, double b) {
    double diff = fabs(a - b);
    return diff < EPSILON;
}

int equalsTuple(Tuple *t1, Tuple *t2) {
    return doubleEquals(t1->x, t2->x)
        && doubleEquals(t1->y, t2->y)
        && doubleEquals(t1->z, t2->z)
        && doubleEquals(t1->w, t2->w);
}

int equalsMatrix(Matrix* m1, Matrix* m2) {
    if (m1->dimension != m2->dimension) {
        return 0;
    }

    int isEquals = 1;
    for (int y = 0; y < m1->dimension; y++) {
        for (int x = 0; x < m1->dimension; x++) {
            isEquals = isEquals && doubleEquals(getM(m1, x, y), getM(m2, x, y));
        }
    }
    return isEquals;
}

inline int calculateFlatIndex(int x, int y, int dimension) {
    return x * dimension + y;
}
