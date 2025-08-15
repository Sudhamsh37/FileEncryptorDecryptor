#include "processManagement.hpp"
#include <iostream>
#include <cstring>
#include "../encryptDecrypt/cryption.hpp"


processManagement::processManagement(){

}

bool processManagement::submitInQueue(std::unique_ptr<task>presentTask){
    taskQueue.push(std::move(presentTask));
    return true;
}

void processManagement::executePresentTask(){
    while(!taskQueue.empty()){
        std::unique_ptr<task>taskToExecute = std::move(taskQueue.front());
        taskQueue.pop();
        std::cout << "Executing task:"<<taskToExecute->toString()<<std::endl;
        executeCryption(taskToExecute->toString());
    }
}