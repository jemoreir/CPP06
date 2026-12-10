#include "Base.hpp"
#include <iostream>
#include <exception>

Base::~Base() {}

Base* generate(void)
{
    Base *rand_class;
    switch (rand() % 3)
    {
    case 0:
        rand_class = new A;
        break;
    case 1:
        rand_class = new B;
        break;
    default:
        rand_class = new C;
        break;
    }
    return (rand_class);
}

void identify(Base* p)
{
    if (dynamic_cast<A*>(p))
        std::cout << 'A' << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << 'B' << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << 'C' << std::endl;
    else
        std::cout << "Invalid Pointer." << std::endl;
}

void identify(Base& p)
{
    try
    {
        dynamic_cast<A&>(p);
        std::cout << 'A' << std::endl;
        return ;
    }
    catch (std::exception&)
    {
    }
    try
    {
        dynamic_cast<B&>(p);
        std::cout << 'B' << std::endl;
        return ;
    }
    catch (std::exception&)
    {
    }
    try
    {
        dynamic_cast<C&>(p);
        std::cout << 'C' << std::endl;
        return ;
    }
    catch (std::exception&)
    {
        std::cout << "Invalid Reference." << std::endl;
    }
}