#ifdef _WIN64

#include "stdafx.hpp"
#include "sysstd.hpp"
using namespace std;

/*
void StringWrite(const string& str, BIOS& b){   
    //Issue by @Suguang-Dev, Created & Published. 
    //SYSTEM-App do not use this.
    for(char c:str) b.write(c);
}
*/


void MainFunction(BIOS& bios,Shell& shell){
    for(char c:bios.ver()) bios.write(c);
    bios.write('\n');
    for(char c:Version::GetVersion()) bios.write(c);
    bios.write('\n');
    shell.Help();
}   


int main(void){
    BIOS bios;
    Shell shell;
    bios.PowerOnSelfTest();
    MainFunction(bios,shell);
    bios.ClearScreen();
    bios.end();
    cin.get();
    return 0;
}


#else
#error "This system is for Windows NT 10.0 64bits or later. And pls use Windows Terminal."
#endif