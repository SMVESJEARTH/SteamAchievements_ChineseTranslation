#include <fstream>
#include <iostream>
#include "bkv/BinaryReader.hpp"
using namespace std;

int main()
{
    ifstream file("../UserGameStatsSchema_457140.bin", ios::binary);
    if (!file)
    {
        cerr << "Unable to open file ../UserGameStatsSchema_457140.bin";
        return 1;
    }

    file.seekg(0, ios::end);
    size_t fileSize = file.tellg();
    file.seekg(0, ios::beg);

    cout << "File size: " << fileSize << " bytes" << endl;

    vector<uint8_t> buffer(fileSize);
    file.read(reinterpret_cast<char *>(buffer.data()), fileSize);

    file.close();

    BinaryReader reader(buffer);

    reader.HexDump(0, 256);

    while (!reader.End())
    {
        auto b = reader.ReadU8();

        if (isalpha(b))
        {
            reader.Seek(reader.Tell() - 1);

            string s = reader.ReadCString();

            if (s.length() > 2)
                cout << s << '\n';
        }
    }

    return 0;
}