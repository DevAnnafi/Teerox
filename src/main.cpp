#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char* argv[]) 
{
    if (argc < 2) 
    {
        std::cerr << "Usage: " << argv[0] << " <path>\n";
        return 1;
    }

    std::cout << "Path: " << argv[1] << "\n";

    std::ifstream file(argv[1]);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file: " << argv[1] << "\n";
        return 1;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::cout << line << "\n";
    }

    return 0;

}