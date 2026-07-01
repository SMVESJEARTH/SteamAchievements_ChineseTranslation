#pragma once

#include <vector>
#include <string>

class BinaryReader
{
private:
    std::vector<uint8_t> data;
    size_t pos;
    void Check(size_t bytes) const;

public:
    explicit BinaryReader(const std::vector<uint8_t> &data);

    // ---------- 基本操作 ----------
    bool End() const;
    size_t Tell() const;
    void Seek(size_t newPos);
    void Skip(size_t bytes);

    // ---------- Peek ----------
    uint8_t PeekU8() const;

    // ---------- Read ----------
    uint8_t ReadU8();
    uint16_t ReadU16();
    uint32_t ReadU32();
    uint64_t ReadU64();
    std::string ReadCString();

    // ---------- Print ----------
    void HexDump(size_t offset = 0, size_t length = 256);
};