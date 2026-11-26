#include "../complex.hpp"
#include <cassert>
#include <complex>
#include <random>
#include <sstream>
#include <string>

int main() {
  using sjtu::complex;
  complex z;
  assert(!z);
  z.real() = 3;
  z.imag() = 4;
  assert(z == complex(3, 4));
  assert(-z == complex(-3, -4));
  assert(~z == complex(3, -4));
  complex copy = z;
  copy *= copy;
  assert(copy == complex(-7, 24));
  copy /= copy;
  assert(copy == complex(1));
  copy += copy;
  assert(copy == complex(2));
  copy -= copy;
  assert(!copy);
  assert(!complex(0.999e-6, -0.999e-6));
  assert(static_cast<bool>(complex(1e-6)));
  assert(!(complex(0) == complex(1e-6)));
  try {
    z /= complex(1e-8, -1e-8);
    assert(false);
  } catch (const sjtu::divided_by_zero &error) {
    assert(std::string(error.what()) == "complex divided by zero!");
    assert(z == complex(3, 4));
  }
  std::ostringstream out;
  out << complex(-2, 0) << '\n' << complex(0, -2) << '\n'
      << complex(1, -1e-10) << '\n' << complex(-1e-10, 1);
  assert(out.str() == "-2.000000+0.000000i\n0.000000-2.000000i\n"
                      "1.000000+0.000000i\n0.000000+1.000000i");
  std::mt19937 generator(2686);
  std::uniform_real_distribution<double> value(-100, 100);
  for (int i = 0; i < 100000; ++i) {
    const double a = value(generator), b = value(generator);
    const double c = value(generator), d = value(generator);
    const complex lhs(a, b), rhs(c, d);
    const std::complex<double> x(a, b), y(c, d);
    auto check = [](const complex &actual, std::complex<double> expected) {
      assert(std::fabs(actual.real() - expected.real()) < 1e-8);
      assert(std::fabs(actual.imag() - expected.imag()) < 1e-8);
    };
    check(lhs + rhs, x + y);
    check(lhs - rhs, x - y);
    check(lhs * rhs, x * y);
    check(lhs / rhs, x / y);
  }
}
