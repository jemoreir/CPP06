#include "Base.hpp"
#include <ctime>
#include <iostream>

int main()
{
    time_t a = time(NULL);
    srand(a);
    Base* random_base = generate();
    Base* test_base = new Base;
    identify(random_base);
    identify(*random_base);
    identify(test_base);
    identify(*test_base);
    delete(random_base);
    delete(test_base);
}