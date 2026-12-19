#include <iostream>
#include "Serializer.hpp"

int main()
{
    Data data;
    data.id = 42;
    data.name = "test";

    uintptr_t raw = Serializer::serialize(&data);
    Data*     back = Serializer::deserialize(raw);

    std::cout << "original:      " << &data << std::endl;
    std::cout << "serialized:   " << raw << std::endl;
    std::cout << "deserialized: " << back << std::endl;

    if (back == &data)
        std::cout << "OK: same pointer" << std::endl;
    else
        std::cout << "ERROR: different pointer" << std::endl;

    std::cout << "id: " << back->id << ", name: " << back->name << std::endl;
    return 0;
}