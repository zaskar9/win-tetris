// mainfrm.h : The main window, which draws the board.
//
// Learn Visual C++ 1.0, Lesson 4.

// TODO (step 2): declare CMainFrame, derived from CFrameWnd, with a
// constructor
class CMainFrame : public CFrameWnd
{
public:
    CMainFrame();                   
    
protected:    
    // TODO (step 3): add the brushes, the message map, OnPaint and the
    // drawing helpers for cells and pieces
    CBrush  m_abrPieces[7];     

    // TODO (step 4): add the bitmaps, the font and the remaining helpers
    CBitmap m_bmTitle;
    CBitmap m_bmScore;
    CFont   m_fnArial28;
    
    // TODO (step 5): add the handlers for the menu commands
    void DrawCell(CDC* pDC, int col, int row, CBrush* pBrush);                            
    void DrawPiece(CDC* pDC, int nPiece, int nRot, int col, int row);
    void DrawFrame(CDC* pDC);
    void DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y);
    void DrawScore(CDC* pDC, int nLines, int nPoints, int nLevel);
    
    afx_msg void OnPaint();

    afx_msg void OnNewGame();
    afx_msg void OnExit();
    afx_msg void OnHowToPlay();
    afx_msg void OnAbout();
    
    DECLARE_MESSAGE_MAP()
};    

