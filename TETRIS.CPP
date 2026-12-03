// tetris.cpp : Start version for Lesson 3.
//
// Learn Visual C++ 1.0, Lesson 3.
// This file contains the data of the 1993 MS-DOS original and the
// framework from Lesson 1. Everything else you write yourself, step by
// step, as the lesson describes. Look for the TODO comments.

#include <windows.h>
// TODO (step 6): include the resource header that App Studio writes
#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// Layout, in pixels of the client area

#define CELL        20                          // size of one cell
#define COLS        10                          // width of the board in cells
#define ROWS        15                          // height of the board in cells

#define BOARD_X     40                          // top left corner of the board
#define BOARD_Y     80
#define SCORE_X     (BOARD_X + COLS * CELL + 40)
#define SCORE_Y     BOARD_Y
#define CLIENT_CX   (SCORE_X + 200 + 40)        // size of the client area
#define CLIENT_CY   (BOARD_Y + ROWS * CELL + 40)

/////////////////////////////////////////////////////////////////////////////
// The seven pieces, in the notation of the original: for each of the
// four rotations, four cells as (x, y) digit pairs from 1 to 4.

struct PIECE
{
    char     szRot[4][9];
    COLORREF rgb;
    int      nPoints;
};

static PIECE aPieces[7] =
{
    { { "11122122", "11122122", "11122122", "11122122" }, RGB(192, 192, 192), 10 }, // O
    { { "11122223", "21311222", "11122223", "21311222" }, RGB(  0, 128, 128), 15 }, // S
    { { "13122221", "11212232", "13122221", "11212232" }, RGB(  0,   0, 128), 15 }, // Z
    { { "21311141", "12131114", "21311141", "12131114" }, RGB(128,   0,   0), 17 }, // I
    { { "11122213", "11213122", "21221223", "21122232" }, RGB(128, 128, 128), 12 }, // T
    { { "11121323", "11213112", "11212223", "12223132" }, RGB(  0, 255,   0), 13 }, // L
    { { "21221323", "11122232", "11211213", "11213132" }, RGB(  0, 128,   0), 13 }  // J
};

/////////////////////////////////////////////////////////////////////////////
// A position to draw: '.' is empty, '1' to '7' is a cell of that piece.

static char* aszBoard[ROWS] =
{
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "4.........",
    "4...5...11",
    "4..555.211",
    "466.33227."
};

// The falling piece: an L in its first rotation, near the top.
static int nFallingPiece = 5;
static int nFallingRot   = 0;
static int xFalling      = 4;
static int yFalling      = 2;

/////////////////////////////////////////////////////////////////////////////
// Global objects

static char      szClassName[] = "TetrisLesson3";
static HINSTANCE ghInstance;

// TODO (steps 3, 7 and 8): the brushes, the font and the bitmaps
static HBRUSH aBrushes[7];
static HBITMAP title, score;
static HFONT arial28;


LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam);

/////////////////////////////////////////////////////////////////////////////
// WinMain

int PASCAL WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpszCmdLine, int nCmdShow)
{
    ghInstance = hInstance;

    if (hPrevInstance == NULL)
    {
        WNDCLASS wc;

        wc.style         = 0;
        wc.lpfnWndProc   = MainWndProc;
        wc.cbClsExtra    = 0;
        wc.cbWndExtra    = 0;
        wc.hInstance     = hInstance;
        wc.hIcon         = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TETRIS)); // TODO (step 6)
        wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
        wc.lpszMenuName  = MAKEINTRESOURCE(IDR_MAINMENU);                    // TODO (step 6)
        wc.lpszClassName = szClassName;

        if (!RegisterClass(&wc))
            return FALSE;
    }

    // TODO (step 2): a fixed-size window with a client area of exactly
    // CLIENT_CX by CLIENT_CY pixels
    DWORD dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rect = { 0, 0, CLIENT_CX, CLIENT_CY };
    AdjustWindowRect(&rect, dwStyle, TRUE);
    HWND hwnd = CreateWindow(szClassName,              // window class
                             "Tetris",                 // title
                             dwStyle,                  // style
                             CW_USEDEFAULT,            // x                             
                             CW_USEDEFAULT,            // y
                             rect.right - rect.left,   // width
                             rect.bottom - rect.top,   // height
                             NULL,                     // parent window
                             NULL,                     // menu
                             hInstance,                // owner of the window
                             NULL);                    // creation data
    if (hwnd == NULL)
        return FALSE;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}

/////////////////////////////////////////////////////////////////////////////
// TODO (steps 3, 4, 5, 7 and 8): drawing helpers      

void DrawFrame(HDC hdc)
{                                     
    int l = BOARD_X;
    int t = BOARD_Y;
    int r = BOARD_X + COLS * CELL;
    int b = BOARD_Y + ROWS * CELL;
    HPEN hpenOld = (HPEN)SelectObject(hdc, GetStockObject(WHITE_PEN));
    MoveTo(hdc, l - 1, t); 
    LineTo(hdc, l - 1, b);
    LineTo(hdc, r + 1, b);
    LineTo(hdc, r + 1, t);
    LineTo(hdc, r + 3, t);
    LineTo(hdc, r + 3, b + 2);
    LineTo(hdc, l - 3, b + 2);
    LineTo(hdc, l - 3, t);
    LineTo(hdc, l - 1, t);
    SelectObject(hdc, hpenOld);
}

void DrawCell(HDC hdc, int col, int row, HBRUSH hbr)
{
    RECT rect;
    rect.left   = BOARD_X + col * CELL;
    rect.top    = BOARD_Y + row * CELL;
    rect.right  = rect.left + CELL;
    rect.bottom = rect.top + CELL;
    FillRect(hdc, &rect, hbr);
     
    HPEN hpenOld = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH hbrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, rect.left + 1, rect.top + 1, rect.right - 1, rect.bottom - 1);
    SelectObject(hdc, hpenOld);
    SelectObject(hdc, hbrushOld);                 
}                                      

void DrawPiece(HDC hdc, int nPiece, int nRot, int col, int row)
{   
    const char* psz = aPieces[nPiece].szRot[nRot];
    for (int i = 0; i < 8; i += 2)
    {   
        int dx = psz[i] - '1';
        int dy = psz[i + 1] - '1';
        DrawCell(hdc, col + dx, row + dy, aBrushes[nPiece]);
    }
}                           

void DrawBitmap(HDC hdc, HBITMAP hbm, int x, int y)
{
    BITMAP bm;
    if (!GetObject(hbm, sizeof(bm), &bm))
    {
        return;
    }
    HDC mdc = CreateCompatibleDC(hdc);
    if (mdc == NULL) {
        return;
    }
    HBITMAP bmOld = (HBITMAP)SelectObject(mdc, hbm);
    BitBlt(hdc, x, y, bm.bmWidth, bm.bmHeight, mdc, 0, 0, SRCCOPY);
    SelectObject(mdc, bmOld);        
    DeleteDC(mdc);  
}              

void DrawScore(HDC hdc, int nLines, int nPoints, int nLevel)
{
    char szNum[16];
    HFONT fOld = (HFONT)SelectObject(hdc, arial28);
    SetBkMode(hdc, TRANSPARENT);                   
    SetTextColor(hdc, RGB(0, 0, 0));
    SetTextAlign(hdc, TA_RIGHT | TA_TOP);
    int x = SCORE_X + 200 - 8;
    int y = SCORE_Y + 8;            
    wsprintf(szNum, "%d", nLines);
    TextOut(hdc, x, y, szNum, lstrlen(szNum));
    wsprintf(szNum, "%d", nPoints);
    TextOut(hdc, x, y += 50, szNum, lstrlen(szNum));
    wsprintf(szNum, "%d", nLevel);
    TextOut(hdc, x, y += 50, szNum, lstrlen(szNum));
    SelectObject(hdc, fOld);
}

/////////////////////////////////////////////////////////////////////////////
// MainWndProc

LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam)
{               
    switch (msg)    
    {
    case WM_CREATE:
        {
            // TODO (steps 3, 7 and 8): create the GDI objects
            for (int i = 0; i < 7; i++)
            {
                aBrushes[i] = CreateSolidBrush(aPieces[i].rgb);
            }       
            title = LoadBitmap(ghInstance, MAKEINTRESOURCE(IDB_TITLE));
            score = LoadBitmap(ghInstance, MAKEINTRESOURCE(IDB_SCORE));
            arial28 = CreateFont(-28, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                 ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                                 PROOF_QUALITY, VARIABLE_PITCH, "Arial");
        }
        return 0;

    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            
            // TODO (steps 3, 4, 5, 7 and 8): draw everything 
            DrawBitmap(hdc, title, (CLIENT_CX - 360) / 2, 10);
            DrawBitmap(hdc, score, SCORE_X, SCORE_Y);
            DrawFrame(hdc);
            for (int row = 0; row < ROWS; row++) 
            {
                for (int col = 0; col < COLS; col++) 
                {
                    char c = aszBoard[row][col];
                    if (c != '.') 
                    { 
                        DrawCell(hdc, col, row, aBrushes[c - '1']);
                    }
                }
            }
            DrawPiece(hdc, nFallingPiece, nFallingRot, xFalling, yFalling);
            DrawScore(hdc, 0, 0, 1);
            EndPaint(hwnd, &ps);
        }
        return 0;

    // TODO (step 6): handle the menu commands                               
    case WM_COMMAND:
        switch (wParam)
        {
        case IDM_HOWTOPLAY:
            MessageBox(hwnd, 
                       "- Arrow keys move the piece.\n"
                       "- [SPACE] rotates it.\n"
                       "- [S] toggles the sound on and off.", 
                       "How to Play", MB_OK | MB_ICONINFORMATION);
            return 0;
        case IDM_ABOUT:
            MessageBox(hwnd, 
                       "Professional Tetris for Windows\n"
                       "(c) 1993-2026 by Michael Grossniklaus", 
                       "About Tetris", MB_OK | MB_ICONINFORMATION);
            return 0;
        case IDM_EXIT:
            SendMessage(hwnd, WM_CLOSE, 0, 0);
            return 0;
        }
        return 0;

    case WM_DESTROY:
        {
            // TODO (steps 3, 7 and 8): delete the GDI objects
            for (int i = 0; i < 7; i++) 
            {
                DeleteObject(aBrushes[i]);
            }                                                         
            DeleteObject(title);
            DeleteObject(score);
            DeleteObject(arial28);
        
            PostQuitMessage(0);
        }
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}
