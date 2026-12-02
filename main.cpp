#ifdef _WIN64

#include "stdafx.hpp"
#include "sysstd.hpp"

void MainFunction(BIOS& bios){
    for(char c:bios.Ver()) bios.Write(c);
    bios.Write('\n');
    for(char c:Version::GetVersion()) bios.Write(c);
    bios.Write('\n');
}   


int main(void){
    BIOS bios;
    bios.PowerOnSelfTest();
    MainFunction(bios);
    getchar();
    return 0;
}


#else
#error "This system is for Windows NT 10.0 64bits or later. And pls use Windows Terminal."
#endif
// 465 Lines
