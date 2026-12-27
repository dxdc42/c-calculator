/* Name:    Calculator
 * Purpose: Calculate with simple arithmetic
 * Author:  dxdc42
 */
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "resource.h"

const char g_szClassName[] = "Calculator";
static HBITMAP g_bg = NULL;
static int g_bgW = 0;
static int g_bgH = 0;


LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    static double num1 = 0;
    static char operation = 0;
    static int evaluated = 0;

    switch(msg)
    {
        case WM_COMMAND:
        {
            int id = LOWORD(wParam);
            char display[64];
            char result[64];


            GetWindowText(GetDlgItem(hwnd, 108), display, 64);

            if (id >= 200 && id <= 209) {
                char digit[2];
                if (evaluated) {
                    display[0] = '\0';
                    evaluated = 0;

                }
                digit[0] = (char)('0' + (id - 200));
                digit[1] = '\0';
                if (strlen(display) < 14) {
                    strcat(display, digit);
                }

                SetWindowText(GetDlgItem(hwnd, 108), display);
            }

            else if (id >= 101 && id <= 104) 
            {

                num1 = atof(display);
                if (id == 101) operation = '+';
                if (id == 102) operation = '-';
                if (id == 103) operation = '*';
                if (id == 104) operation = '/';
                SetWindowText(GetDlgItem(hwnd, 108), "");
                evaluated = 0;

            }

            else if (id == 106) {
                double num2 = atof(display);
                double value = 0;
                int hasError = 0;


                if (operation != 0) {
                    switch (operation) {
                        case '+': value = num1 + num2; break;
                        case '-': value = num1 - num2; break;
                        case '*': value = num1 * num2; break;
                        case '/':
                            if (num2 == 0) 
                            {
                                hasError = 1;
                            } else 
                            {
                                value = num1 / num2;
                            }
                            break;
                    }

                    if (hasError) {
                        sprintf(result, "ERROR");
                    } else {
                        sprintf(result, "%.6g", value);
                    }

                    SetWindowText(GetDlgItem(hwnd, 108), result);
                    num1 = 0;
                    operation = 0;
                }
                evaluated = 1;
            }
        }
        break;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            if (g_bg) {
                RECT rc;
                GetClientRect(hwnd, &rc);

                HDC mem = CreateCompatibleDC(hdc);
                HBITMAP old = (HBITMAP)SelectObject(mem, g_bg);
                StretchBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, g_bgW, g_bgH, SRCCOPY);
                SelectObject(mem, old);
                DeleteDC(mem);
            }

            EndPaint(hwnd, &ps);
        }
        break;

        case WM_CLOSE:
            DestroyWindow(hwnd);
        break;

        case WM_DESTROY:
            if (g_bg) {
                DeleteObject(g_bg);
                g_bg = NULL;
            }
            PostQuitMessage(0);
        break;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPSTR lpCmdLine, int nCmdShow)
{
    WNDCLASSEX wc;
    HWND hwnd;
    MSG Msg;

    wc.cbSize        = sizeof(WNDCLASSEX);
    wc.style         = 0;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInstance;
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = g_szClassName;
    wc.hIconSm       = LoadIcon(NULL, IDI_APPLICATION);

    if(!RegisterClassEx(&wc))
    {
        MessageBox(NULL, "Window Registration Failed!", "Error!", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    hwnd = CreateWindowEx(
        WS_EX_CLIENTEDGE, g_szClassName, "Calculator xyzhfhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhh",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 260, 330,
        NULL, NULL, hInstance, NULL);

    if(hwnd == NULL) { return 0; }

    g_bg = (HBITMAP)LoadImage(hInstance, MAKEINTRESOURCE(IDB_BACKGROUND),
        IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);
    if (g_bg) {
        BITMAP bm;
        GetObject(g_bg, sizeof(bm), &bm);
        g_bgW = bm.bmWidth;
        g_bgH = bm.bmHeight;
    }

    CreateWindowEx(WS_EX_CLIENTEDGE, "STATIC", "",
        WS_CHILD | WS_VISIBLE | WS_BORDER | SS_RIGHT,
        25, 15, 190, 30, hwnd, (HMENU)108, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "7",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        25, 60, 40, 30, hwnd, (HMENU)207, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "8",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        75, 60, 40, 30, hwnd, (HMENU)208, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "9",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        125, 60, 40, 30, hwnd, (HMENU)209, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "4",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        25, 100, 40, 30, hwnd, (HMENU)204, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "5",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        75, 100, 40, 30, hwnd, (HMENU)205, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "6",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        125, 100, 40, 30, hwnd, (HMENU)206, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "1",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        25, 140, 40, 30, hwnd, (HMENU)201, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "2",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        75, 140, 40, 30, hwnd, (HMENU)202, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "3",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        125, 140, 40, 30, hwnd, (HMENU)203, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "0",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        25, 180, 140, 30, hwnd, (HMENU)200, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "+",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        175, 60, 40, 30, hwnd, (HMENU)101, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "-",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        175, 100, 40, 30, hwnd, (HMENU)102, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "*",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        175, 140, 40, 30, hwnd, (HMENU)103, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "/",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        175, 180, 40, 30, hwnd, (HMENU)104, hInstance, NULL);

    CreateWindowEx(0, "BUTTON", "=",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        25, 220, 190, 30, hwnd, (HMENU)106, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    while(GetMessage(&Msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&Msg);
        DispatchMessage(&Msg);
    }

    return Msg.wParam;
}