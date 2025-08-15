#include <iostream>
#include <filesystem>
#include "./src/processManagement/processManagement.hpp"
#include "./src/processManagement/task.hpp"

namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    std::string directory;
    std::string action;

    std::cout << "Enter the directory path: ";
    std::getline(std::cin, directory);

    std::cout << "Enter the action (encrypt/decrypt): ";
    std::getline(std::cin, action);

    try {
        if (fs::exists(directory) && fs::is_directory(directory)) {
            processManagement process;

            for (const auto& entry : fs::recursive_directory_iterator(directory)) {
                if (entry.is_regular_file()) {
                    std::string filePath = entry.path().string();
                    IO io(filePath);
                    std::fstream fileStream = std::move(io.getFileStream());

                    if (fileStream.is_open()) {
                        Action taskAction = (action == "encrypt") ? Action::Encrypt : Action::Decrypt;
                        auto presentTask = std::make_unique<task>(std::move(fileStream), taskAction, filePath);
                        process.submitInQueue(std::move(presentTask));
                    } else {
                        std::cout << "Unable to open file: " << filePath << std::endl;
                    }
                }
            }

            process.executePresentTask();
        } else {
            std::cout << "Invalid directory path!" << std::endl;
        }
    } catch (const fs::filesystem_error& ex) {
        std::cout << "Filesystem error: " << ex.what() << std::endl;
    }

    return 0;
}
