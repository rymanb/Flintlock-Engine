#include <string>
#include <windows.h>

int main(int argc, char* argv[])
{
    FreeConsole();
    
    std::string str = "CreateDll.bat " + std::string(argv[1]);
    WinExec(str.c_str(), SW_HIDE);

    return 0;
}