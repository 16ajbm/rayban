#include <boost/test/unit_test.hpp>

#include "tuple.h"

BOOST_AUTO_TEST_SUITE(TupleTests)

BOOST_AUTO_TEST_CASE(PointTestCase) {
    float x = 1.0f;
    float y = 2.0f;
    float z = 3.0f;
    float w = 1.0f;

    // Make a tuple w/ w = 1.0
    auto point = Tuple<float>(x, y, z, w);

    BOOST_CHECK_EQUAL(point.x, x);
    BOOST_CHECK_EQUAL(point.y, y);
    BOOST_CHECK_EQUAL(point.z, z);
    BOOST_CHECK_EQUAL(point.w, w);
    BOOST_CHECK_EQUAL(point.is_point(), true);
    BOOST_CHECK_EQUAL(point.is_vector(), false);
}

BOOST_AUTO_TEST_CASE(VectorTestCase) {
    float x = 1.0f;
    float y = 2.0f;
    float z = 3.0f;
    float w = 0.0f;

    // Make a tuple w/ w = 0.0
    auto vector = Tuple<float>(x, y, z, w);

    BOOST_CHECK_EQUAL(vector.x, x);
    BOOST_CHECK_EQUAL(vector.y, y);
    BOOST_CHECK_EQUAL(vector.z, z);
    BOOST_CHECK_EQUAL(vector.w, w);
    BOOST_CHECK_EQUAL(vector.is_point(), false);
    BOOST_CHECK_EQUAL(vector.is_vector(), true);
}

BOOST_AUTO_TEST_CASE(PointConstructorTestCase) {
    float x = 1.0f;
    float y = 2.0f;
    float z = 3.0f;

    // Create a point using the constructor
    auto point = Tuple<float>::Point(x, y, z);

    BOOST_CHECK_EQUAL(point, Tuple<float>(x, y, z, 1.0f));
}

BOOST_AUTO_TEST_CASE(VectorConstructorTestCase) {
    float x = 1.0f;
    float y = 2.0f;
    float z = 3.0f;

    // Create a vector using the constructor
    auto vector = Tuple<float>::Vector(x, y, z);

    BOOST_CHECK_EQUAL(vector, Tuple<float>(x, y, z, 0.0f));
}

BOOST_AUTO_TEST_CASE(TupleAdditionCase) {
    Tuple a1 = Tuple<float>(3.0f, -2.0f, 5.0f, 1.0f);
    Tuple a2 = Tuple<float>(-2.0f, 3.0f, 1.0f, 0.0f);

    BOOST_CHECK_EQUAL(a1 + a2, Tuple<float>(1.0f, 1.0f, 6.0f, 1.0f));
}

BOOST_AUTO_TEST_CASE(TupleSubtractionCase) {
    Tuple p1 = Tuple<float>::Point(3.0f, 2.0f, 1.0f);
    Tuple p2 = Tuple<float>::Point(5.0f, 6.0f, 7.0f);

    BOOST_CHECK_EQUAL(p1 - p2, Tuple<float>::Vector(-2.0f, -4.0f, -6.0f));
}

BOOST_AUTO_TEST_CASE(PointSubtractVectorCase) {
    Tuple p = Tuple<float>::Point(3.0f, 2.0f, 1.0f);
    Tuple v = Tuple<float>::Vector(5.0f, 6.0f, 7.0f);

    BOOST_CHECK_EQUAL(p - v, Tuple<float>::Point(-2.0f, -4.0f, -6.0f));
}

BOOST_AUTO_TEST_CASE(VectorSubtractVectorCase) {
    Tuple v1 = Tuple<float>::Vector(3.0f, 2.0f, 1.0f);
    Tuple v2 = Tuple<float>::Vector(5.0f, 6.0f, 7.0f);

    BOOST_CHECK_EQUAL(v1 - v2, Tuple<float>::Vector(-2.0f, -4.0f, -6.0f));
}

BOOST_AUTO_TEST_CASE(ZeroSubtractVectorCase) {
    Tuple zero = Tuple<float>::Vector(0.0f, 0.0f, 0.0f);
    Tuple v = Tuple<float>::Vector(1.0f, -2.0f, 3.0f);

    BOOST_CHECK_EQUAL(zero - v, Tuple<float>::Vector(-1.0f, 2.0f, -3.0f));
}

BOOST_AUTO_TEST_CASE(NegateTupleCase) {
    Tuple a = Tuple<float>(1.0f, -2.0f, 3.0f, -4.0f);

    BOOST_CHECK_EQUAL(-a, Tuple<float>(-1.0f, 2.0f, -3.0f, 4.0f));
}

BOOST_AUTO_TEST_CASE(ScalarMultiplierCase) {
    Tuple a = Tuple<float>(1.0f, -2.0f, 3.0f, -4.0f);
    float scalar = 3.5f;

    BOOST_CHECK_EQUAL(a * scalar, Tuple<float>(3.5f, -7.0f, 10.5f, -14.0f));
}

BOOST_AUTO_TEST_CASE(FractionalScalarMultiplierCase) {
    Tuple a = Tuple<float>(1.0f, -2.0f, 3.0f, -4.0f);
    float scalar = 0.5f;

    BOOST_CHECK_EQUAL(a * scalar, Tuple<float>(0.5f, -1.0f, 1.5f, -2.0f));
}

BOOST_AUTO_TEST_CASE(ScalarDivisionCase) {
    Tuple a = Tuple<float>(1.0f, -2.0f, 3.0f, -4.0f);
    float scalar = 2.0f;

    BOOST_CHECK_EQUAL(a / scalar, Tuple<float>(0.5f, -1.0f, 1.5f, -2.0f));
}

BOOST_AUTO_TEST_CASE(ZeroScalarDivisionCase) {
    Tuple a = Tuple<float>(1.0f, -2.0f, 3.0f, -4.0f);
    float scalar = 0.0f;

    BOOST_CHECK_THROW(a / scalar, std::runtime_error);
}

BOOST_AUTO_TEST_CASE(MagnitudeUnitXVectorCase) {
    Tuple v = Tuple<float>::Vector(1.0f, 0.0f, 0.0f);

    BOOST_CHECK_EQUAL(v.magnitude(), 1.0f);
}

BOOST_AUTO_TEST_CASE(MagnitudeUnitYVectorCase) {
    Tuple v = Tuple<float>::Vector(0.0f, 1.0f, 0.0f);

    BOOST_CHECK_EQUAL(v.magnitude(), 1.0f);
}

BOOST_AUTO_TEST_CASE(MagnitudeUnitZVectorCase) {
    Tuple v = Tuple<float>::Vector(0.0f, 0.0f, 1.0f);

    BOOST_CHECK_EQUAL(v.magnitude(), 1.0f);
}

BOOST_AUTO_TEST_CASE(MagnitudeVectorCase) {
    Tuple v = Tuple<float>::Vector(1.0f, 2.0f, 3.0f);

    BOOST_CHECK_EQUAL(v.magnitude(), sqrt(14.0f));
}

BOOST_AUTO_TEST_CASE(MagnitudeNegativeVectorCase) {
    Tuple v = Tuple<float>::Vector(-1.0f, -2.0f, -3.0f);

    BOOST_CHECK_EQUAL(v.magnitude(), sqrt(14.0f));
}

BOOST_AUTO_TEST_CASE(NormalizeXVectorCase) {
    Tuple v = Tuple<float>::Vector(4.0f, 0.0f, 0.0f);

    Tuple normalized = v.normalize();

    BOOST_CHECK_EQUAL(normalized, Tuple<float>::Vector(1.0f, 0.0f, 0.0f));
}

BOOST_AUTO_TEST_CASE(NormalizeVectorCase) {
    Tuple v = Tuple<float>::Vector(1.0f, 2.0f, 3.0f);
    Tuple normalized = v.normalize();

    // Book specifies approximate
    BOOST_CHECK(is_equal(normalized.x, 1.0f / sqrt(14.0f)));
    BOOST_CHECK(is_equal(normalized.y, 2.0f / sqrt(14.0f)));
    BOOST_CHECK(is_equal(normalized.z, 3.0f / sqrt(14.0f)));
    BOOST_CHECK(is_equal(normalized.w, 0.0f));
}

BOOST_AUTO_TEST_CASE(MagnitudeOfNormalizedVectorCase) {
    Tuple v = Tuple<float>::Vector(1.0f, 2.0f, 3.0f);
    Tuple normalized = v.normalize();

    BOOST_CHECK(is_equal(normalized.magnitude(), 1.0f));
}

BOOST_AUTO_TEST_CASE(DotProductCase) {
    Tuple a = Tuple<float>::Vector(1.0f, 2.0f, 3.0f);
    Tuple b = Tuple<float>::Vector(2.0f, 3.0f, 4.0f);

    BOOST_CHECK_EQUAL(a.dot(b), 20.0f);
}

BOOST_AUTO_TEST_CASE(CrossProductCase) {
    Tuple a = Tuple<float>::Vector(1.0f, 2.0f, 3.0f);
    Tuple b = Tuple<float>::Vector(2.0f, 3.0f, 4.0f);

    BOOST_CHECK_EQUAL(a.cross(b), Tuple<float>::Vector(-1.0f, 2.0f, -1.0f));
    BOOST_CHECK_EQUAL(b.cross(a), Tuple<float>::Vector(1.0f, -2.0f, 1.0f));
}

BOOST_AUTO_TEST_CASE(ColourTupleCase) {
    Tuple c = Tuple<float>::Colour(-0.5f, 0.4f, 1.7f);

    BOOST_CHECK_EQUAL(c.red, -0.5f);
    BOOST_CHECK_EQUAL(c.green, 0.4f);
    BOOST_CHECK_EQUAL(c.blue, 1.7f);
}

BOOST_AUTO_TEST_CASE(ColourAdditionCase) {
    Tuple c1 = Tuple<float>::Colour(0.9f, 0.6f, 0.75f);
    Tuple c2 = Tuple<float>::Colour(0.7f, 0.1f, 0.25f);

    BOOST_CHECK_EQUAL(c1 + c2, Tuple<float>::Colour(1.6f, 0.7f, 1.0f));
}

BOOST_AUTO_TEST_CASE(ColourSubtractionCase) {
    Tuple c1 = Tuple<float>::Colour(0.9f, 0.6f, 0.75f);
    Tuple c2 = Tuple<float>::Colour(0.7f, 0.1f, 0.25f);

    BOOST_CHECK_EQUAL(c1 - c2, Tuple<float>::Colour(0.2f, 0.5f, 0.5f));
}

BOOST_AUTO_TEST_CASE(ColourScalarMultiplicationCase) {
    Tuple c = Tuple<float>::Colour(0.2f, 0.3f, 0.4f);
    float scalar = 2.0f;

    BOOST_CHECK_EQUAL(c * scalar, Tuple<float>::Colour(0.4f, 0.6f, 0.8f));
}

BOOST_AUTO_TEST_CASE(ColourMultiplicationCase) {
    Tuple c1 = Tuple<float>::Colour(1.0f, 0.2f, 0.4f);
    Tuple c2 = Tuple<float>::Colour(0.9f, 1.0f, 0.1f);

    BOOST_CHECK_EQUAL(c1.hadamard(c2), Tuple<float>::Colour(0.9f, 0.2f, 0.04f));
}

BOOST_AUTO_TEST_SUITE_END()