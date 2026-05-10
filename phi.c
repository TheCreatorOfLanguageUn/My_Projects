#include "phi.h"

HDC hDC;

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
void EnableOpenGL(HWND hWnd, HDC *hDC, HGLRC *hRC);
void DisableOpenGL(HWND hWnd, HDC hDC, HGLRC hRC);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int iCmdShow){
    WNDCLASS wc;
    HWND hWnd;
    HGLRC hRC;
    MSG msg;
    BOOL bQuit = FALSE;
    GLfloat Theta = 0;
    Point Phi = SetPointVar(-0.005, 0.05, SetColorVar(1, 0.5, 0.2));
    Point Ground = SetPointVar(-2, -0.05, SetColorVar(1, 0.5, 0));

    wc.style = CS_OWNDC;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(NULL, IDI_HAND);
    wc.hCursor = LoadCursor(NULL, IDC_HAND);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "Anima";
    RegisterClass(&wc);

    hWnd = CreateWindow("Anima", "Phi", WS_CAPTION|WS_POPUPWINDOW|WS_VISIBLE, 0, 0, 1280, 720, NULL, NULL, hInstance, NULL);
    EnableOpenGL(hWnd, &hDC, &hRC);
    while (!bQuit)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)){
            if (msg.message == WM_QUIT){
                bQuit = TRUE;
            }
            else{
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else{
            glClearColor(0.5, 0, 0, 0.3);
            glClear(GL_COLOR_BUFFER_BIT);
            
			Initialize();
			DrawCircle(SetPointVar(Phi.x+0.005, Phi.y-0.04, Phi.color), 0.01);
			Finish();
			
			Initialize();
			Rotate(Theta);
			DrawRectangle(Phi, SetPointVar(Phi.x+0.01, Phi.y-0.05, Phi.color));
			Finish();

			Initialize();
			DrawRectangle(SetPointVar(Phi.x, Phi.y-0.05, Phi.color), SetPointVar(Phi.x+0.01, Phi.y-0.1, Phi.color));
			Finish();

			Initialize();
			DrawRectangle(Ground, SetPointVar(Ground.x+4, Ground.y-0.1, Ground.color));
			Finish();

            SwapBuffers(hDC);

            Sleep(1);

            if (msg.message == WM_KEYDOWN && msg.wParam == VK_UP) Ground.y -= 0.025;
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_DOWN) Ground.y += 0.025;

			if (msg.message == WM_KEYDOWN && msg.wParam == VK_LEFT) Ground.x += 0.025;
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_RIGHT) Ground.x -= 0.025;
            
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) Theta = 315;
            else Theta = 0;
        }
    }
    DisableOpenGL (hWnd, hDC, hRC);
    DestroyWindow (hWnd);

    return msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam){
    switch (message){
    case WM_CREATE:
        return 0;
    case WM_CLOSE:
        PostQuitMessage(0);
        return 0;

    case WM_DESTROY:
        return 0;

    case WM_KEYDOWN:
        return 0;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
}

void EnableOpenGL(HWND hWnd, HDC *hDC, HGLRC *hRC){
    PIXELFORMATDESCRIPTOR pfd;
    int iFormat;
    
    *hDC = GetDC(hWnd);

    ZeroMemory (&pfd, sizeof(pfd));
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 16;
    pfd.iLayerType = PFD_MAIN_PLANE;
    iFormat = ChoosePixelFormat(*hDC, &pfd);
    SetPixelFormat(*hDC, iFormat, &pfd);
    
    *hRC = wglCreateContext(*hDC);
    wglMakeCurrent(*hDC, *hRC);

}

void DisableOpenGL(HWND hWnd, HDC hDC, HGLRC hRC){
    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(hRC);
    ReleaseDC(hWnd, hDC);
}
