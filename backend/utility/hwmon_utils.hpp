#pragma once
#include <filesystem>
#include <fstream>
#include <string>

namespace Utils{
    template<typename... Args>
    std::string searchpath(Args&&... names);

    long long int readfile(std::string path );

}