#include <windows.h>
#include <iostream>

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

HWND g_hWnd = NULL;
bool g_bGameIsRunning = true;

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    // register the window class
    const char CLASS_NAME[] = "MinecraftConsolePortClass";

    WNDCLASS wc = { };
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    if (!RegisterClass(&wc))
    {
        MessageBox(NULL, "Fallo al registrar la clase de la ventana.", "Error Fatal", MB_ICONERROR);
        return 0;
    }

	// create the main application window
    g_hWnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "Minecraft: Console Edition (Windows Port)",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        1280, 720,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (g_hWnd == NULL)
    {
        MessageBox(NULL, "Fallo al crear la ventana principal.", "Error Fatal", MB_ICONERROR);
        return 0;
    }

    ShowWindow(g_hWnd, nCmdShow);

    MSG msg = { };
    while (g_bGameIsRunning)
    {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);

            if (msg.message == WM_QUIT)
            {
                g_bGameIsRunning = false;
            }
        }
        if (!g_bGameIsRunning) break;
        Sleep(16);
    }
    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE)
        {
            PostQuitMessage(0);
        }
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}