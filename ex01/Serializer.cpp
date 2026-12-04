#include "Serializer.hpp"

Serializer::Serializer() {}

Serializer::Serializer(const Serializer &) {}

Serializer::~Serializer() {}

Serializer& Serializer::operator=(const Serializer &)
{
    return (*this);
}

uintptr_t Serializer::serialize(Data* ptr)
{
    uintptr_t value;
    value = reinterpret_cast<uintptr_t>(ptr);
    return (value);
}

Data* Serializer::deserialize(uintptr_t raw)
{
    Data *ptr;
    ptr = reinterpret_cast<Data *>(raw);
    return (ptr);
}