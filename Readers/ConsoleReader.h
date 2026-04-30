#ifndef OOP_CONSOLEREADER_H
#define OOP_CONSOLEREADER_H

#include "Reader.h"
#include <iostream>

class ConsoleReader : public Reader{
public:
    ConsoleReader():Reader(&std:: cin){}
};

#endif //OOP_CONSOLEREADER_H