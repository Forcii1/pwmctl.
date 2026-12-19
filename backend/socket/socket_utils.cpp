#include "socket_utils.hpp"

#include <string>
#include <iostream>

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

const std::string SOCKET_PATH= "/var/run/pwmctld.sock";


void SocketClient::closesock(int sock){
    close(sock);
}

void SocketClient::sendStatus(const nlohmann::json& status) {
    if (!this->ws || !this->ws->is_open())
        return;

    std::string payload = status.dump();

    this->ws->text(true);
    this->ws->write(boost::asio::buffer(payload));
}

bool SocketClient::send_command(const std::string& path, int value) {

    std::string cmd;
    if (path.starts_with( "NVIDIASTATE")) {
        size_t pos = path.find(' ');
        int fannum= path[pos+1] - '0';
        
        cmd = "SET NVIDIA STATE " + std::to_string(fannum)+ " "+ std::to_string(value);
    } else if (path.starts_with("NVIDIA")) {
        // NVIDIA-FAN
        if (value < 30 || value > 100) {
            std::cerr << "Invalid NVIDIA-FAN-Value: " << value << "\n";
            return false;
        }
        size_t pos = path.find(' ');
        int fannum= path[pos+1] - '0';
        std::cout<<value<<std::endl;
        cmd = "SET NVIDIA FAN "+ std::to_string(fannum)+ " " + std::to_string(value);
    }else {
        // Mainboard-PWM
        cmd = "SET " + path + " " + std::to_string(value);
    }
    int sock=init();
    if(!sock){
        std::cerr << "Socket Connection not possible!\n";
        return 0;
    }


    cmd += "\n";
    ssize_t total_sent = 0;
    ssize_t len = cmd.size();
    const char* data = cmd.c_str();
    while (total_sent < len) {
        ssize_t n = write(sock, data + total_sent, len - total_sent);
        if (n <= 0) {
            perror("write");
            closesock(sock);
            return false;
        }
        total_sent += n;
    }
    closesock(sock);
    return true;
}

bool SocketClient::send_command_amdgpu(const std::string& path, int pwms[],int temps[],int length, int zrpm) {

    std::string cmd;

    cmd = "AMDPWM:" + path+":"+std::to_string(length);
    for(int i=0;i<length;i++){
        cmd=cmd+":"+std::to_string(pwms[i])+":"+std::to_string(temps[i]);
    }
    cmd=cmd+":"+std::to_string(zrpm);
    
    int sock=init();
    if(!sock){
        std::cerr << "Socket Connection not possible!\n";
        return 0;
    }


    cmd += "\n";
    ssize_t total_sent = 0;
    ssize_t len = cmd.size();
    const char* data = cmd.c_str();
    while (total_sent < len) {
        ssize_t n = write(sock, data + total_sent, len - total_sent);
        if (n <= 0) {
            perror("write");
            closesock(sock);
            return false;
        }
        total_sent += n;
    }
    closesock(sock);
    return true;
}

