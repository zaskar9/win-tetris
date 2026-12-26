// tetris.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "tetris.h"
       
#include "mainfrm.h"
#include "tetridoc.h"
#include "tetrivw.h"
#include "splash.h"
#include "howtodlg.h"
#include "hiscore.h"

#include <stdlib.h>

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp

BEGIN_MESSAGE_MAP(CTetrisApp, CWinApp)
    //{{AFX_MSG_MAP(CTetrisApp)
    ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
    ON_COMMAND(ID_HELP_HOWTOPLAY, OnHelpHowtoplay)
    ON_COMMAND(ID_GAME_HIGHSCORES, OnGameHighscores)
    //}}AFX_MSG_MAP
    // Standard file based document commands
    ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
    ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp construction

CTetrisApp::CTetrisApp()
{
    m_nScores = 0;
    /*
    m_aScores[0].strName = "Michael";
    m_aScores[0].lPoints = 27936;
    m_aScores[0].nLevel = 6;
    m_aScores[0].nLines = 45;
    
    m_aScores[1].strName = "Pascal";
    m_aScores[1].lPoints = 12976;
    m_aScores[1].nLevel = 4;
    m_aScores[1].nLines = 29;
    */
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CTetrisApp object

CTetrisApp NEAR theApp;

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp initialization

BOOL CTetrisApp::InitInstance()
{
    // Standard initialization

    SetDialogBkColor();        // set dialog background color to gray
    LoadStdProfileSettings();  // Load standard INI file options (including MRU)

    // Register document templates

    AddDocTemplate(new CSingleDocTemplate(IDR_MAINFRAME,
            RUNTIME_CLASS(CTetrisDoc),
            RUNTIME_CLASS(CMainFrame),     // main SDI frame window
            RUNTIME_CLASS(CTetrisView)));

    // initialize random numbers
    srand((unsigned)GetTickCount());

    // create a new (empty) document
    OnFileNew();

    // show the splash screen
    CSplashDlg::Show(m_pMainWnd);

    if (m_lpCmdLine[0] != '\0')
    {
    }                         

    return TRUE;
}                    

BOOL CTetrisApp::PreTranslateMessage(MSG* pMsg)
{
    switch (pMsg->message)
    {
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_NCLBUTTONDOWN:
        case WM_NCRBUTTONDOWN:
            if (CSplashDlg::IsShown())
            {
                CSplashDlg::Hide();
                // swallow the message
                return TRUE;
            }
        default:
            return CWinApp::PreTranslateMessage(pMsg);
    }
}

BOOL CTetrisApp::IsHighScore(long lPoints)
{
    return lPoints > 0 && (m_nScores < NUM_SCORES || lPoints > m_aScores[NUM_SCORES - 1].lPoints);
}

int CTetrisApp::AddHighScore(CString strName, int nLines, long lPoints, int nLevel)
{
    int idx = 0;
    // find correct index: m_aScores sorted in descending in lPoints
    while (idx < m_nScores && lPoints < m_aScores[idx].lPoints)
    {
        idx++;
    }
    // this wasn't a high score after all
    if (idx == NUM_SCORES)
    {
        return -1;
    }
    // increate the number of high scores
    if (m_nScores < NUM_SCORES)
    {
        m_nScores++;
    }    
    // shift right from index to second last element
    for (int i = m_nScores - 1; i > idx; i--)
    {
        m_aScores[i] = m_aScores[i - 1];
    }
    // insert the new high score at the index
    m_aScores[idx].strName = strName;
    m_aScores[idx].nLines  = nLines;
    m_aScores[idx].lPoints = lPoints;
    m_aScores[idx].nLevel  = nLevel;
    // update the current player
    m_strName = strName;
    return idx;
}

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
    CAboutDlg();

// Dialog Data
    //{{AFX_DATA(CAboutDlg)
    enum { IDD = IDD_ABOUTBOX };
    //}}AFX_DATA

// Implementation
protected:                                     
    CBitmap m_bmCopyright;
    CRect   m_rcPicture;
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    //{{AFX_MSG(CAboutDlg)
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
    m_bmCopyright.LoadBitmap(IDB_COPYRIGHT);
    //{{AFX_DATA_INIT(CAboutDlg)
    //}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CAboutDlg)
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
    //{{AFX_MSG_MAP(CAboutDlg)
    ON_WM_PAINT()
    ON_WM_LBUTTONUP()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CTetrisApp::OnAppAbout()
{
    CAboutDlg aboutDlg;
    aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp commands

void CTetrisApp::OnHelpHowtoplay()
{
    // AfxMessageBox("- LEFT, RIGHT, and DOWN arrow keys move the piece.\n"
    //               "- SPACE\trotates the piece.\n"
    //               "- P\tpauses the game.\n"
    //               "- R\ttoggles the grid.\n"
    //               "- S\ttoggles the sound on and off.",
    //               MB_OK | MB_ICONINFORMATION);
    CHowToPlayDlg::Open();
}

BOOL CAboutDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
                        
    CWnd* pFrame = GetDlgItem(IDC_PICTURE);                    
    pFrame->GetWindowRect(&m_rcPicture);
    ScreenToClient(&m_rcPicture);
    pFrame->ShowWindow(SW_HIDE);
    
    return TRUE;  // return TRUE  unless you set the focus to a control
}

void CAboutDlg::OnPaint()
{
    CPaintDC dc(this); // device context for painting
    
    BITMAP bm;
    m_bmCopyright.GetObject(sizeof(bm), &bm);
    int x = m_rcPicture.left + (m_rcPicture.Width()  - bm.bmWidth)  / 2;
    int y = m_rcPicture.top  + (m_rcPicture.Height() - bm.bmHeight) / 2;
    
    CDC mdc;
    mdc.CreateCompatibleDC(&dc);
    CBitmap* pbmOld = mdc.SelectObject(&m_bmCopyright);
    dc.BitBlt(x, y, bm.bmWidth, bm.bmHeight, &mdc, 0, 0, SRCCOPY);
    mdc.SelectObject(pbmOld);        
    
    // Do not call CDialog::OnPaint() for painting messages
}

void CAboutDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_rcPicture.PtInRect(point))
    {
        OnOK();
    }
    else
    {
        CDialog::OnLButtonUp(nFlags, point);
    }
}

void CTetrisApp::OnGameHighscores()
{
    CHighScoreDlg dlg;
    dlg.DoModal();    
}
