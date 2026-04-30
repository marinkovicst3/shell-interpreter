#ifndef OOP_READER_H
#define OOP_READER_H

#include <string>
#include <istream>
#include <vector>

class Reader {
public:
    Reader(std::istream *input):inStream(input){}
    std::string readLine();
    std::vector<std::string> readLines();
protected:
    std::istream* inStream;
};

#endif //OOP_READER_H