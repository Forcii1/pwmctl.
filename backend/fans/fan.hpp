#pragma once

#include <string>
#include "../utility/hwmon_utils.hpp"
#include "../socket/socket_utils.hpp"

class fan{
    public:
        int NumOfFans;
        int refreshRPM(nlohmann::json& config ,int GPUTEMP, int CPUTEMP);
        fan(SocketClient& socket, int fanID, std::string curveID) : socket_(socket), fanID(std::to_string(fanID)), curveID(curveID) {
            socket_.send_command(fanpath+"pwm"+std::to_string(fanID)+"_enable", 1);
            NumOfFans = getfanNum();
        }
        

    private:
        const std::string fanpath = Utils::searchpath(
        "it8","nct","w83","f718", "f71805f","asus","dell-smm","sch56"
        );   

        std::string fanID;
        std::string curveID;

        SocketClient& socket_;
        
        int getpwm(nlohmann::json& config ,int GPUTEMP, int CPUTEMP);
        int calcpwm(int temps[], int pwms[], int temp, int length);
        int getrpm();
        int getfanNum();
        bool setpwm(int pwm,std::string path,std::string num);
};