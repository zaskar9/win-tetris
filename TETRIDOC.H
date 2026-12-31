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
    enum { HINT_ALL = 0, HINT_PIECE = 1, HINT_BOARD = 2 };
    enum { MAX_LEVEL = 10 };
protected:
    BYTE m_aBoard[ROWS][COLS];   // game board stores piece numbers
    int  m_nPiece;               // current piece type
    int  m_nRotation;            // current piece rotation
    int  m_xPos, m_yPos;         // current piece position
    int  m_nLines;               // game stats
    long m_lPoints;                           
    int  m_nLevel;
    BOOL m_bGameOver;            // game over flag
    int  m_nStartLevel;          // starting level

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
    long GetPoints() const
      { return m_lPoints; }
    int GetLevel() const
      { return m_nLevel; }
    BOOL IsGameOver() const
      { return m_bGameOver; }
    int GetStartLevel() const
      { return m_nStartLevel; }
    void SetStartLevel(int nStartLevel)
      { m_nStartLevel = nStartLevel; }
    void Move(int dx, int dy);
    void Rotate();  
    void Drop();     
    UINT GetDropInterval() const;
protected:
    void NewPiece();
    void GetCells(int nRotation, int xPos, int yPos, CPoint aCells[4]) const;
    BOOL Fits(int nRotation, int xPos, int yPos) const;
    void PlacePiece();
    int RemoveLines();
    BOOL IsTopRowTaken() const; 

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
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
