#include <filesystem>
#include <fstream>
#include <iostream>
#include "../json.hpp"
#include "../utility/hwmon_utils.hpp"

using json = nlohmann::json;
class statshandler {
    public:
        int updateValues();
        int getcputemp();
        json config;

    
    private:
        const std::filesystem::path CONFIGpath = std::filesystem::path(std::getenv("HOME")) / ".config" / "pwmctl.conf";
        const std::string CPUpath= Utils::searchpath("k10temp","k8temp", "coretemp");
        const std::filesystem::path CPUtemppath =CPUpath+"temp1_input";

        int cputemp;


        json readConfigwhenUpdated(const std::filesystem::path config);
        std::filesystem::file_time_type lastReadTime;
};