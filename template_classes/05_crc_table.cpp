
#include <iostream>
#include <array>
#include <cstdint>

// Example 5: Compile-time CRC-8 lookup table using a class template.
// Uses only integer ops, so the constructor can be constexpr.
// Memory: 'table' is an array stored inside the object. If you make a global constexpr instance,
// it typically ends up in read-only memory (.rodata). No dynamic allocation.

template<std::uint8_t Poly>
class Crc8Table {
public:
    constexpr Crc8Table() : table{} {
        for (int i = 0; i < 256; ++i) {
            std::uint8_t crc = static_cast<std::uint8_t>(i);
            for (int b = 0; b < 8; ++b) {
                if (crc & 0x80) crc = static_cast<std::uint8_t>((crc << 1) ^ Poly);
                else            crc = static_cast<std::uint8_t>(crc << 1);
            }
            table[static_cast<std::size_t>(i)] = crc;
        }
    }

    constexpr std::uint8_t operator[](std::uint8_t x) const {
        return table[x];
    }

private:
    std::array<std::uint8_t, 256> table;
};

// Choose a polynomial commonly used for CRC-8 (e.g., 0x07)
constexpr Crc8Table<0x07> CRC8;

std::uint8_t crc8_compute(const unsigned char* data, std::size_t len) {
    std::uint8_t crc = 0x00;
    for (std::size_t i = 0; i < len; ++i) {
        crc = CRC8[static_cast<std::uint8_t>(crc ^ data[i])];
    }
    return crc;
}

int main() {
    const unsigned char msg[] = { 'H', 'e', 'l', 'l', 'o' };
    std::uint8_t crc = crc8_compute(msg, sizeof(msg));
    std::cout << "CRC-8(\"Hello\") = 0x" << std::hex << static_cast<int>(crc) << std::dec << "\n";

    std::cout << "sizeof(Crc8Table<0x07>) = " << sizeof(CRC8) << " bytes\n";
    return 0;
}
