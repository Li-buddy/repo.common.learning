#include "common/math/add.h"
#include <iostream>

int main() 
{
    int a = 5;
    int b = 10;
    int result = common::math::add(a, b);

    std::cout << "Result of adding " << a << " and " << b << " is: " << result << std::endl;

    return 0;
}