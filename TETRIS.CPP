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
    
    // load high scores
    LoadScores();

    // create a new (empty) document
    OnFileNew();

    // show the splash screen
    CSplashDlg::Show(m_pMainWnd);

    if (m_lpCmdLine[0] != '\0')
    {
    }                         

    return TRUE;
}                  

int CTetrisApp::ExitInstance()
{
    RemoveScores();
    return CWinApp::ExitInstance();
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
    return lPoints > 0 && (GetScoreCount() < NUM_SCORES || lPoints > GetScore(NUM_SCORES - 1)->m_lPoints);
}

int CTetrisApp::AddHighScore(CString strName, int nLines, long lPoints, int nLevel)
{
    int idx = 0;
    // find correct index: m_aScores sorted in descending in lPoints
    while (idx < GetScoreCount() && lPoints < GetScore(idx)->m_lPoints)
    {
        idx++;
    }
    // this wasn't a high score after all
    if (idx == NUM_SCORES)
    {
        return -1;
    }
    // insert the new high score at the index
    CHighScore* score = new CHighScore(strName, nLines, lPoints, nLevel);
    m_aScores.InsertAt(idx, score);
    if (m_aScores.GetSize() > NUM_SCORES)
    {
        delete m_aScores[NUM_SCORES];
        m_aScores.RemoveAt(NUM_SCORES);
    }
    SaveScores();
    // update the current player
    m_strName = strName;
    return idx;
}

void CTetrisApp::ClearScores()
{
    RemoveScores();
    SaveScores();
}    

void CTetrisApp::RemoveScores()
{
    for (int i = 0; i < GetScoreCount(); i++)
    {
        delete m_aScores[i];
    }
    m_aScores.RemoveAll();
}

void CTetrisApp::LoadScores()
{
    CString strPath = GetScoreFile();
    CFile file;
    CFileException fe;
    if (file.Open(strPath, CFile::modeRead | CFile::shareDenyWrite, &fe))
    {
        CArchive ar(&file, CArchive::load | CArchive::bNoFlushOnDelete);
        TRY
        {
            m_aScores.Serialize(ar);
            ar.Close();
            file.Close();
        }
        CATCH_ALL(e)
        {
            file.Abort();
            RemoveScores();
            AfxMessageBox("The high scores table cannot be loaded.", 
                          MB_OK | MB_ICONEXCLAMATION);
        }
        END_CATCH_ALL
    }
}                                  

void CTetrisApp::SaveScores()
{                  
    CString strPath = GetScoreFile();
    CString strTemp = strPath.Left(strPath.ReverseFind('.') + 1) + "$$$";
    CFile file;
    CFileException fe;
    if (!file.Open(strTemp, CFile::modeCreate | CFile::modeWrite | 
                   CFile::shareExclusive, &fe))
    {    
        AfxMessageBox("The high scores table cannot be saved.", 
                      MB_OK | MB_ICONEXCLAMATION);
        return;
    }
    CArchive ar(&file, CArchive::store | CArchive::bNoFlushOnDelete);
    TRY
    {
        m_aScores.Serialize(ar);
        ar.Close();
        file.Close();
        CFileStatus status;
        if (CFile::GetStatus(strPath, status))
        {
            CFile::Remove(strPath);
        }
        CFile::Rename(strTemp, strPath);
    }
    CATCH_ALL(e)
    {
        file.Abort();
        AfxMessageBox("The high scores table cannot be saved.",
                      MB_OK | MB_ICONEXCLAMATION);
    }
    END_CATCH_ALL
}

CString CTetrisApp::GetScoreFile() const
{
    char szPath[_MAX_PATH];
    GetModuleFileName(AfxGetApp()->m_hInstance, szPath, sizeof(szPath));
    CString strPath = szPath;
    return strPath.Left(strPath.ReverseFind('.') + 1) + "SCO"; 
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
