///////////////////////////////////////////////////
//          Desynced: Assault Cube Cheat         //
//                  Build: Beta                  //
//                Developer: Loab                //
//                                               //
//        Desynced is made for Assault Cube      //
//               version 1.2.0.2                 //
//     other versions may have break offsets.    //
///////////////////////////////////////////////////

// Desynced is created for the version 1.2.0.2 of Assault Cube. Using a different version may break the offsets!

// Included Libraries
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <Windows.h>
#include "utilities/memory.h"
#include <fstream>
#include <sstream>


// Menu Colors
const std::string red = "\033[31m";
const std::string green = "\033[32m";
const std::string yellow = "\033[33m";
const std::string blue = "\033[34m";
const std::string magenta = "\033[35m";
const std::string cyan = "\033[36m";
const std::string white = "\033[37m";
const std::string reset = "\033[0m";

// 1.2.0.2 Offsets
constexpr auto localPlayer = 0x17E0A8;
constexpr auto EntityListOffset = 0x18AC04;

constexpr auto health = 0xec;
constexpr auto pawoffset = 0x34;
constexpr auto armor = 0xFC;
constexpr auto team = 0x30c;
constexpr auto mtpAmmo = 0x150;
constexpr auto nameOffsetWithinPadding = 0x0225;
constexpr auto xcoroffset = 0x28;
constexpr auto ycoroffset = 0x2c;


// Name Padding
class NamePadding {
public:
    char preNamePadding[549];
    char maxCharactersInName[16];
    char postNamePadding[3609];
};


float Distance3D(float x1, float y1,
    float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}

float CalcAngle(float myX, float myY,
    float ex, float ey, float pyaw)
{
    std::cout << "x:" << myX << "y:" << myY << "ex:" << myX << "ey:" << ey << std::endl;
    float ang;

    float dx = ex - myX;
    float dy = ey - myY;

    std::cout << "x:" << dx << "y:" << dy << std::endl;
   
    ang = atan2f(dy, dx) * (180.0f / 3.14159265f);
    std::cout << "ang:" << ang << std::endl;
    float angleDiff = ang + 90.0;

    


   

    return angleDiff;
}

void LeftMouseDown()
{
    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN; // Press left button
    SendInput(1, &input, sizeof(INPUT));
}

void LeftMouseUp()
{
    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_LEFTUP; // Release left button
    SendInput(1, &input, sizeof(INPUT));
}

// Main Entrypoint
int main() {
    Memory memory{ "ac_client.exe" };
    const auto ModuleBaseAddress = memory.GetModuleAddress("ac_client.exe");

    // De-reference the base & define memory addresses relative to the local player
    const auto localPlayerAddress = memory.Read<std::uintptr_t>(ModuleBaseAddress + localPlayer);
    const auto entityList = memory.Read<std::uintptr_t>(ModuleBaseAddress + EntityListOffset +0);
    const auto healthAddress = localPlayerAddress + health;
    const auto armorAddress = localPlayerAddress + armor;
    const auto mtpAmmoAddress = localPlayerAddress + mtpAmmo;
    const auto paddingAddress = localPlayerAddress + nameOffsetWithinPadding;

  

   
   

    std::string name = memory.Read<NamePadding>(paddingAddress).preNamePadding;

    std::vector<std::string> logo {
        "  _____  ______  _______     ___   _  _____ ______ _____  ",
        " |  __ \\|  ____|/ ____\\ \\   / / \\ | |/ ____|  ____|  __ \\ ",
        " | |  | | |__  | (___  \\ \\_/ /|  \\| | |    | |__  | |  | |",
        " | |  | |  __|  \\___ \\  \\   / | . ` | |    |  __| | |  | |",
        " | |__| | |____ ____) |  | |  | |\\  | |____| |____| |__| |",
        " |_____/|______|_____/   |_|  |_| \\_|\\_____|______|_____/ "
    };

    std::cout << std::endl;
    for (const auto& line : logo) std::cout << cyan << line << reset << std::endl;
    std::cout << std::endl << yellow << "=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << reset << std::endl << std::endl;

    std::cout << "Welcome to desynced, " << magenta << name << "\n" << std::endl;
    std::cout << green << "F1: lock on enemy" << reset << std::endl;


    
    HWND hwnd = FindWindowA(NULL, "AssaultCube"); // example: Notepad
    if (!hwnd) {
        std::cout << "Window not found!" << std::endl;
        return 1;
    }
  
   

    while (true) {
       
        if (GetAsyncKeyState(VK_F1) & 0x8000) { 

            uint32_t playersteam = memory.Read<uint32_t>(localPlayerAddress + 0x30c);

            float px = memory.Read<float>(localPlayerAddress + xcoroffset);
            float py = memory.Read<float>(localPlayerAddress + ycoroffset);
            uintptr_t closestEnemy = 0;
            float closestdist = 10000;
            float ex = 0;
            float ey = 0;

            



            for (int i = 1; i < 12; i++) {
                uintptr_t entityAddress = memory.Read<uintptr_t>(entityList + (0x4 * i));

                uint32_t team = memory.Read<uint32_t>(entityAddress + 0x30c);

                if (team == playersteam) continue;


                float x = memory.Read<float>(entityAddress + xcoroffset);
                float y = memory.Read<float>(entityAddress + ycoroffset);

                    ex = x;
                    ey = y;

                    float playeryaw = memory.Read<float>(localPlayerAddress + pawoffset);

                    float yawDiff = CalcAngle(px, py, ex, ey, playeryaw);




                    memory.Write<float>(localPlayerAddress + pawoffset, yawDiff);
                    LeftMouseDown();
                    Sleep(50); // hold the button for 50 ms
                    LeftMouseUp();
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                

            }
            
           
           
        


        
        }
        else if (GetAsyncKeyState(VK_F2) & 0x8000) {
            PostMessage(hwnd, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(50, 50)); // x=50, y=50 relative to client
            PostMessage(hwnd, WM_LBUTTONUP, 0, MAKELPARAM(50, 50));
        }
      
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return 0;
}

