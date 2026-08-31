#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>
#include "../src/raymath.c"

void test_addTuple(void)
{
    Point* t1 = createPoint(1.0, 1.0, 1.0);
    Point* t2 = createPoint(2.0, 2.0, 2.0);
    Tuple* sum = addTuple(t1, t2);
    CU_ASSERT(sum->x == 3.0);
    CU_ASSERT(sum->y == 3.0);
    CU_ASSERT(sum->z == 3.0);
    CU_ASSERT(sum->w == 2.0);
    free(t1);
    free(t2);
    free(sum);
}

void test_subtractTuple()
{
    Point* t1 = createPoint(1.0, 1.0, 1.0);
    Point* t2 = createPoint(2.0, 2.0, 2.0);
    Tuple* difference = subtractTuple(t1, t2);
    CU_ASSERT(difference->x == -1.0);
    CU_ASSERT(difference->y == -1.0);
    CU_ASSERT(difference->z == -1.0);
    CU_ASSERT(difference->w == 0.0);
    free(t1);
    free(t2);
    free(difference);
}

void test_equalsTuple_true()
{
    Point* t1 = createPoint(1.0, 1.0, 1.0);
    Point* t2 = createPoint(1.0, 1.0, 1.0);
    CU_ASSERT(equalsTuple(t1, t2) == 1);
    free(t1);
    free(t2);
}

void test_equalsTuple_false()
{
    Point* t1 = createPoint(1.0, 1.0, 1.0);
    Point* t2 = createPoint(1.1, 1.0, 1.0);
    CU_ASSERT(equalsTuple(t1, t2) == 0);
    free(t1);
    free(t2);
}

void test_negateTuple()
{
    Point* t1 = createPoint(1.0, 1.0, 1.0);
    Tuple* negated = negateTuple(t1);
    CU_ASSERT(negated->x == -1.0);
    CU_ASSERT(negated->y == -1.0);
    CU_ASSERT(negated->z == -1.0);
    CU_ASSERT(negated->w == -1.0);
    free(negated);
    free(t1);
}

void test_mulT()
{
    Point* t = createPoint(2.0, 2.0, 2.0);
    Tuple* mul = mulT(t, 5.0);
    CU_ASSERT(mul->x == 10.0);
    CU_ASSERT(mul->y == 10.0);
    CU_ASSERT(mul->z == 10.0);
    CU_ASSERT(mul->w == 5.0);
    free(mul);
    free(t);
}

void test_divT()
{
    Point* t = createPoint(10.0, 10.0, 10.0);
    Tuple* divided = divT(t, 5.0);
    CU_ASSERT(divided->x == 2.0);
    CU_ASSERT(divided->y == 2.0);
    CU_ASSERT(divided->z == 2.0);
    CU_ASSERT(divided->w == 0.2);
    free(divided);
    free(t);
}

void test_magnitude1()
{
    Vector* v = createVector(1.0, 0.0, 0.0);
    CU_ASSERT(doubleEquals(magnitude(v), 1.0) == 1);
    free(v);
}

void test_magnitude2()
{
    Vector* v = createVector(0.0, 1.0, 0.0);
    CU_ASSERT(doubleEquals(magnitude(v), 1.0) == 1);
    free(v);
}

void test_magnitude3()
{
    Vector* v = createVector(0.0, 0.0, 1.0);
    CU_ASSERT(doubleEquals(magnitude(v), 1.0) == 1);
    free(v);
}

void test_magnitude4()
{
    Vector* v = createVector(1.0, 2.0, 3.0);
    CU_ASSERT(doubleEquals(magnitude(v), sqrt(14.0)) == 1);
    free(v);
}

void test_normalize1()
{
    Vector* v = createVector(4.0, 0.0, 0.0);
    Vector* expected = createVector(1.0, 0.0, 0.0);
    Vector* actual = normalize(v);
    CU_ASSERT(equalsTuple(actual, expected) == 1);
    free(v);
    free(expected);
    free(actual);
}

void test_normalize2()
{
    Vector* v = createVector(1.0, 2.0, 3.0);
    Vector* expected = createVector(0.26726, 0.53452, 0.80178);
    Vector* actual = normalize(v);
    CU_ASSERT(equalsTuple(actual, expected) == 1);
    free(v);
    free(expected);
    free(actual);
}

void test_normalize3()
{
    Vector* v = createVector(1.0, 2.0, 3.0);
    Vector* normal = normalize(v);
    CU_ASSERT(doubleEquals(magnitude(normal), 1.0));
    free(v);
    free(normal);
}

void test_dot()
{
    Vector* v1 = createVector(1.0, 2.0, 3.0);
    Vector* v2 = createVector(2.0, 3.0, 4.0);
    CU_ASSERT(doubleEquals(dot(v1, v2), 20.0));
    free(v1);
    free(v2);
}

void test_cross()
{
    Vector* v1 = createVector(1.0, 2.0, 3.0);
    Vector* v2 = createVector(2.0, 3.0, 4.0);
    Vector* expected = createVector(-1.0, 2.0, -1.0);
    Vector* expectedReverse = createVector(1.0, -2.0, 1.0);
    Vector* actual = cross(v1, v2);
    Vector* actualReverse = cross(v2, v1);
    CU_ASSERT(equalsTuple(actual, expected) == 1);
    CU_ASSERT(equalsTuple(actualReverse, expectedReverse) == 1);
    free(v1);
    free(v2);
    free(expected);
    free(expectedReverse);
    free(actual);
    free(actualReverse);
}

void test_blend()
{
    Color* c1 = createColor(1.0, 1.0, 1.0);
    Color* c2 = createColor(2.0, 2.0, 2.0);
    Color* expected = createColor(2.0, 2.0, 2.0);
    Color* actual = blend(c1, c2);
    CU_ASSERT(equalsTuple(actual, expected));
    free(c1);
    free(c2);
    free(expected);
    free(actual);
}

void test_reflect_45d()
{
    Vector* v1 = createVector(1.0, -1.0, 0.0);
    Vector* v2 = createVector(0.0, 1.0, 0.0);
    Vector* expected = createVector(1.0, 1.0, 0.0);
    Vector* actual = reflect(v1, v2);
    CU_ASSERT(equalsTuple(actual, expected));
    free(v1);
    free(v2);
    free(expected);
    free(actual);
}

void test_reflect_slanted()
{
    Vector* v1 = createVector(0.0, -1.0, 0.0);
    Vector* v2 = createVector(sqrt(2.0) / 2.0, sqrt(2.0) / 2.0, 0.0);
    Vector* expected = createVector(1.0, 0.0, 0.0);
    Vector* actual = reflect(v1, v2);
    CU_ASSERT(equalsTuple(actual, expected));
    free(v1);
    free(v2);
    free(expected);
    free(actual);
}

double* create4x4Data() {
    double* data = (double*) malloc(16*sizeof(double));
    double tmpData[] = {1.0, 2.0, 3.0, 4.0,
        5.0, 6.0, 7.0, 8.0,
        9.0, 10.0, 11.0, 12.0,
        13.0, 14.0, 15.0, 16.0};
    memcpy(data, tmpData, 16*sizeof(double));
    return data;
}

void test_createMatrix()
{
    double* data = create4x4Data();
    Matrix* m = createMatrix(data, 4);
    deleteMatrix(m);
}

void test_getM()
{
    double* data = create4x4Data();
    Matrix* m = createMatrix(data, 4);
    double expected = 16.0;
    CU_ASSERT(doubleEquals(getM(m, 3, 3), expected));
    deleteMatrix(m);
}

void test_equalsMatrix1()
{
    double* data = create4x4Data();
    Matrix* m1 = createMatrix(data, 4);
    double* data2 = create4x4Data();
    Matrix* m2 = createMatrix(data2, 4);
    CU_ASSERT(equalsMatrix(m1, m2));
    deleteMatrix(m1);
    deleteMatrix(m2);
}

void test_equalsMatrix2()
{
    double* data = create4x4Data();
    Matrix* m1 = createMatrix(data, 4);
    double* data2 = create4x4Data();
    data2[0] = 4711.0;
    Matrix* m2 = createMatrix(data2, 4);
    CU_ASSERT(!equalsMatrix(m1, m2));
    deleteMatrix(m1);
    deleteMatrix(m2);
}

void test_transpose1()
{
    double* data = create4x4Data();
    Matrix* m1 = createMatrix(data, 4);
    Matrix* m2 = transpose(m1);
    CU_ASSERT(doubleEquals(m1->data[0], m2->data[0]));
    CU_ASSERT(doubleEquals(m1->data[1], m2->data[4]));
    free(m1);
    free(m2);
}

void test_multiplyMatrix()
{
    double* data1 = malloc(16*sizeof(double));
    double tmpData[] = {1.0, 2.0, 3.0, 4.0,
        5.0, 6.0, 7.0, 8.0,
        9.0, 8.0, 7.0, 6.0,
        5.0, 4.0, 3.0, 2.0};
    memcpy(data1, tmpData, 16*sizeof(double));
    Matrix* m1 = createMatrix(data1, 4);

    double* data2 = malloc(16*sizeof(double));
    double tmpData2[] = {-2.0, 1.0, 2.0, 3.0,
        3.0, 2.0, 1.0, -1.0,
        4.0, 3.0, 6.0, 5.0,
        1.0, 2.0, 7.0, 8.0};
    memcpy(data2, tmpData2, 16*sizeof(double));
    Matrix* m2 = createMatrix(data2, 4);

    double* expectedData = malloc(16*sizeof(double));
    double tmpData3[] = {20.0, 22.0, 50.0, 48.0,
        44.0, 54.0, 114.0, 108.0,
        40.0, 58.0, 110.0, 102.0,
        16.0, 26.0, 46.0, 42.0};
    memcpy(expectedData, tmpData3, 16*sizeof(double));
    Matrix* expected = createMatrix(expectedData, 4);

    Matrix* actual = multiplyMatrix(m1, m2);
    CU_ASSERT(equalsMatrix(actual, expected));
    free(actual);
    free(expected);
    free(m2);
    free(m1);
}

void test_multiplyByTuple()
{
    double* data1 = malloc(16*sizeof(double));
    double tmpData[] = {1.0, 2.0, 3.0, 4.0,
        2.0, 4.0, 4.0, 2.0,
        8.0, 6.0, 4.0, 1.0,
        0.0, 0.0, 0.0, 1.0};
    memcpy(data1, tmpData, 16*sizeof(double));
    Matrix* m1 = createMatrix(data1, 4);

    Tuple* t = createTuple(1.0, 2.0, 3.0, 1.0);
    Tuple* expected = createTuple(18.0, 24.0, 33.0, 1.0);
    Tuple* actual = multiplyByTuple(m1, t);

    CU_ASSERT(equalsTuple(actual, expected));

    free(m1);
    free(t);
    free(expected);
    free(actual);
}

int main()
{
    CU_initialize_registry();

    CU_pSuite suite = CU_add_suite("Tuple Suite", 0, 0);
    CU_add_test(suite, "Test of addTuple", test_addTuple);
    CU_add_test(suite, "Test of subtractTuple", test_subtractTuple);
    CU_add_test(suite, "Test of equalsTuple", test_equalsTuple_true);
    CU_add_test(suite, "Test of equalsTuple", test_equalsTuple_false);
    CU_add_test(suite, "Test of negateTuple", test_negateTuple);
    CU_add_test(suite, "Test of mulT", test_mulT);
    CU_add_test(suite, "Test of divT", test_divT);
    CU_add_test(suite, "Test of magnitude", test_magnitude1);
    CU_add_test(suite, "Test of magnitude", test_magnitude2);
    CU_add_test(suite, "Test of magnitude", test_magnitude3);
    CU_add_test(suite, "Test of magnitude", test_magnitude4);
    CU_add_test(suite, "Test of normalize", test_normalize1);
    CU_add_test(suite, "Test of normalize", test_normalize2);
    CU_add_test(suite, "Test of normalize", test_normalize3);
    CU_add_test(suite, "Test of dot product", test_dot);
    CU_add_test(suite, "Test of cross product", test_cross);
    CU_add_test(suite, "Test of blend", test_blend);
    CU_add_test(suite, "Test of reflect", test_reflect_45d);
    CU_add_test(suite, "Test of reflect", test_reflect_slanted);

    CU_pSuite matrixSuite = CU_add_suite("Matrix Suite", 0, 0);
    CU_add_test(matrixSuite, "Test of createMatrix", test_createMatrix);
    CU_add_test(matrixSuite, "Test of getM", test_getM);
    CU_add_test(matrixSuite, "Test of equalsMatrix", test_equalsMatrix1);
    CU_add_test(matrixSuite, "Test of equalsMatrix", test_equalsMatrix2);
    CU_add_test(matrixSuite, "Test of transpose", test_transpose1);
    CU_add_test(matrixSuite, "Test of multiplyMatrix", test_multiplyMatrix);
    CU_add_test(matrixSuite, "Test of multiplyByTuple", test_multiplyByTuple);

    CU_basic_run_tests();
    CU_cleanup_registry();
    return 0;
}