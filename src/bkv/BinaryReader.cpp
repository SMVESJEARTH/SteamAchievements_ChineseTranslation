#include "BinaryReader.hpp"

#include <iostream>
#include <iomanip>
#include <cstdint>

using namespace std;

BinaryReader::BinaryReader(const vector<uint8_t> &data) : data(move(data)), pos(0) {}

// ---------- check ----------
void BinaryReader::Check(size_t bytes) const
{
    if (pos + bytes > data.size())
        throw std::runtime_error("Unexpected EOF");
}

// ---------- 基本操作 ----------
bool BinaryReader::End() const
{
    return pos >= data.size();
}
size_t BinaryReader::Tell() const
{
    return pos;
}
void BinaryReader::Seek(size_t newPos)
{
    pos = newPos;
}
void BinaryReader::Skip(size_t bytes)
{
    pos += bytes;
}

// ---------- Peek ----------
uint8_t BinaryReader::PeekU8() const
{
    if (pos >= data.size())
        throw std::runtime_error("Unexpected EOF");

    return data[pos];
}

// ---------- Read ----------
uint8_t BinaryReader::ReadU8()
{
    Check(1);
    return data[pos++];
}
uint16_t BinaryReader::ReadU16()
{
    Check(2);
    uint16_t value = static_cast<uint16_t>(data[pos]) |
                     (static_cast<uint16_t>(data[pos + 1]) << 8);
    pos += 2;
    return value;
}
uint32_t BinaryReader::ReadU32()
{
    Check(4);
    uint32_t value = static_cast<uint16_t>(data[pos]) |
                     (static_cast<uint16_t>(data[pos + 1]) << 8) |
                     (static_cast<uint16_t>(data[pos + 2]) << 16) |
                     (static_cast<uint16_t>(data[pos + 3]) << 24);
    pos += 4;
    return value;
}
uint64_t BinaryReader::ReadU64()
{
    Check(8);
    uint64_t value = static_cast<uint64_t>(data[pos]) |
                     (static_cast<uint64_t>(data[pos + 1]) << 8) |
                     (static_cast<uint64_t>(data[pos + 2]) << 16) |
                     (static_cast<uint64_t>(data[pos + 3]) << 24) |
                     (static_cast<uint64_t>(data[pos + 4]) << 32) |
                     (static_cast<uint64_t>(data[pos + 5]) << 40) |
                     (static_cast<uint64_t>(data[pos + 6]) << 48) |
                     (static_cast<uint64_t>(data[pos + 7]) << 56);
    pos += 8;
    return value;
}

string BinaryReader::ReadCString()
{
    string str;

    while (!End())
    {
        char c = static_cast<char>(ReadU8());

        if (c == '\0')
            break;

        str.push_back(c);
    }

    return str;
}

void BinaryReader::HexDump(size_t offset, size_t length)
{
    size_t end = min(offset + length, data.size());

    for (size_t i = offset; i < end; i += 16)
    {
        // 地址
        cout << setw(8)
             << setfill('0')
             << hex
             << i
             << " : ";

        // 十六进制
        for (size_t j = 0; j < 16; ++j)
        {
            if (i + j < end)
            {
                cout
                    << setw(2)
                    << setfill('0')
                    << static_cast<unsigned>(data[i + j])
                    << ' ';
            }
            else
            {
                cout << "   ";
            }
        }

        cout << " ";

        // ASCII
        for (size_t j = 0; j < 16 && i + j < end; ++j)
        {
            char c = static_cast<char>(data[i + j]);

            if (isprint(static_cast<unsigned char>(c)))
                cout << c;
            else
                cout << '.';
        }

        cout << '\n';
    }
}
