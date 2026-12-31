// tetris.h : main header file for the TETRIS application
//

#ifndef __AFXWIN_H__
    #error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols
#include "score.h"

/////////////////////////////////////////////////////////////////////////////
// Layout of the window, in pixels of the client area

#define CELL        20                          // size of one cell
#define BOARD_X     40                          // top left corner of the board
#define BOARD_Y     80
#define SCORE_X     (BOARD_X + 10 * CELL + 40)  // the board is 10 cells wide
#define SCORE_Y     BOARD_Y
#define CLIENT_CX   (SCORE_X + 200 + 40)        // size of the client area
#define CLIENT_CY   (BOARD_Y + 15 * CELL + 40)  // the board is 15 cells high
#define GAMEOVER_X  SCORE_X                     // top left corner of 'game over'
#define GAMEOVER_Y  SCORE_Y + 175

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp:
// See tetris.cpp for the implementation of this class
//

class CTetrisApp : public CWinApp
{
public:
    CTetrisApp();

    enum { NUM_SCORES = 10 };
    int GetScoreCount()
      { return m_aScores.GetSize(); }
    const CHighScore* GetScore(int i)
      { return (const CHighScore*)m_aScores[i]; }
    CString GetPlayer()
      { return m_strName; }
    BOOL IsHighScore(long lPoints);
    int AddHighScore(CString strName, int nLines, long lPoints, int nLevel);
    void ClearScores();
    
// Overrides
    virtual BOOL InitInstance();
    virtual int  ExitInstance();
    virtual BOOL PreTranslateMessage(MSG* pMsg);

// Implementation

    //{{AFX_MSG(CTetrisApp)
    afx_msg void OnAppAbout();
    afx_msg void OnHelpHowtoplay();
    afx_msg void OnGameHighscores();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()

protected:
    CObArray m_aScores;
    CString  m_strName;
                      
    void LoadScores();                  
    void SaveScores();
    void RemoveScores();
    CString GetScoreFile() const;
};


/////////////////////////////////////////////////////////////////////////////
