#pragma once

// ===== 标准库 =====
// #include <iostream> //以后调试的时候解开它

#include <bitset>

#include <chrono>
// =====  C  库 =====
#include <cstdint>
#include <cctype>
#include <cstdlib>

#include <string>
#include <stdexcept>


// ===== Windows API =====
#define WIN32_LEAN_AND_MEAN //把网络啥的全给我刨了
#ifndef NOMINMAX
    #define NOMINMAX            //把max和min宏也给我刨了
#endif
#include <windows.h>
#undef RGB

// ===== C语言标准库 =====
#include <cpuid.h>

namespace ErrorCodes{                                                                                                   //错误代码
    constexpr const char* success    =   "DONE";
    constexpr const char* fail       =   "FAIL";
    constexpr const char* unknown    =   "UKOW";
};
