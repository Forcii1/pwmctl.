#include <nvidia/nvml.h>
#include <vector>
#include "gpu.hpp"
#include "gpu_nvidia_nvapi.hpp"


class NvidiaGpu : public Gpu {
    public:
        bool init() override;
            NvidiaGpu(SocketClient& socket) : socket_(socket) {}
        

        int tempforpwmctl() override;
        
        int core_temp() override;
        int hotspot_temp() override;
        int vram_temp() override;

        std::vector<int> fan_speed_rpm() override;
        std::vector<int> fan_speed_percent() override;

        int voltage_mv() override;
        virtual int power_w() override;
        virtual float used_vram_gb() override;
        virtual float total_vram_gb() override;

        virtual int core_clock() override;
        virtual int mem_clock() override;

        void shutdown() override;

        virtual bool setpwm(int pwm,int fan) override;
        virtual bool setpwm2(nlohmann::json& type,nlohmann::json& curves,int pwm, std::string num,int GPUTEMP, int CPUTEMP,int fan = -1) override;
    
            
        virtual bool change_wattage(int watt) override;
        virtual bool change_core_clock(int mhz) override;
        virtual bool change_mem_clock(int mhz) override;

    private:
        nvmlDevice_t device;
        NvidiaNvApi nvapi;
        SocketClient& socket_;
        int fallback(const char* cmd);
        unsigned int get_fanslist();
        unsigned int fancount;

        float nvmlCall(char metric);
};