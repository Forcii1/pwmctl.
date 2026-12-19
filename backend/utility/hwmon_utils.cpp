#pragma once
#include <filesystem>
#include <fstream>
#include <string>

namespace Utils{
    template<typename... Args>
    std::string searchpath(Args&&... names) {
        for (const auto& entry : std::filesystem::directory_iterator("/sys/class/hwmon")) {
            std::ifstream name_file(entry.path() / "name");
            if (name_file) {
                std::string cont;
                std::getline(name_file, cont);
                if ((... || (cont.find(names) != std::string::npos))) {
                    return entry.path().string() + "/";
                }
            }
        }
        return "NONE";
    }

    long long int readfile(std::string path ){
        std::ifstream myfile;
        myfile.open(path);
        std::string a="";
        
        std::getline (myfile, a);
        myfile.close();
        if(a.length()==0){
            return -1;
        }
        return std::stoll(a);
    } 

}