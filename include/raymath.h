#ifndef RAYMATH_GUARD

typedef struct
{
    double x;
    double y;
    double z;
    double w;
} Tuple;

typedef Tuple Point;
typedef Tuple Vector;
typedef Tuple Color;

typedef struct
{
    double* data;
    short dimension;
} Matrix;

#define TUPLE_SIZE sizeof(Tuple)
#define MATRIX_SIZE sizeof(Matrix)
#define EPSILON 0.00001

// tuples
Point* createPoint(double x, double y, double z);
Vector* createVector(double x, double y, double z);
Color* createColor(double r, double g, double b);
Tuple* addTuple(Tuple *t1, Tuple *t2);
Tuple* subtractTuple(Tuple *t1, Tuple *t2);
int equalsTuple(Tuple *t1, Tuple *t2);
Tuple* negateTuple(Tuple* t);
Tuple* mulT(Tuple* t, double factor);
Tuple* divT(Tuple* t, double div);
double magnitude(Vector* v);
Vector* normalize(Vector* v);
double dot(Vector* v, Vector* other);
Vector* cross(Vector* v, Vector* other);
Color* blend(Color* c, Color* other);
Vector* reflect(Vector* v, Vector* n);
Tuple* absT(Tuple* t);

// matrix
Matrix* createMatrix(double* data, short dimension);
void deleteMatrix(Matrix* m);
double getM(Matrix* m, int x, int y);
int equalsMatrix(Matrix* m1, Matrix* m2);
int calculateFlatIndex(int x, int y, int dimension);
Matrix* transpose(Matrix* m);
Matrix* multiplyMatrix(Matrix* m1, Matrix* m2);
Tuple* multiplyByTuple(Matrix* m, Tuple* t);

#endif