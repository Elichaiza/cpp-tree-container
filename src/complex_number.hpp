#ifndef COMPLEX_NUMBER_HPP
#define COMPLEX_NUMBER_HPP

#include <cmath>
#include <ostream>

// A complex number. <, >, <= and >= compare magnitudes, the distance from 0.
class complex_number {
public:
    complex_number(double real = 0, double imaginary = 0) : real(real), imaginary(imaginary) {}

    double get_real() const { return real; }
    double get_imaginary() const { return imaginary; }
    double magnitude() const { return std::hypot(real, imaginary); }

    complex_number operator-() const { return {-real, -imaginary}; }

    complex_number operator+(const complex_number& other) const {
        return {real + other.real, imaginary + other.imaginary};
    }
    complex_number operator-(const complex_number& other) const {
        return {real - other.real, imaginary - other.imaginary};
    }
    complex_number operator*(const complex_number& other) const {
        return {real * other.real - imaginary * other.imaginary, real * other.imaginary + imaginary * other.real};
    }
    complex_number operator/(const complex_number& other) const {
        const double denominator = other.real * other.real + other.imaginary * other.imaginary;
        return {(real * other.real + imaginary * other.imaginary) / denominator,
                (imaginary * other.real - real * other.imaginary) / denominator};
    }

    complex_number& operator+=(const complex_number& other) { return *this = *this + other; }
    complex_number& operator-=(const complex_number& other) { return *this = *this - other; }
    complex_number& operator*=(const complex_number& other) { return *this = *this * other; }
    complex_number& operator/=(const complex_number& other) { return *this = *this / other; }

    bool operator==(const complex_number& other) const { return real == other.real && imaginary == other.imaginary; }
    bool operator!=(const complex_number& other) const { return !(*this == other); }
    bool operator<(const complex_number& other) const { return magnitude() < other.magnitude(); }
    bool operator>(const complex_number& other) const { return other < *this; }
    bool operator<=(const complex_number& other) const { return !(other < *this); }
    bool operator>=(const complex_number& other) const { return !(*this < other); }

    friend std::ostream& operator<<(std::ostream& out, const complex_number& number) {
        return out << number.real << (number.imaginary < 0 ? "-" : "+") << std::abs(number.imaginary) << "i";
    }

private:
    double real, imaginary;
};

#endif
