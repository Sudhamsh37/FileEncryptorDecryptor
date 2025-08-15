#include <iostream>
#include <string>
#include <fstream>
#include "IO.hpp"
#include <sstream>

class ReadEnv{
    public:
        std::string getenv(){
            std::string envPath = ".env";
            IO io(envPath);
            std::fstream fileStream = io.getFileStream();
            std::stringstream buffer;
            buffer << fileStream.rdbuf();
            std::string content = buffer.str();
            return content;
        }
};