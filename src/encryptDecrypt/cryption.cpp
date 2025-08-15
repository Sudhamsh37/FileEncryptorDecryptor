#include "cryption.hpp"
#include "../processManagement/task.hpp"
#include "../fileHandling/ReadEnv.cpp"

int executeCryption(const std::string &taskData){
    task presentTask = task::fromString(taskData);
    ReadEnv env;

    std::string envKey = env.getenv();
    int key = std::stoi(envKey);

    if(presentTask.action == Action::Encrypt){
        char ch;
        while(presentTask.fileStream.get(ch)){
            ch = (ch + key) % 256;
            presentTask.fileStream.seekp(-1,std::ios::cur);
            presentTask.fileStream.put(ch);
        }
        presentTask.fileStream.close();
    }else{
        char ch;
        while(presentTask.fileStream.get(ch)){
            ch = (ch - key + 256) % 256;
            presentTask.fileStream.seekp(-1,std::ios::cur);
            presentTask.fileStream.put(ch);
        }
        presentTask.fileStream.close();
    }
    return 0;
}