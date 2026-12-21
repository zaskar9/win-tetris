// tetrivw.cpp : implementation of the CTetrisView class
//

#include "stdafx.h"
#include "tetris.h"        
#include <stdlib.h>

#include "tetridoc.h"
#include "tetrivw.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// The colour of each piece, 1 to 7. Which piece is where is the
// document's business; how it looks is the view's.

static COLORREF argbPiece[CTetrisDoc::NUM_PIECES] =
{
    RGB(192, 192, 192),     // 1: O, light grey
    RGB(  0, 128, 128),     // 2: S, cyan
    RGB(  0,   0, 128),     // 3: Z, blue
    RGB(128,   0,   0),     // 4: I, red
    RGB(128, 128, 128),     // 5: T, dark grey
    RGB(  0, 255,   0),     // 6: L, light green
    RGB(  0, 128,   0)      // 7: J, green
};

/////////////////////////////////////////////////////////////////////////////
// CTetrisView

IMPLEMENT_DYNCREATE(CTetrisView, CView)

BEGIN_MESSAGE_MAP(CTetrisView, CView)
    //{{AFX_MSG_MAP(CTetrisView)
    ON_COMMAND(ID_GAME_GRID, OnGameGrid)
    ON_UPDATE_COMMAND_UI(ID_GAME_GRID, OnUpdateGameGrid)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTetrisView construction/destruction

CTetrisView::CTetrisView()
{
    for (int i = 0; i < 7; i++)
    {
        m_abrPieces[i].CreateSolidBrush(argbPiece[i]);
    }                
    m_bmTitle.LoadBitmap(IDB_TITLE);
    m_bmScore.LoadBitmap(IDB_SCORE);
    m_fnArial28.CreateFont(-28, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                           ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                           PROOF_QUALITY, VARIABLE_PITCH | FF_SWISS, "Arial");
    m_bGrid = FALSE;   
    m_rcPiece.SetRectEmpty();                    
}

CTetrisView::~CTetrisView()
{
}

BOOL CTetrisView::PreCreateWindow(CREATESTRUCT& cs)
{                                  
    cs.style &= ~WS_BORDER;
    cs.lpszClass = AfxRegisterWndClass(0, // CS_HREDRAW | CS_VREDRAW, 
                       AfxGetApp()->LoadStandardCursor(IDC_ARROW), 
                       (HBRUSH)::GetStockObject(BLACK_BRUSH));
    return CView::PreCreateWindow(cs);
}

void CTetrisView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint)
{
    switch (lHint)
    {
        case CTetrisDoc::HINT_PIECE: 
                InvalidateRect(m_rcPiece, FALSE); 
                // InvalidateLogical(m_rcPiece, FALSE);
                m_rcPiece = PieceRect();
                InvalidateRect(m_rcPiece, FALSE);
                // InvalidateLogical(m_rcPiece, FALSE);
                break;
        default:
                m_rcPiece = PieceRect();
                Invalidate();
    }
}
 
/*
void CTetrisView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo)
{
    CView::OnPrepareDC(pDC, pInfo);
    
    CRect rect;
    GetClientRect(rect);  
    // Check if minimized.
    if (rect.IsRectEmpty())
    {
        return;
    }
    pDC->SetMapMode(MM_ANISOTROPIC);
    pDC->SetWindowExt(CLIENT_CX, CLIENT_CY);
    pDC->SetViewportExt(rect.Width(), rect.Height());
}
*/

/* 
void CTetrisView::InvalidateLogical(CRect rect, BOOL bErase)
{
    CClientDC dc(this);
    OnPrepareDC(&dc);
    dc.LPtoDP(rect);
    rect.InflateRect(1, 1);
    InvalidateRect(rect, bErase);
}
*/

/////////////////////////////////////////////////////////////////////////////
// CTetrisView drawing

void CTetrisView::OnDraw(CDC* pDC)
{
    CTetrisDoc* pDoc = GetDocument();
    
    CRect rect;
    pDC->GetClipBox(rect);
    CBrush brush(RGB(rand() % 256, rand() % 256, rand() % 256));
    pDC->FillRect(rect, &brush);
    
    DrawBitmap(pDC, &m_bmTitle, (CLIENT_CX - 360) / 2, 10);
    DrawBitmap(pDC, &m_bmScore, SCORE_X, SCORE_Y);
    DrawScore(pDC, 0, 0, 1);
    DrawFrame(pDC);
    DrawBoard(pDC);
}                             

void CTetrisView::DrawCell(CDC* pDC, int col, int row, int nPiece)
{
    CRect rect = CellRect(col, row);
    pDC->FillRect(&rect, &m_abrPieces[nPiece - 1]);
     
    CPen*   cpenOld   = (CPen*)pDC->SelectStockObject(BLACK_PEN);
    CBrush* cbrushOld = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
    rect.InflateRect(-1, -1);
    pDC->Rectangle(rect);
    pDC->SelectObject(cpenOld);
    pDC->SelectObject(cbrushOld);                 
}                                      

void CTetrisView::DrawFrame(CDC* pDC)
{                                     
    int l = BOARD_X;
    int t = BOARD_Y;
    int r = BOARD_X + CTetrisDoc::COLS * CELL;
    int b = BOARD_Y + CTetrisDoc::ROWS * CELL;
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

void CTetrisView::DrawGrid(CDC* pDC)
{
    int l = BOARD_X;
    int t = BOARD_Y;
    int r = BOARD_X + CTetrisDoc::COLS * CELL;
    int b = BOARD_Y + CTetrisDoc::ROWS * CELL;
    CPen* cpenOld = (CPen*)pDC->SelectStockObject(WHITE_PEN);
    for (int col = 1; col <= CTetrisDoc::COLS; col++)
    {   
        int x = BOARD_X + col * CELL;
        pDC->MoveTo(x, t);
        pDC->LineTo(x, b);
    }
    for (int row = 0; row <= CTetrisDoc::ROWS; row++)
    {
        int y = BOARD_Y + row * CELL;
        pDC->MoveTo(l, y);
        pDC->LineTo(r, y);
    } 
    pDC->SelectObject(cpenOld);
}

void CTetrisView::DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y)
{
    CRect rect = BitmapRect(pBitmap, x, y);
    if (!pDC->RectVisible(rect))
    {
        return;
    }
    CDC mdc;
    mdc.CreateCompatibleDC(pDC);
    CBitmap* pbmOld = mdc.SelectObject(pBitmap);
    pDC->BitBlt(x, y, rect.Width(), rect.Height(), &mdc, 0, 0, SRCCOPY);
    mdc.SelectObject(pbmOld);        
}              

void CTetrisView::DrawScore(CDC* pDC, int nLines, int nPoints, int nLevel)
{
    CFont* pfnOld = pDC->SelectObject(&m_fnArial28);
    pDC->SetBkMode(TRANSPARENT);                   
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetTextAlign(TA_RIGHT | TA_TOP);
    char szNum[16];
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

void CTetrisView::DrawBoard(CDC* pDC)
{
    CRect rect = BoardRect();
    // Do not draw if the board is not visible.
    if (!pDC->RectVisible(rect)) {
        return;
    }
    
    CTetrisDoc* pDoc = GetDocument();
    
    /*
    // Create a device context and bitmap that are compatible with
    // the current screen; select the current and save the old bitmap.
    CDC mdc;
    mdc.CreateCompatibleDC(pDC);
    // Skip board bitmap creation if it already exisits.
    if (m_bmBoard.m_hObject == NULL)
    {
        m_bmBoard.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
    }
    CBitmap* bmOld = (CBitmap*)mdc.SelectObject(&m_bmBoard);

    // Adjust the viewport origin, so that the top left corner of the board
    // aligns with the bitmap's origin.
    mdc.SetViewportOrg(-rect.left, -rect.top);

    // Fill the board rectangle with a black background.
    mdc.PatBlt(rect.left, rect.top, rect.Width(), rect.Height(), BLACKNESS);    
    */
    // Draw the grid, if active.
    if (m_bGrid)
    {
        DrawGrid(pDC);
        // DrawGrid(&mdc);
    }                           
    
    // Draw the cells of the board.
    for (int row = 0; row < CTetrisDoc::ROWS; row++) 
    {
        for (int col = 0; col < CTetrisDoc::COLS; col++) 
        {
            BYTE piece = pDoc->GetCell(row, col);
            if (piece != 0) 
            { 
                DrawCell(pDC, col, row, piece);
                // DrawCell(&mdc, col, row, piece);
            }
        }
    }                              
                
    // Draw the falling piece.
    CPoint cells[4];
    pDoc->GetPieceCells(cells);
    for (int i = 0; i < 4; i++)
    {   
        DrawCell(pDC, cells[i].x, cells[i].y, pDoc->GetPiece());
        // DrawCell(&mdc, cells[i].x, cells[i].y, pDoc->GetPiece());
    }
    /*
    // Copy buffered bitmap.    
    pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &mdc, rect.left, rect.top, SRCCOPY);
    
    // Restore the saved old bitmap.
    mdc.SelectObject(bmOld);
    */
}

/////////////////////////////////////////////////////////////////////////////
// Locator functions

CRect CTetrisView::BoardRect() const
{
    return CRect(BOARD_X, 
                 BOARD_Y, 
                 BOARD_X + CTetrisDoc::COLS * CELL + 1, 
                 BOARD_Y + CTetrisDoc::ROWS * CELL);
}

CRect CTetrisView::CellRect(int col, int row) const
{
    return CRect(BOARD_X + col * CELL,
                 BOARD_Y + row * CELL,
                 BOARD_X + (col + 1) * CELL,
                 BOARD_Y + (row + 1) * CELL);
}                           

CRect CTetrisView::PieceRect()
{
    CPoint cells[4];
    GetDocument()->GetPieceCells(cells);
    CRect rect;
    rect.SetRectEmpty();
    for (int i = 0; i < 4; i++)
    {
        rect |= CellRect(cells[i].x, cells[i].y);
    }
    return rect;    
}

CRect CTetrisView::BitmapRect(CBitmap* pBitmap, int x, int y)
{
    BITMAP bm;
    if (!pBitmap->GetObject(sizeof(BITMAP), &bm))
    {
        return CRect(0, 0, 0, 0);
    }
    return CRect(x, y, x + bm.bmWidth, y + bm.bmHeight);
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisView diagnostics

#ifdef _DEBUG
void CTetrisView::AssertValid() const
{
    CView::AssertValid();
}

void CTetrisView::Dump(CDumpContext& dc) const
{
    CView::Dump(dc);
}

CTetrisDoc* CTetrisView::GetDocument() // non-debug version is inline
{
    ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTetrisDoc)));
    return (CTetrisDoc*) m_pDocument;
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTetrisView message handlers
 
void CTetrisView::OnGameGrid()
{
    m_bGrid = !m_bGrid;
    InvalidateRect(BoardRect(), FALSE);
    // InvalidateLogical(BoardRect(), FALSE);
}

void CTetrisView::OnUpdateGameGrid(CCmdUI* pCmdUI)
{
    // pCmdUI->SetCheck(m_bGrid);
    pCmdUI->SetText(m_bGrid ? "Hide &Grid\tR" : "Show &Grid\tR");
}
