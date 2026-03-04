#include <windows.h>
#include <iostream>

// Prototipo de la función que manejará los eventos de la ventana
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// Variables globales para la ventana
HWND g_hWnd = NULL;
bool g_bGameIsRunning = true;

// Punto de entrada nativo de Windows (Reemplaza al main() de Xbox/C++)
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    // 1. Registrar la clase de la ventana
    const wchar_t CLASS_NAME[] = L"MinecraftConsolePortClass";

    WNDCLASS wc = { };
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW); // Cursor por defecto

    if (!RegisterClass(&wc))
    {
        MessageBox(NULL, L"Fallo al registrar la clase de la ventana.", L"Error Fatal", MB_ICONERROR);
        return 0;
    }

    // 2. Crear la ventana (Resolución hardcodeada a 1280x720 como en Xbox)
    g_hWnd = CreateWindowEx(
        0,                              // Estilos extendidos
        CLASS_NAME,                     // Nombre de la clase
        L"Minecraft: Console Edition (Windows Port)", // Título de la ventana
        WS_OVERLAPPEDWINDOW,            // Estilo de la ventana (bordes, botones de cerrar)
        CW_USEDEFAULT, CW_USEDEFAULT,   // Posición X, Y
        1280, 720,                      // Ancho y Alto
        NULL,                           // Ventana padre
        NULL,                           // Menú
        hInstance,                      // Handle de la instancia
        NULL                            // Parámetros adicionales
    );

    if (g_hWnd == NULL)
    {
        MessageBox(NULL, L"Fallo al crear la ventana principal.", L"Error Fatal", MB_ICONERROR);
        return 0;
    }

    // 3. Mostrar la ventana en pantalla
    ShowWindow(g_hWnd, nCmdShow);

    // ==========================================
    // AQUI IRÁ LA INICIALIZACIÓN DEL JUEGO
    // InitD3D(g_hWnd); 
    // pMinecraft = Minecraft::GetInstance();
    // ==========================================

    // 4. El "Main Loop" o Bucle Principal del Juego
    MSG msg = { };
    while (g_bGameIsRunning)
    {
        // Procesar todos los mensajes de Windows (teclado, ratón, cerrar ventana)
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

        // ==========================================
        // AQUI IRÁN LOS "TICKS" DEL JUEGO (Lo que había en tu while(TRUE) de Xbox)
        // InputManager.Tick();
        // pMinecraft->run_middle();
        // RenderManager.Present();
        // ==========================================

        // Pequeño sleep temporal para no quemar la CPU mientras el port está vacío
        Sleep(16); // Aprox 60 FPS
    }

    // ==========================================
    // AQUI IRÁ LA LIMPIEZA DE MEMORIA AL CERRAR
    // app.Uninit();
    // ==========================================

    return 0;
}

// Función que intercepta los eventos del Sistema Operativo
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_CLOSE: // Cuando el usuario le da a la 'X' de la ventana
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY: // Cuando la ventana se destruye físicamente
        PostQuitMessage(0); // Envía la señal WM_QUIT al bucle principal
        return 0;

    case WM_KEYDOWN: // Interceptaremos el teclado aquí más adelante
        if (wParam == VK_ESCAPE) // Si presionas ESC, se cierra
        {
            PostQuitMessage(0);
        }
        return 0;
    }

    // Dejar que Windows maneje los mensajes que no nos interesan
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}