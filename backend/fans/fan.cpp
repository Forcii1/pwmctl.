#include "fan.hpp"
#include <fstream>
#include <filesystem>

//Public

int fan::setpwm(int pwm,std::string path,std::string num){
    if(pwm==-1){
        socket_.send_command(path+"pwm"+num+"_enable", 2);
        return 1;
    }else if (pwm>=0 && pwm <=255) {
        socket_.send_command(path+"pwm"+num+"_enable", 1);
        socket_.send_command(path+"pwm"+(num), pwm);
        return 1;
    }
    return 0;
}




//Private
int fan::getfanNum(){
    int i=1;
    while(true){
        std::ifstream f(fanpath+"pwm"+std::to_string(i));
        if(!f.good()){
            return i-1;
        }
        i++;
    }
}

