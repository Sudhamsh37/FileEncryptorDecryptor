#include <iostream>
#include "cryption.hpp"

int main(int argc,char *argv[]){
    if(argc != 2){
        std::cerr << "Usage: ./cryption <taskData>" << std::endl;
        return 1;
    }
    executeCryption(argv[1]);
    return 0;
}

/*
The main is use for test encryption/decrtyption directly by giving ./cryption "test.txt,Encrypt"
*/