#include <iostream>

int main(int argc, char* argv[]) 
{
    if (argc < 2) 
    {
        std::cerr << "Usage: " << argv[0] << " <path>\n";
        return 1;
    }

    std::cout << "Path: " << argv[1] << "\n";
    return 0;
}