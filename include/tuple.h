#ifndef TUPLE_H
#define TUPLE_H

#include <iostream>

#include "helpers.h"

template <typename T = float>

class Tuple {
   public:
    // Union to allow aliases for the same memory location
    union {
        struct {
            T x, y, z, w;
        };
        struct {
            T red, green, blue;
        };
        struct {
            T r, g, b;
        };
    };

    Tuple(T x, T y, T z, T w) : x(x), y(y), z(z), w(w) {}

    static Tuple Point(T x, T y, T z) { return Tuple(x, y, z, T{1}); }

    static Tuple Vector(float x, float y, float z) {
        return Tuple(x, y, z, T{0});
    }

    static Tuple Colour(float red, float green, float blue) {
        return Tuple(red, green, blue, T{0});
    }

    float magnitude() const { return std::sqrt(x * x + y * y + z * z + w * w); }

    Tuple normalize() const {
        float mag = this->magnitude();

        if (is_equal(mag, 0.0f)) {
            throw std::runtime_error("Cannot normalize a zero vector!");
        }
        return Tuple(x / mag, y / mag, z / mag, w / mag);
    }

    float dot(const Tuple& other) const {
        return x * other.x + y * other.y + z * other.z + w * other.w;
    }

    Tuple cross(const Tuple& other) const {
        return Tuple(y * other.z - other.y * z, z * other.x - other.z * x,
                     x * other.y - other.x * y, 0.0f);
    }

    bool is_point() const { return is_equal(w, 1.0f); }

    bool is_vector() const { return is_equal(w, 0.0f); }

    Tuple hadamard(const Tuple& other) const {
        return Tuple(x * other.x, y * other.y, z * other.z, w * other.w);
    }

    bool operator==(const Tuple& other) const {
        return (is_equal(x, other.x) && is_equal(y, other.y) &&
                is_equal(z, other.z) && is_equal(w, other.w));
    }

    Tuple operator+(const Tuple& other) const {
        return Tuple(x + other.x, y + other.y, z + other.z, w + other.w);
    }

    Tuple operator-() const { return Tuple(-x, -y, -z, -w); }

    Tuple operator-(const Tuple& other) const {
        return Tuple(x - other.x, y - other.y, z - other.z, w - other.w);
    }

    Tuple operator*(float scalar) const {
        return Tuple(x * scalar, y * scalar, z * scalar, w * scalar);
    }

    Tuple operator/(float scalar) const {
        if (is_equal(scalar, 0.0f)) {
            throw std::runtime_error("Divide by zero!");
        }
        return Tuple(x / scalar, y / scalar, z / scalar, w / scalar);
    }

    friend std::ostream& operator<<(std::ostream& os, const Tuple& t) {
        return os << "Tuple(" << t.x << ", " << t.y << ", " << t.z << ", "
                  << t.w << ")";
    }
};

#endif  // TUPLE_H