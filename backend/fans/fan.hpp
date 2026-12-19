#pragma once

#include <string>
#include "../utility/hwmon_utils.hpp"
#include "../socket/socket_utils.hpp"

class fan{
    public:
        int NumOfFans;
        int setpwm(int pwm,std::string path,std::string num);
        fan(SocketClient& socket, int fanID, int curveID) : socket_(socket), fanID(fanID), curveID(curveID) {
            socket_.send_command(fanpath+"pwm"+std::to_string(fanID)+"_enable", 1);
            NumOfFans = getfanNum();
        }
        

    private:
        const std::string fanpath = Utils::searchpath(
        "it8","nct","w83","f718", "f71805f","asus","dell-smm","sch56"
        );   
        int fanID;
        int curveID;
        SocketClient& socket_;
        

        int getrpm();
        int getfanNum();
};