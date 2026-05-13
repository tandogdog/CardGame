#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include "cocos2d.h"
#include "AppDelegate.h"

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                      LPWSTR lpCmdLine, int nCmdShow) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    AppDelegate app;
    return cocos2d::Application::getInstance()->run();
}
