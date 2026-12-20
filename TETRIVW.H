// tetrivw.h : interface of the CTetrisView class
//
/////////////////////////////////////////////////////////////////////////////

class CTetrisView : public CView
{
protected: // GDI objects and state
    CBrush  m_abrPieces[7];     
    CBitmap m_bmTitle;
    CBitmap m_bmScore;
    CFont   m_fnArial28;           
    BOOL    m_bGrid;
    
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
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

protected: // drawing helpers
    void DrawCell(CDC* pDC, int col, int row, int nPiece);                            
    void DrawPiece(CDC* pDC, int nPiece, int nRotation, int col, int row);
    void DrawFrame(CDC* pDC);                                     
    void DrawGrid(CDC* pDC);
    void DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y);
    void DrawScore(CDC* pDC, int nLines, int nPoints, int nLevel);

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
