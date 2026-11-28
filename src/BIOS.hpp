#pragma once

#include <string>
#include <string_view>
#include <cstdint>

#include "RGB.hpp"
#include "StyleSystem.hpp"


class BIOS{                                                                                                            //标准输入输出系统
    public:
        enum class Authority{ Guest , NormalUser , HighUser , SuperUser , System , TrustedInstaller , SystemMakerTeam };
    private:
        inline static constexpr   const char* LatestUpdate_ =      "20260925(Q3)";              //start on 260925
        inline static constexpr   const char*      Version_ =      "Standard";
        inline static constexpr   const char*        Maker_ =      "Suguang-Dev(on Github)";
        inline static constexpr   const char*        Email_ =      "suguang_163com@163.com";
                                  std::string     UserName_ =      "User";
                                  std::string      CPUInfo_ =      "Unknown CPU";
                                  Authority       UserAuth_ =      Authority::System;           //默认权限，在Suguang-System启动后自动褪去权限
                                  uint64_t      MemoryInfo_ =      0;                           //GiB
    public:
                 BIOS();
        explicit BIOS(std::string_view);

        std::string Ver();

        void Write(char);
        void Write(const char*);
        void Write(std::string_view);
        void Write(std::string_view,const StyleSystem::ColorStyle&);
        void Write(std::string_view,int,int,int);
        void Write(std::string_view,const RGB&);

        void Input(std::string& str);
        void Backspace(const StyleSystem::ColorStyle& s={});
        void ClearScreen(uint32_t DelayMs = 0);
        void Ring(uint32_t freq=440, uint32_t duration = 100);
        
        void End();
        ~BIOS();
        void PowerOnSelfTest();
        std::string GetCPUInfo() ;
        uint64_t CheckMemory() ;
};
