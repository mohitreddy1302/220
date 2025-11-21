#include <iostream>
#include <cstdint>
constexpr uint16_t MEMORY_SIZE = 65536;
int main() {
    std::cout << "MEMORY_SIZE = " << MEMORY_SIZE << std::endl;
    std::cout << "static_cast<size_t>(MEMORY_SIZE) = " << static_cast<size_t>(MEMORY_SIZE) << std::endl;
    return 0;
}
