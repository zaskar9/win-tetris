// hiscore.cpp : implementation file
//

#include "stdafx.h"
#include "tetris.h"
#include "hiscore.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHighScoreDlg dialog

CHighScoreDlg::CHighScoreDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CHighScoreDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CHighScoreDlg)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
    m_nSelect = -1;
}

void CHighScoreDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CHighScoreDlg)
    DDX_Control(pDX, IDC_SCORES, m_lbScores);
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHighScoreDlg, CDialog)
    //{{AFX_MSG_MAP(CHighScoreDlg)
    ON_BN_CLICKED(IDCLEAR, OnClickedClear)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHighScoreDlg message handlers

BOOL CHighScoreDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    int tabs[5] = { 16, 100, 140, 170, 200 };
    m_lbScores.SetTabStops(5, tabs);
    
    CTetrisApp* pApp = (CTetrisApp*)AfxGetApp();
    
    // deactivate the Clear button and return, if there are no high scores
    if (pApp->GetScoreCount() == 0)
    {
        GetDlgItem(IDCLEAR)->EnableWindow(FALSE);
        return TRUE;
    }    
    
    // populate the list box with the existing high scores
    char sz[80];
    for (int i = 0; i < pApp->GetScoreCount(); i++)
    {
        const CHighScore* pScore = pApp->GetScore(i);
        CString strDate = pScore->m_time.Format("%y-%m-%d");
        wsprintf(sz, "%d.\t%s\t%ld\t%d\t%d\t%s", 
                 i + 1, 
                 (LPCSTR)pScore->m_strName, 
                 pScore->m_lPoints,
                 pScore->m_nLines, 
                 pScore->m_nLevel,
                 (LPCSTR)strDate);
        m_lbScores.AddString(sz);
    }
    
    // select the last high score, if called after name entry
    if (m_nSelect >= 0)
    {
       m_lbScores.SetCurSel(m_nSelect);
    }
    
    return TRUE;
}

void CHighScoreDlg::OnClickedClear()
{
    if (AfxMessageBox("Are you sure that you want to delete all previous high scores?",
                      MB_YESNO | MB_ICONQUESTION) == IDYES)
    {
        ((CTetrisApp*)AfxGetApp())->ClearScores();
        m_lbScores.ResetContent();
        GotoDlgCtrl(GetDlgItem(IDOK));
        GetDlgItem(IDCLEAR)->EnableWindow(FALSE);
    }
}
