#include "fan.hpp"
#include <fstream>
#include <filesystem>

//Public
int fan::refreshRPM(nlohmann::json& config ,int GPUTEMP, int CPUTEMP){
    int pwm =getpwm(config,GPUTEMP,CPUTEMP);
    setpwm(pwm,fanpath,this->fanID);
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

int fan::getpwm(nlohmann::json& config,int GPUTEMP, int CPUTEMP){
    int pwm =0;
    if(config[this->fanID]["enabled"]){
        pwm=config[this->fanID]["value"];
    }else if(!config[this->fanID]["enabled"] && stoi(this->curveID)>0){
        std::vector<int> temps_vec = config["Curves"][this->curveID]["temps"].get<std::vector<int>>();
        std::vector<int> pwms_vec  = config["Curves"][this->curveID]["pwms"].get<std::vector<int>>();
        int* temps = temps_vec.data();
        int* pwms = pwms_vec.data();
        switch (int(config["Curves"][this->curveID]["source"])) {
            case 0:
                pwm = calcpwm(temps, pwms, CPUTEMP, temps_vec.size());
                break;
            case 1:
                pwm = calcpwm(temps, pwms, GPUTEMP, temps_vec.size());
                break;
            case 2:
                pwm = calcpwm(temps, pwms, CPUTEMP>GPUTEMP ? CPUTEMP : GPUTEMP, temps_vec.size());
                break;
        }
    }
    else if (!config[this->fanID]["enabled"] && stoi(this->curveID) <= 0) {
        return -1;  // Nicht senden
    }
    return pwm;
}

int fan::calcpwm(int temps[], int pwms[], int temp, int length){
    for(int i=0;i<length;i++){
        if(temp<=temps[i]){
            if(i==0){
                return pwms[0];
            }
            return int((((pwms[i]-pwms[i-1])/(temps[i]-temps[i-1]))*(temp-temps[i-1])+pwms[i-1])*2.55);
        }
    }
    //Emergency 
    return 255;

}

bool fan::setpwm(int pwm,std::string path,std::string num){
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