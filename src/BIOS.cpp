#include "BIOS.hpp"

#include <thread>
#include <chrono>
#include <cstring> // memcpy  (Memory Copy)
#include <cstdio>  // putchar (Put Character)
#include <algorithm>
#include <format>
#include <array>

#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
    #define NOMINMAX
#endif
#include <windows.h>
#undef RGB

//重载函数

BIOS::BIOS() = default;
BIOS::BIOS(std::string_view UsrName){
    UserName_ = UsrName;
}

//版本号函数

std::string BIOS::Ver(){
    return std::format("{} {} {}\n", LatestUpdate_, Version_, Maker_);
}

//神秘多重(载)写入显存函数

void BIOS::Write(char Char){
    putchar(Char);
}
void BIOS::Write(const char* CharPointer){
    if(CharPointer == nullptr) return;
    while(*CharPointer){
        Write(*(CharPointer++));
    }
}
void BIOS::Write(std::string_view StringView){
    for(char Char:StringView){
        Write(Char);
    }
}
void BIOS::Write(std::string_view StringView, const StyleSystem::ColorStyle& s) {
    std::string AnsiString = "";
    if (s.FontFontBoldAdjustment)      AnsiString += "\033[1m";
    if (s.FontFontItalicAdjustment)    AnsiString += "\033[3m";
    if (s.FontFontUnderlineAdjustment) AnsiString += "\033[4m";
    if (s.ShowBackgroundAdjustment) 
        AnsiString += "\033[48;2;" + 
                      std::to_string((int)s.BackgroundColorRedChannel) + ";" +
                      std::to_string((int)s.BackgroundColorGreenChannel) + ";" +
                      std::to_string((int)s.BackgroundColorBlueChannel) + "m";
    AnsiString += "\033[38;2;" + 
                  std::to_string((int)s.FontColorRedChannel) + ";" +
                  std::to_string((int)s.FontColorGreenChannel) + ";" +
                  std::to_string((int)s.FontColorBlueChannel) + "m";
                  
    AnsiString += StringView;
    AnsiString += "\033[0m";
    Write(std::string_view(AnsiString));
}
void BIOS::Write(std::string_view StringView, int r, int g, int b){
    Write(
        StringView,
        StyleSystem::ColorStyle(r,g,b)
    );
}
void BIOS::Write(std::string_view StringView, const RGB& rgb){
    Write(
        StringView,
        StyleSystem::ColorStyle
        (
            rgb.GetColor(RGB::Get::_Red_),
            rgb.GetColor(RGB::Get::_Green_),
            rgb.GetColor(RGB::Get::_Blue_)
        )
    );
}

//输入函数


void BIOS::Input(std::string& str){
    char buffer[1024] = {0};
    if (std::fgets(buffer, sizeof(buffer), stdin) != nullptr) {
        str = buffer;
        if (!str.empty() && str.back() == '\n') {
            str.pop_back();
        }
    } else {
        str.clear();
    }
}


void BIOS::Backspace(const StyleSystem::ColorStyle& s){
    Write("\b \b",s);
}



void BIOS::ClearScreen(uint32_t DelayMs){
    uint32_t SafeDelay = std::clamp(DelayMs, 0u, 10u);
    HANDLE HConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO ConsoleScreenBufferInfo;
    
    if (HConsole == INVALID_HANDLE_VALUE || !GetConsoleScreenBufferInfo(HConsole, &ConsoleScreenBufferInfo)) return;

    DWORD Written = 0;
    COORD Home = { 0, 0 };
    uint32_t TotalCells = ConsoleScreenBufferInfo.dwSize.X * ConsoleScreenBufferInfo.dwSize.Y;

    if (SafeDelay == 0) {
        FillConsoleOutputCharacterA(HConsole, ' ', TotalCells, Home, &Written);
        FillConsoleOutputAttribute(HConsole, ConsoleScreenBufferInfo.wAttributes, TotalCells, Home, &Written);
        SetConsoleCursorPosition(HConsole, Home);
    } else {
        uint32_t Columns = ConsoleScreenBufferInfo.dwSize.X;
        for (uint32_t Row = 0; Row < static_cast<uint32_t>(ConsoleScreenBufferInfo.dwSize.Y); ++Row) {
            COORD LinePosition = { 0, static_cast<SHORT>(Row) };
            FillConsoleOutputCharacterA(HConsole, ' ', Columns, LinePosition, &Written);
            FillConsoleOutputAttribute(HConsole, ConsoleScreenBufferInfo.wAttributes, Columns, LinePosition, &Written);
            Sleep(SafeDelay);
        }
        SetConsoleCursorPosition(HConsole, Home);
    }
}



void BIOS::Ring(uint32_t freq, uint32_t duration) {
    Beep(freq, duration);
}



void BIOS::End(){
    Write("You can power off the system now.",StdColors::Warning);
}



BIOS::~BIOS() = default;
void BIOS::PowerOnSelfTest(){
    ClearScreen(0);
    for(char c:("Checking CPU Info...\n"+GetCPUInfo()+'\n'+"Memory Testing...\n")) Write(c);
    uint64_t MemoryInt = CheckMemory();
    for (uint64_t i = 1; i <= MemoryInt; i+=1) {
        Write(std::string("\r") + std::string(30, ' ') + "\r");
        for (char c : std::to_string(i) + " GiB") Write(c);
        Sleep(10);
    }
    for(char c:" Done. Loading Boot Manager\n") Write(c);
    Sleep(5000);
    ClearScreen(5);
}



std::string BIOS::GetCPUInfo() {
    std::array<uint32_t, 4> regs{};
    constexpr uint32_t ExtendedLeaf = 0x80000000;
    constexpr uint32_t BrandLeaf = 0x80000002;
    constexpr uint32_t BrandEndLeaf = 0x80000004;
    __get_cpuid(ExtendedLeaf, &regs[0], &regs[1], &regs[2], &regs[3]);
    if (regs[0] < BrandEndLeaf) {
        return "Unknown CPU";
    }
    constexpr size_t BrandStringSize = 48;
    std::array<char, BrandStringSize + 1> brand{}; 
    for (uint32_t i = 0; i < 3; ++i) {
        __get_cpuid(BrandLeaf + i, &regs[0], &regs[1], &regs[2], &regs[3]);
        std::memcpy(brand.data() + i * 16, regs.data(), 16);
    }
    CPUInfo_ = std::string(brand.data());
    return CPUInfo_;
}



uint64_t BIOS::CheckMemory() {
    MEMORYSTATUSEX ms{};
    ms.dwLength = sizeof(ms);
    if(!GlobalMemoryStatusEx(&ms)) return 0ull;
    MemoryInfo_ = (ms.ullTotalPhys + 512 * 1024 * 1024) / (1024ull * 1024 * 1024);
    return MemoryInfo_;
}
