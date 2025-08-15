#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include <iostream>
#include "../fileHandling/IO.hpp"
#include <sstream>

enum class Action{
    Encrypt,Decrypt
};

struct task{
    std::string filePath;
    std::fstream fileStream;
    Action action;

    task(std::fstream &&stream,Action act,std::string fPath){
        fileStream = (std::move(stream));
        action = act;
        filePath = fPath;
    }

    // serializing..
    std::string toString(){
        std::ostringstream oss;
        oss << filePath << "," << (action == Action::Encrypt ? "Encrypt" : "Decrypt");
        return oss.str();
    }

    // deserializing..
    static task fromString(const std::string &taskData){
        std::istringstream iss(taskData);
        std::string filePath;
        std::string actionStr;

        if(std::getline(iss,filePath,',') && std::getline(iss,actionStr)){
            Action action = (actionStr == "Encrypt" ? Action::Encrypt : Action::Decrypt);
            IO io(filePath);
            std::fstream fileStream = std::move(io.getFileStream());
            if(fileStream.is_open()){
                return task(std::move(fileStream),action,filePath);
            }else{
                throw std::runtime_error("Failed to open file:" + filePath);
            }
        }else{
            throw std::runtime_error("Invalid task data format"); 
        }

    }

};


#endif