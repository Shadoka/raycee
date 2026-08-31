#include <stdlib.h>
#include <math.h>
#include "../include/raymath.h"

Point* createPoint(double x, double y, double z) {
    Point *p = malloc(TUPLE_SIZE);
    p->x = x;
    p->y = y;
    p->z = z;
    p->w = 1.0;
    return p;
}

Vector* createVector(double x, double y, double z) {
    Vector *v = malloc(TUPLE_SIZE);
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 0.0;
    return v;
}

Color* createColor(double r, double g, double b) {
    Color *c = malloc(TUPLE_SIZE);
    c->x = r;
    c->y = g;
    c->z = b;
    c->w = 0.0;
    return c;
}

Tuple* createTuple(double x, double y, double z, double w) {
    Tuple* t = malloc(TUPLE_SIZE);
    t->x = x;
    t->y = y;
    t->z = z;
    t->w = w;
    return t;
}

Tuple* addTuple(Tuple *t1, Tuple *t2) {
    Tuple *sum = malloc(TUPLE_SIZE);
    sum->x = t1->x + t2->x;
    sum->y = t1->y + t2->y;
    sum->z = t1->z + t2->z;
    sum->w = t1->w + t2->w;
    return sum;
}

Tuple* subtractTuple(Tuple *t1, Tuple *t2) {
    Tuple *sum = malloc(TUPLE_SIZE);
    sum->x = t1->x - t2->x;
    sum->y = t1->y - t2->y;
    sum->z = t1->z - t2->z;
    sum->w = t1->w - t2->w;
    return sum;
}

Tuple* negateTuple(Tuple* t) {
    Tuple* negated = malloc(TUPLE_SIZE);
    negated->x = 0.0 - t->x;
    negated->y = 0.0 - t->y;
    negated->z = 0.0 - t->z;
    negated->w = 0.0 - t->w;
    return negated;
}

Tuple* mulT(Tuple* t, double factor) {
    Tuple* mul = malloc(TUPLE_SIZE);
    mul->x = t->x * factor;
    mul->y = t->y * factor;
    mul->z = t->z * factor;
    mul->w = t->w * factor;
    return mul;
}

Tuple* divT(Tuple* t, double div) {
    Tuple* divT = malloc(TUPLE_SIZE);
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
    Vector* n = malloc(TUPLE_SIZE);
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
    Tuple* result = malloc(TUPLE_SIZE);
    result->x = fabs(t->x);
    result->y = fabs(t->y);
    result->z = fabs(t->z);
    result->w = fabs(t->w);
    return result;
}

Matrix* createMatrix(double* data, short dimension) {
    Matrix* m = malloc(sizeof(MATRIX_SIZE));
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

double Get(Matrix* m, int x, int y) {
    return m->data[calculateFlatIndex(x, y, m->dimension)];
}

Matrix* transpose(Matrix* m) {
    int dimension = m->dimension;
    int dataSize = dimension * dimension;
    double* transposedData = malloc(dataSize * sizeof(double));
    for (int x = 0; x < dimension; x++) {
        for (int y = 0; y < dimension; y++) {
            transposedData[calculateFlatIndex(x, y, dimension)] = m->data[calculateFlatIndex(y, x, dimension)];
        }
    }
    return createMatrix(transposedData, dimension);
}

Matrix* multiplyMatrix(Matrix* m1, Matrix* m2) {
    int dimension = m1->dimension;
    double* multipliedData = (double*) malloc(dimension*dimension*sizeof(double));
    for (int x = 0; x < dimension; x++) {
        for (int y = 0; y < dimension; y++) {
            multipliedData[calculateFlatIndex(x, y, dimension)] = Get(m1, x, 0) * Get(m2, 0, y) + 
                Get(m1, x, 1) * Get(m2, 1, y) +
                Get(m1, x, 2) * Get(m2, 2, y) +
                Get(m1, x, 3) * Get(m2, 3, y);
        }
    }
    return createMatrix(multipliedData, dimension);
}

Tuple* multiplyByTuple(Matrix* m, Tuple* t) {
    double x = m->data[0]*t->x + m->data[1]*t->y + m->data[2]*t->z + m->data[3]*t->w;
    double y = m->data[4]*t->x + m->data[5]*t->y + m->data[6]*t->z + m->data[7]*t->w;
    double z = m->data[8]*t->x + m->data[9]*t->y + m->data[10]*t->z + m->data[11]*t->w;
    double w = m->data[12]*t->x + m->data[13]*t->y + m->data[14]*t->z + m->data[15]*t->w;
    return createTuple(x, y, z, w);
}
