#include "Serializer.hpp"
#include <iostream>

int main(void)
{
    Data ptr;
    ptr.n = 50;
    std::cout << "CONTENT OF N ON FIRST DATA*: " << ptr.n << std::endl;
    std::cout << "DATA* PRE-CAST: " << &ptr << std::endl;
    std::cout << "------------//--------------\n";
    uintptr_t value = Serializer::serialize(&ptr);
    std::cout << "UINTPTR_T RECEIVED OF SERIALIZE: " << value << std::endl;
    std::cout << "------------//--------------\n";
    Data *nptr = Serializer::deserialize(value);
    std::cout << "DATA* RECEIVED OF DESERIALIZE: " << nptr << std::endl;
    std::cout << "CONTENT OF N ON SECOND DATA*: " << nptr->n << std::endl;
    std::cout << "------------//--------------\n";
    if (nptr == &ptr)
    {
        std::cout << "PTR: " << &ptr << std::endl;
        std::cout << "NPTR: " << nptr << std::endl;
    }
    else
        std::cout << "YOU FAIL" << std::endl;
}