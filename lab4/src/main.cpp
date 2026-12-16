#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "TDoublyQueue.h"

int main() {
    TDoublyQueue<int> queue;
    std::cout << "Commands: push_front N, push_back N, pop_front, pop_back,\n"
              << "          front, back, size, clear, exit\n";

    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        if (!(input >> command)) {
            continue;
        }

        int value = 0;
        if ((command == "push_front" || command == "push_back") && !(input >> value)) {
            std::cout << "Enter an integer after " << command << '\n';
            continue;
        }
        std::string extra;
        if (input >> extra) {
            std::cout << "Too many arguments\n";
            continue;
        }

        try {
            if (command == "push_front") {
                queue.PushFront(value);
            } else if (command == "push_back") {
                queue.PushBack(value);
            } else if (command == "pop_front") {
                std::cout << queue.PopFront() << '\n';
            } else if (command == "pop_back") {
                std::cout << queue.PopBack() << '\n';
            } else if (command == "front") {
                std::cout << queue.Front() << '\n';
            } else if (command == "back") {
                std::cout << queue.Back() << '\n';
            } else if (command == "size") {
                std::cout << queue.Size() << '\n';
            } else if (command == "clear") {
                queue.Clear();
            } else if (command == "exit") {
                break;
            } else {
                std::cout << "Unknown command\n";
            }
        } catch (const std::out_of_range&) {
            std::cout << "Queue is empty\n";
        }
    }
}
