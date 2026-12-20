#include "statshandler.hpp"


int statshandler::updateValues(){
    config = readConfigwhenUpdated(CONFIGpath);
    cputemp = Utils::readfile(CPUtemppath)/1000;
}

int statshandler::getcputemp(){
    return cputemp;
}

json statshandler::readConfigwhenUpdated(const std::filesystem::path config){
    

    if (!std::filesystem::exists(config)) {
        std::cerr << "Configfile does not exist." << std::endl;
        return 1;
    }
    auto currentTime = std::filesystem::last_write_time(config);


    if (currentTime == lastReadTime)
        return 0;


    std::ifstream file(config);
    if (!file) {
        std::cerr << "Couldn't open configfile." << std::endl;
        return 1;
    }
    json j;
    file >> j;
    file.close(); 
    lastReadTime = currentTime;
    return j;
}