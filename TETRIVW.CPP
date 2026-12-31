// tetrivw.cpp : implementation of the CTetrisView class
//

#include "stdafx.h"
#include "tetris.h"        

#include "tetridoc.h"
#include "tetrivw.h"
#include "splash.h"
#include "options.h"
#include "namedlg.h"        
#include "hiscore.h"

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
    ON_WM_KEYDOWN()
    ON_WM_TIMER()
    ON_COMMAND(ID_GAME_PAUSE, OnGamePause)
    ON_UPDATE_COMMAND_UI(ID_GAME_PAUSE, OnUpdateGamePause)
    ON_WM_KILLFOCUS()
    ON_COMMAND(ID_GAME_OPTIONS, OnGameOptions)
    ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateFileSave)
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
    m_bmGameOver.LoadBitmap(IDB_GAMEOVER);
    m_fnArial28.CreateFont(-28, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                           ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                           PROOF_QUALITY, VARIABLE_PITCH | FF_SWISS, "Arial");
    m_bGrid = FALSE;   
    m_bPaused = FALSE;
    m_bAutoPause = TRUE;
    m_rcPiece.SetRectEmpty();
    m_crBoard = RGB(0, 0, 0);
    m_brBoard.CreateSolidBrush(m_crBoard);
}

CTetrisView::~CTetrisView()
{
}

BOOL CTetrisView::PreCreateWindow(CREATESTRUCT& cs)
{                                  
    cs.style &= ~WS_BORDER;
    cs.lpszClass = AfxRegisterWndClass(0,
                       AfxGetApp()->LoadStandardCursor(IDC_ARROW), 
                       (HBRUSH)::GetStockObject(BLACK_BRUSH));
    return CView::PreCreateWindow(cs);
}

void CTetrisView::OnInitialUpdate()
{
    CView::OnInitialUpdate();
    
    CTetrisDoc* pDoc = GetDocument();
    m_bGrid = FALSE;
    m_bPaused = FALSE;
    m_nInterval = pDoc->GetDropInterval();
    if (!SetTimer(ID_TIMER_DROP, m_nInterval, NULL))
    {
        AfxMessageBox("Windows has no timer left for Tetris."
                      "Close another program and try again.",
                      MB_OK | MB_ICONSTOP);
    }
}

void CTetrisView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint)
{
    switch (lHint)
    {
        case CTetrisDoc::HINT_PIECE: 
            InvalidateRect(m_rcPiece, FALSE); 
            m_rcPiece = PieceRect();
            InvalidateRect(m_rcPiece, FALSE);
            break;
        case CTetrisDoc::HINT_BOARD:
        {
            InvalidateRect(BoardRect(), FALSE);
            for (int i = 0; i < 3; i++)
            {
                InvalidateRect(NumberRect(i), FALSE);
            }
            InvalidateRect(BitmapRect(&m_bmGameOver, GAMEOVER_X, GAMEOVER_Y), FALSE);
            m_rcPiece = PieceRect();
            break;
        }
        default:
            m_rcPiece = PieceRect();
            Invalidate();
    }
}
 
/////////////////////////////////////////////////////////////////////////////
// CTetrisView drawing

void CTetrisView::OnDraw(CDC* pDC)
{
    CTetrisDoc* pDoc = GetDocument();
    
    DrawBitmap(pDC, &m_bmTitle, (CLIENT_CX - 360) / 2, 10);
    DrawBitmap(pDC, &m_bmScore, SCORE_X, SCORE_Y);
    DrawScore(pDC, pDoc->GetLines(), pDoc->GetPoints(), pDoc->GetLevel());
    DrawFrame(pDC);
    DrawBoard(pDC);
    if (pDoc->IsGameOver())
    {
        DrawBitmap(pDC, &m_bmGameOver, GAMEOVER_X, GAMEOVER_Y);
    }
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

void CTetrisView::DrawScore(CDC* pDC, int nLines, long nPoints, int nLevel)
{
    if (!pDC->RectVisible(BitmapRect(&m_bmScore, SCORE_X, SCORE_Y)))
    {
        return;
    }    
    CFont* pfnOld = pDC->SelectObject(&m_fnArial28);
    pDC->SetBkColor(RGB(255, 255, 0));
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetTextAlign(TA_RIGHT | TA_TOP);
    char sz[16];
    long  an[3];
    an[0] = nLines;
    an[1] = nPoints;
    an[2] = nLevel;
    int x = SCORE_X + 200 - 8;
    int y = SCORE_Y + 8;
    for (int i = 0; i < 3; i++)
    {
        wsprintf(sz, "%ld", an[i]);
        pDC->ExtTextOut(x, SCORE_Y + 8 + 50 * i, ETO_OPAQUE, NumberRect(i), sz, lstrlen(sz), NULL);
        y += 50;
    }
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

    // Fill the board rectangle with its background.color
    mdc.FillRect(rect, &m_brBoard);    

    // Draw the grid, if active.
    if (m_bGrid)
    {
        DrawGrid(&mdc);
    }                           
    
    // Draw the cells of the board.
    for (int row = 0; row < CTetrisDoc::ROWS; row++) 
    {
        for (int col = 0; col < CTetrisDoc::COLS; col++) 
        {
            BYTE piece = pDoc->GetCell(row, col);
            if (piece != 0) 
            { 
                DrawCell(&mdc, col, row, piece);
            }
        }
    }                              
                
    // Draw the falling piece.
    CPoint cells[4];
    pDoc->GetPieceCells(cells);
    for (int i = 0; i < 4; i++)
    {   
        DrawCell(&mdc, cells[i].x, cells[i].y, pDoc->GetPiece());
    }
    
    // Copy buffered bitmap.    
    pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &mdc, rect.left, rect.top, SRCCOPY);
    
    // Restore the saved old bitmap.
    mdc.SelectObject(bmOld);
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

CRect CTetrisView::NumberRect(int i) const
{
    return CRect(SCORE_X +  96, SCORE_Y +  4 + 50 * i,
                 SCORE_X + 196, SCORE_Y + 46 + 50 * i);
}      

/////////////////////////////////////////////////////////////////////////////
// High scores

void CTetrisView::EnterHighScore()
{
    CTetrisApp* pApp = (CTetrisApp*)AfxGetApp();
    CTetrisDoc* pDoc = GetDocument();
    
    if (pApp->IsHighScore(pDoc->GetPoints()))
    {        
        UpdateWindow();
        CNameDlg nDlg;
        nDlg.m_lPoints = pDoc->GetPoints();
        nDlg.m_strName = pApp->GetPlayer();
        if (nDlg.DoModal() == IDOK)
        {
            int idx = pApp->AddHighScore(nDlg.m_strName, pDoc->GetLines(), 
                                         pDoc->GetPoints(), pDoc->GetLevel());                                         
            CHighScoreDlg hsDlg;
            hsDlg.m_nSelect = idx;
            hsDlg.DoModal();
        }
    }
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
}

void CTetrisView::OnUpdateGameGrid(CCmdUI* pCmdUI)
{
    pCmdUI->SetText(m_bGrid ? "Hide &Grid\tR" : "Show &Grid\tR");
}

void CTetrisView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    if (m_bPaused)
    {
        CView::OnKeyDown(nChar, nRepCnt, nFlags);
        return;
    }
    CTetrisDoc* pDoc = GetDocument();
    switch (nChar)
    {
        case VK_LEFT:  
            pDoc->Move(-1, 0);
            break;
        case VK_RIGHT: 
            pDoc->Move(1, 0);
            break;            
        case VK_DOWN:
            pDoc->Move(0, 1);
            break;
        case VK_SPACE: 
            pDoc->Rotate(); 
            break;
        default:
            CView::OnKeyDown(nChar, nRepCnt, nFlags);
    }
}

void CTetrisView::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == ID_TIMER_DROP)
    {
        CTetrisDoc* pDoc = GetDocument();
        if (m_bPaused || CSplashDlg::IsShown())
        {
           return;
        }
        pDoc->Drop();
        if (pDoc->IsGameOver())
        {
            KillTimer(ID_TIMER_DROP);
            EnterHighScore();
        }
        else if (m_nInterval != pDoc->GetDropInterval())
        {
            m_nInterval = pDoc->GetDropInterval();
            // No result check as timer replaces the old one
            SetTimer(ID_TIMER_DROP, m_nInterval, NULL);
        }   
    }
    else
    {
        CView::OnTimer(nIDEvent);
    }
}

void CTetrisView::OnGamePause()
{
    CTetrisDoc* pDoc = GetDocument();
    if (pDoc->IsGameOver())
    {
        return;
    }
    m_bPaused = !m_bPaused;
}

void CTetrisView::OnUpdateGamePause(CCmdUI* pCmdUI)
{
    CTetrisDoc* pDoc = GetDocument();
    pCmdUI->Enable(!pDoc->IsGameOver());
    pCmdUI->SetCheck(m_bPaused);    
}

void CTetrisView::OnKillFocus(CWnd* pNewWnd)
{
    CView::OnKillFocus(pNewWnd);
    if (m_bAutoPause && !m_bPaused && !CSplashDlg::IsShown())
    {
        OnGamePause();
    }
}

void CTetrisView::OnGameOptions()
{
    CTetrisDoc* pDoc = GetDocument();
    COptionsDlg dlg;
    dlg.m_nStartLevel = pDoc->GetStartLevel();
    dlg.m_bGrid = m_bGrid;
    dlg.m_bAutoPause = m_bAutoPause;
    dlg.m_crBoard = m_crBoard;
    if (dlg.DoModal() == IDOK)
    {
        pDoc->SetStartLevel(dlg.m_nStartLevel);
        if (m_bGrid != dlg.m_bGrid)
        {
            m_bGrid = dlg.m_bGrid;                           
            InvalidateRect(BoardRect(), FALSE);
        }                   
        m_bAutoPause = dlg.m_bAutoPause;
        if (m_crBoard != dlg.m_crBoard)
        {
            m_crBoard = dlg.m_crBoard;
            m_brBoard.DeleteObject();
            m_brBoard.CreateSolidBrush(m_crBoard);
            InvalidateRect(BoardRect(), FALSE);
        }        
    }
}

void CTetrisView::OnUpdateFileSave(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!GetDocument()->IsGameOver());    
}
