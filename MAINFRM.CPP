// mainfrm.cpp : The main window, which draws the board.
//
// Learn Visual C++ 1.0, Lesson 4.
// This file contains the data of the 1993 MS-DOS original, as in
// Lesson 3. Everything else you write yourself, step by step, as the
// lesson describes. Look for the TODO comments.

#include <afxwin.h>
#include "resource.h"
#include "mainfrm.h"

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
// CMainFrame

// TODO (step 3): the message map. In step 5, add the menu commands.
BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
    ON_WM_PAINT()                        
//    ON_COMMAND(IDM_NEWGAME, OnNewGame)
    ON_COMMAND(IDM_EXIT, OnExit)
    ON_COMMAND(IDM_HOWTOPLAY, OnHowToPlay)
    ON_COMMAND(IDM_ABOUT, OnAbout)
END_MESSAGE_MAP()

// TODO (step 2): the constructor. It registers a window class with the
// icon and a black background, and creates a window of fixed size with
// the menu. In steps 3 and 4, it also creates the GDI objects.
CMainFrame::CMainFrame()
{   
    for (int i = 0; i < 7; i++)
    {
        m_abrPieces[i].CreateSolidBrush(aPieces[i].rgb);
    }                
    m_bmTitle.LoadBitmap(IDB_TITLE);
    m_bmScore.LoadBitmap(IDB_SCORE);
    m_fnArial28.CreateFont(-28, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                           ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                           PROOF_QUALITY, VARIABLE_PITCH | FF_SWISS, "Arial");

    CWinApp* pApp = AfxGetApp();
    const char* pszClass = AfxRegisterWndClass(0, 
                               pApp->LoadStandardCursor(IDC_ARROW), 
                               (HBRUSH)::GetStockObject(BLACK_BRUSH),
                               pApp->LoadIcon(IDI_TETRIS));
    
    DWORD dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    CRect rect(0, 0, CLIENT_CX, CLIENT_CY);
    ::AdjustWindowRect(rect, dwStyle, TRUE);
    rect.OffsetRect(CW_USEDEFAULT - rect.left, CW_USEDEFAULT - rect.top);
    
    Create(pszClass, "Tetris", dwStyle, rect, NULL,
           MAKEINTRESOURCE(IDR_MAINMENU));
    
}                                                      

// TODO (steps 3 and 4): the drawing helpers

void CMainFrame::DrawCell(CDC* pDC, int col, int row, CBrush* pBrush)
{
    CRect rect(BOARD_X + col * CELL,
               BOARD_Y + row * CELL,
               BOARD_X + (col + 1) * CELL,
               BOARD_Y + (row + 1) * CELL);
    pDC->FillRect(&rect, pBrush);
     
    CPen*   cpenOld   = (CPen*)pDC->SelectStockObject(BLACK_PEN);
    CBrush* cbrushOld = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
    rect.InflateRect(-1, -1);
    pDC->Rectangle(rect);
    pDC->SelectObject(cpenOld);
    pDC->SelectObject(cbrushOld);                 
}                                      

void CMainFrame::DrawPiece(CDC* pDC, int nPiece, int nRot, int col, int row)
{   
    const char* psz = aPieces[nPiece].szRot[nRot];
    for (int i = 0; i < 8; i += 2)
    {   
        int dx = psz[i] - '1';
        int dy = psz[i + 1] - '1';
        DrawCell(pDC, col + dx, row + dy, &m_abrPieces[nPiece]);
    }
}                           

void CMainFrame::DrawFrame(CDC* pDC)
{                                     
    int l = BOARD_X;
    int t = BOARD_Y;
    int r = BOARD_X + COLS * CELL;
    int b = BOARD_Y + ROWS * CELL;
    CPen* cpenOld = (CPen*)pDC->SelectStockObject(WHITE_PEN);
    pDC->MoveTo(l - 1, t); 
    pDC->LineTo(l - 1, b);
    pDC->LineTo(r + 1, b);
    pDC->LineTo(r + 1, t);
    pDC->LineTo(r + 3, t);
    pDC->LineTo(r + 3, b + 2);
    pDC->LineTo(l - 3, b + 2);
    pDC->LineTo(l - 3, t);
    pDC->LineTo(l - 1, t);
    pDC->SelectObject(cpenOld);
}

void CMainFrame::DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y)
{
    BITMAP bm;
    if (!pBitmap->GetObject(sizeof(BITMAP), &bm))
    {
        return;
    }
    CDC mdc;
    mdc.CreateCompatibleDC(pDC);
    CBitmap* pbmOld = mdc.SelectObject(pBitmap);
    pDC->BitBlt(x, y, bm.bmWidth, bm.bmHeight, &mdc, 0, 0, SRCCOPY);
    mdc.SelectObject(pbmOld);        
}              

void CMainFrame::DrawScore(CDC* pDC, int nLines, int nPoints, int nLevel)
{
    char szNum[16];
    CFont* pfnOld = pDC->SelectObject(&m_fnArial28);
    pDC->SetBkMode(TRANSPARENT);                   
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetTextAlign(TA_RIGHT | TA_TOP);
    int x = SCORE_X + 200 - 8;
    int y = SCORE_Y + 8;            
    wsprintf(szNum, "%d", nLines);
    pDC->TextOut(x, y, szNum, lstrlen(szNum));
    wsprintf(szNum, "%d", nPoints);
    pDC->TextOut(x, y += 50, szNum, lstrlen(szNum));
    wsprintf(szNum, "%d", nLevel);
    pDC->TextOut(x, y += 50, szNum, lstrlen(szNum));
    pDC->SelectObject(pfnOld);
}


// TODO (step 3): OnPaint
void CMainFrame::OnPaint()
{
    CPaintDC dc(this);
    DrawBitmap(&dc, &m_bmTitle, (CLIENT_CX - 360) / 2, 10);
    DrawBitmap(&dc, &m_bmScore, SCORE_X, SCORE_Y);
    DrawFrame(&dc);
    for (int row = 0; row < ROWS; row++) 
    {
        for (int col = 0; col < COLS; col++) 
        {
            char c = aszBoard[row][col];
            if (c != '.') 
            { 
                DrawCell(&dc, col, row, &m_abrPieces[c - '1']);
            }
        }
    }                
    DrawPiece(&dc, nFallingPiece, nFallingRot, xFalling, yFalling);
    DrawScore(&dc, 0, 0, 1);
}

// TODO (step 5): the handlers for Exit, How to Play and About
void CMainFrame::OnNewGame()
{
}

void CMainFrame::OnExit()
{              
    SendMessage(WM_CLOSE, 0, 0);
}

void CMainFrame::OnHowToPlay()
{
    MessageBox("- Arrow keys move the piece.\n"
               "- [SPACE] rotates it.\n"
               "- [S] toggles the sound on and off.", 
               "How to Play", MB_OK | MB_ICONINFORMATION);

}

void CMainFrame::OnAbout()
{
    MessageBox("Professional Tetris for Windows\n"
               "(c) 1993-2026 by Michael Grossniklaus", 
               "About Tetris", MB_OK | MB_ICONINFORMATION);
}