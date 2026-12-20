// tetrivw.cpp : implementation of the CTetrisView class
//

#include "stdafx.h"
#include "tetris.h"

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
}

CTetrisView::~CTetrisView()
{
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisView drawing

void CTetrisView::OnDraw(CDC* pDC)
{
    CTetrisDoc* pDoc = GetDocument();
    
    DrawBitmap(pDC, &m_bmTitle, (CLIENT_CX - 360) / 2, 10);
    DrawBitmap(pDC, &m_bmScore, SCORE_X, SCORE_Y);
    DrawFrame(pDC);
    if (m_bGrid)
    {
        DrawGrid(pDC);
    }
    for (int row = 0; row < CTetrisDoc::ROWS; row++) 
    {
        for (int col = 0; col < CTetrisDoc::COLS; col++) 
        {
            BYTE piece = pDoc->GetCell(row, col);
            if (piece != 0) 
            { 
                DrawCell(pDC, col, row, piece);
            }
        }
    }                
    DrawPiece(pDC, pDoc->GetPiece(), pDoc->GetRotation(), 0, 0);
    DrawScore(pDC, 0, 0, 1);
}

void CTetrisView::DrawCell(CDC* pDC, int col, int row, int nPiece)
{
    CRect rect(BOARD_X + col * CELL,
               BOARD_Y + row * CELL,
               BOARD_X + (col + 1) * CELL,
               BOARD_Y + (row + 1) * CELL);
    pDC->FillRect(&rect, &m_abrPieces[nPiece - 1]);
     
    CPen*   cpenOld   = (CPen*)pDC->SelectStockObject(BLACK_PEN);
    CBrush* cbrushOld = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
    rect.InflateRect(-1, -1);
    pDC->Rectangle(rect);
    pDC->SelectObject(cpenOld);
    pDC->SelectObject(cbrushOld);                 
}                                      

void CTetrisView::DrawPiece(CDC* pDC, int nPiece, int nRot, int col, int row)
{   
    CPoint cells[4];
    GetDocument()->GetPieceCells(cells);
    for (int i = 0; i < 4; i++)
    {   
        DrawCell(pDC, cells[i].x, cells[i].y, nPiece);
    }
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
    for (int col = 1; col < CTetrisDoc::COLS; col++)
    {   
        int x = BOARD_X - 1 + col * CELL;
        pDC->MoveTo(x, t);
        pDC->LineTo(x, b);
    }
    for (int row = 0; row < CTetrisDoc::ROWS; row++)
    {
        int y = BOARD_Y + row * CELL;
        pDC->MoveTo(l, y);
        pDC->LineTo(r, y);
    } 
    pDC->SelectObject(cpenOld);
}

void CTetrisView::DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y)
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

void CTetrisView::DrawScore(CDC* pDC, int nLines, int nPoints, int nLevel)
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
 
BOOL CTetrisView::PreCreateWindow(CREATESTRUCT& cs)
{                                  
    cs.style &= ~WS_BORDER;
    cs.lpszClass = AfxRegisterWndClass(0, 
                       AfxGetApp()->LoadStandardCursor(IDC_ARROW), 
                       (HBRUSH)::GetStockObject(BLACK_BRUSH));
    return CView::PreCreateWindow(cs);
}

void CTetrisView::OnGameGrid()
{
    m_bGrid = ~m_bGrid;
    CRect rect(BOARD_X, 
               BOARD_Y, 
               BOARD_X + CTetrisDoc::COLS * CELL, 
               BOARD_Y + CTetrisDoc::ROWS * CELL);
    this->InvalidateRect(rect, TRUE);
}

void CTetrisView::OnUpdateGameGrid(CCmdUI* pCmdUI)
{
    // pCmdUI->SetCheck(m_bGrid);
    pCmdUI->SetText(m_bGrid ? "Hide &Grid\tR" : "Show &Grid\tR");
}
