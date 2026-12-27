#include <iostream>
#include <string>

#include "System.hpp"

int main() {
    bookstoreSystem sys;
    std::string line;
    while(std::getline(std::cin, line)) {
        if (!sys.execute(line)) {
            break;
        }
    }
}