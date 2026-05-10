#include "main.hpp"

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
    BOOL LorR = FALSE;
    BOOL Particle = FALSE;
    BOOL OnceRed = FALSE;
    RECTANGLE r;
    TRIANGLE t;
    float theta = 0.0f, accel = 0.0f, x = 0.0f, y = 0.0f, dimin = 0.0f, dimin2 = 0.0f, Mx = 0.0f, My = 0.0f;

    wc.style = CS_OWNDC;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon (NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor (NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "Anima";
    RegisterClass(&wc);

    hWnd = CreateWindow("Anima", "Malleus", WS_CAPTION|WS_POPUPWINDOW|WS_VISIBLE, 0, 0, 1000, 1000, NULL, NULL, hInstance, NULL);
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
            glClearColor(0.5f, 0.0f, 0.0f, 0.3f);
            glClear(GL_COLOR_BUFFER_BIT);
			
			if (OnceRed) {
				if (dimin >= 0.04f && dimin2 < 0.29f) {
					dimin2 += 0.01f;
				}
				if (dimin < 0.04f) {
					dimin += 0.01f;
				}
				OnceRed = false;
			}
			
			if (msg.message == WM_KEYDOWN && msg.wParam == VK_UP) {
				My += 0.01f;
			}
			if (msg.message == WM_KEYDOWN && msg.wParam == VK_DOWN) {
				My -= 0.01f;
			}
			if (msg.message == WM_KEYDOWN && msg.wParam == VK_RIGHT) {
				Mx += 0.01f;
			}
			if (msg.message == WM_KEYDOWN && msg.wParam == VK_LEFT) {
				Mx -= 0.01f;
			}
			if (msg.message == WM_KEYDOWN && msg.wParam == VK_RETURN) Mx = My = 0.0f;
			
			Initialize(true, theta);
            t.DrawIt(SetPointVar(-0.05f+Mx, 0.25f+My, SetColorVar(0.9f, 0.9f, 0.9f)), SetPointVar(-0.05f+Mx, 0.3f+My, SetColorVar(0.9f, 0.9f, 0.9f)), SetPointVar(-0.1f+Mx, 0.25f+My, SetColorVar(0.9f, 0.9f, 0.9f)));
            r.DrawIt(SetPointVar(-0.05f+Mx, 0.3f+My, SetColorVar(0.9f, 0.9f, 0.9f)), SetPointVar(0.1f+Mx, 0.25f+My, SetColorVar(0.9f, 0.9f, 0.9f)));
            r.DrawIt(SetPointVar(-0.02f+Mx, 0.25f+My, SetColorVar(0.6f, 0.3f, 0.05f)), SetPointVar(0.04f+Mx, 0.0f+My, SetColorVar(0.6f, 0.3f, 0.05f)));
            Finish();
            Initialize(false);
            r.DrawIt(SetPointVar(0.18f, -0.15f-dimin, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.4f, -0.2f, SetColorVar(0.3f, 0.3f, 0.3f)));
            r.DrawIt(SetPointVar(0.2f, -0.2f-dimin2, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.38f, -0.5f, SetColorVar(0.3f, 0.3f, 0.3f)));
            if (Particle) {
            	t.DrawIt(SetPointVar(0.18f+x, -0.15f+y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.23f+x, -0.15f+y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.18f+x, -0.2f+y, SetColorVar(0.3f, 0.3f, 0.3f)));
            	t.DrawIt(SetPointVar(0.18f-x, -0.15f-y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.23f-x, -0.15f-y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.18f-x, -0.2f-y, SetColorVar(0.3f, 0.3f, 0.3f)));
            	t.DrawIt(SetPointVar(0.18f+x, -0.15f, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.23f+x, -0.15f, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.18f+x, -0.2f, SetColorVar(0.3f, 0.3f, 0.3f)));
            	t.DrawIt(SetPointVar(0.18f-x, -0.15f, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.23f-x, -0.15f, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.18f-x, -0.2f, SetColorVar(0.3f, 0.3f, 0.3f)));
            	t.DrawIt(SetPointVar(0.18f+x, -0.15f-y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.23f+x, -0.15f-y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.18f+x, -0.2f-y, SetColorVar(0.3f, 0.3f, 0.3f)));
            	t.DrawIt(SetPointVar(0.18f-x, -0.15f+y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.23f-x, -0.15f+y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.18f-x, -0.2f+y, SetColorVar(0.3f, 0.3f, 0.3f)));
            	t.DrawIt(SetPointVar(0.18f, -0.15f+y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.23f, -0.15f+y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.18f, -0.2f+y, SetColorVar(0.3f, 0.3f, 0.3f)));
            	t.DrawIt(SetPointVar(0.18f, -0.15f-y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.23f, -0.15f-y, SetColorVar(0.3f, 0.3f, 0.3f)), SetPointVar(0.18f, -0.2f-y, SetColorVar(0.3f, 0.3f, 0.3f)));
			}
            Finish();

            SwapBuffers(hDC);

			if (theta >= 130.0f && !LorR) {
				LorR = true;
				accel = 0.0f;
			}
			else if (theta <= -90.0f && LorR) {
				LorR = false;
				accel = 0.0f;
				Particle = true;
				OnceRed = true;
			}

            if (LorR) {
            	theta -= accel;
			}
			else {
				theta += accel;
			}
			
			if (x > 1.0f && y > 1.0f) {
				Particle = false;
				x = 0.0f;
				y = 0.0f;
			}
			
			accel += 0.1f;
			
			if (Particle) {
				x += 0.015f;
				y += 0.015f;
			}

            Sleep(1);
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
        switch (wParam){
        case VK_ESCAPE:
            PostQuitMessage(0);
            return 0;
        }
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
