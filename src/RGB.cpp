#include "RGB.hpp"
#include <cstdio>
#include <string>

uint8_t RGB::HexToInt(const std::string& Hex){
    try{
        return static_cast<uint8_t>(std::stoi(Hex, nullptr, 16));
    }
    catch(const std::exception& e){
        std::fprintf(stderr, "This Hex string \"%s\" cannot change to int. Error: %s\n", Hex.c_str(), e.what());
        std::abort();
    }
}
RGB::RGB(const std::string& InputRGBString){
    std::string RedGreenBlueString = InputRGBString;

    for(char &c : RedGreenBlueString)  c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); 
    if(RedGreenBlueString.empty() == false
    && RedGreenBlueString.at(0) == '#' ) RedGreenBlueString.erase(RedGreenBlueString.begin());
    if(RedGreenBlueString.size() == 3){
        std::string OldRedGreenBlueString = RedGreenBlueString;
        RedGreenBlueString = "\0";
        for(char c:OldRedGreenBlueString)     RedGreenBlueString.append(2,c);
    }
    if(RedGreenBlueString.size() != 6){
         std::fprintf(stderr, "[RGB] Input NOT RGB Code! Error from: \"%s\". %s\n",RedGreenBlueString.c_str(), ErrorCodes::fail);
            Red = 0;
            Green = 0;
            Blue = 0;
        std::abort();
    }
    for(char c : RedGreenBlueString){
        bool IF = std::isxdigit(static_cast<unsigned char>(c));
        if (!IF) {
            std::fprintf(stderr, "[RGB] Illegal Char. \"%c\" in Code: %s. Go to #000000\n", c, RedGreenBlueString.c_str());
            Red = 0;
            Green = 0;
            Blue = 0;
            return;
        }
    }
    Red = static_cast<uint8_t>(HexToInt(RedGreenBlueString.substr(0,2)));
    Green = static_cast<uint8_t>(HexToInt(RedGreenBlueString.substr(2,2)));
    Blue = static_cast<uint8_t>(HexToInt(RedGreenBlueString.substr(4,2)));
}
uint8_t RGB::GetColor(Get Color) const {
    switch(Color){
        case Get::_Red_:
            return Red;
        case Get::_Green_:
            return Green;
        case Get::_Blue_:
            return Blue;
        default:
            std::fprintf(stderr,"Is maker made a new version and forgot to fix this? Call suguang_163com@163.com!\n");
            std::abort();
    }
}

