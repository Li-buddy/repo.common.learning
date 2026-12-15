#include "common/math/add.h"

namespace common::math
{
  template <typename T>
  T add(T a, T b)
  {
    return a + b;
  }

  // Explicit template instantiation
  template int add<int>(int, int);
  template double add<double>(double, double);
}