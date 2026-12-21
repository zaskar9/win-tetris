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
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
    // virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
    // void InvalidateLogical(CRect rect, BOOL bErase = TRUE);
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    
    // GDI objects
    CBrush  m_abrPieces[CTetrisDoc::NUM_PIECES];     
    CBitmap m_bmTitle;
    CBitmap m_bmScore;
    CFont   m_fnArial28;           
    
    // State
    BOOL    m_bGrid;
    CRect   m_rcPiece;
    CBitmap m_bmBoard;
    
    // Drawing helpers
    void DrawCell(CDC* pDC, int col, int row, int nPiece);                            
    void DrawFrame(CDC* pDC);                                     
    void DrawGrid(CDC* pDC);
    void DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y);
    void DrawScore(CDC* pDC, int nLines, int nPoints, int nLevel);
    void DrawBoard(CDC* pDC);
    
    // Locator functions
    CRect BoardRect() const;
    CRect CellRect(int col, int row) const;                             
    CRect PieceRect();                                                  
    CRect BitmapRect(CBitmap* pBitmap, int x, int y);
    
// Generated message map functions
protected:
    //{{AFX_MSG(CTetrisView)
    afx_msg void OnGameGrid();
    afx_msg void OnUpdateGameGrid(CCmdUI* pCmdUI);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in tetrivw.cpp
inline CTetrisDoc* CTetrisView::GetDocument()
   { return (CTetrisDoc*) m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////
