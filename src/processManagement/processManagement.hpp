#ifndef PROCESSMANAGEMENT_HPP
#define PROCESSMANAGEMENT_HPP

#include "task.hpp"
#include <queue>
#include <memory>

class processManagement{
    public:
        processManagement();
        bool submitInQueue(std::unique_ptr<task>presentTask);
        void executePresentTask();
    private:
        std::queue<std::unique_ptr<task>>taskQueue;

};

#endif