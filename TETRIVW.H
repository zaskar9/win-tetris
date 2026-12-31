// tetrivw.h : interface of the CTetrisView class
//
/////////////////////////////////////////////////////////////////////////////

class CTetrisView : public CView
{
protected: // create from serialization only
    CTetrisView();
    DECLARE_DYNCREATE(CTetrisView)

// Attributes
public:
    CTetrisDoc* GetDocument();

// Operations
public:

// Implementation
public:
    virtual ~CTetrisView();
    virtual void OnDraw(CDC* pDC);  // overridden to draw this view
#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

protected:
    enum { ID_TIMER_DROP = 1 };
    
    // Overrides
    virtual void OnInitialUpdate();
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    
    // GDI objects
    CBrush  m_abrPieces[CTetrisDoc::NUM_PIECES];     
    CBitmap m_bmTitle;
    CBitmap m_bmScore;
    CBitmap m_bmGameOver;
    CFont   m_fnArial28;           
    
    // State
    BOOL    m_bGrid;
    BOOL    m_bPaused;
    BOOL    m_bAutoPause;
    CRect   m_rcPiece;
    CBitmap m_bmBoard;
    UINT    m_nInterval;
    COLORREF m_crBoard;
    CBrush  m_brBoard;
    
    // Drawing helpers
    void DrawCell(CDC* pDC, int col, int row, int nPiece);                            
    void DrawFrame(CDC* pDC);                                     
    void DrawGrid(CDC* pDC);
    void DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y);
    void DrawScore(CDC* pDC, int nLines, long nPoints, int nLevel);
    void DrawBoard(CDC* pDC);
    
    // Locator functions
    CRect BoardRect() const;
    CRect CellRect(int col, int row) const;                             
    CRect PieceRect();                                                  
    CRect BitmapRect(CBitmap* pBitmap, int x, int y);
    CRect NumberRect(int i) const;
    
    // High scores
    void EnterHighScore();
    
// Generated message map functions
protected:
    //{{AFX_MSG(CTetrisView)
    afx_msg void OnGameGrid();
    afx_msg void OnUpdateGameGrid(CCmdUI* pCmdUI);
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg void OnTimer(UINT nIDEvent);
    afx_msg void OnGamePause();
    afx_msg void OnUpdateGamePause(CCmdUI* pCmdUI);
    afx_msg void OnKillFocus(CWnd* pNewWnd);
    afx_msg void OnGameOptions();
	afx_msg void OnUpdateFileSave(CCmdUI* pCmdUI);
	//}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in tetrivw.cpp
inline CTetrisDoc* CTetrisView::GetDocument()
   { return (CTetrisDoc*) m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////
