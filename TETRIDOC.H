// tetridoc.h : interface of the CTetrisDoc class
//
/////////////////////////////////////////////////////////////////////////////

class CTetrisDoc : public CDocument
{
protected: // create from serialization only
    CTetrisDoc();
    DECLARE_DYNCREATE(CTetrisDoc)

// Attributes
public:
    enum { COLS = 10, ROWS = 15 };
    enum { NUM_PIECES = 7 };
    enum { HINT_ALL = 0, HINT_PIECE = 1 };
protected:
    BYTE m_aBoard[ROWS][COLS];
    int  m_nPiece;
    int  m_nRotation;
    int  m_xPos, m_yPos;
    int  m_nLines, m_nPoints, m_nLevel;

// Operations
public:
    BYTE GetCell(int row, int col) const 
      { return m_aBoard[row][col]; }
    int GetPiece() const 
      { return m_nPiece; }
    void GetPieceCells(CPoint aCells[4]) const;
    int GetRotation() const 
      { return m_nRotation; }                  
    int GetLines() const 
      { return m_nLines; }
    int GetPoints() const
      { return m_nPoints; }
    int  GetLevel() const
      { return m_nLevel; }

// Implementation
public:
    virtual ~CTetrisDoc();
    virtual void Serialize(CArchive& ar);   // overridden for document i/o
#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif
protected:
    virtual BOOL    OnNewDocument();

// Generated message map functions
protected:
    //{{AFX_MSG(CTetrisDoc)
    afx_msg void OnGameNextPiece();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
