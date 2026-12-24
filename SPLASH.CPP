// splash.cpp : implementation file
//

#include "stdafx.h"
#include "tetris.h"
#include "splash.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSplashDlg dialog

CSplashDlg* CSplashDlg::c_pSplash = NULL;

CSplashDlg::CSplashDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CSplashDlg::IDD, pParent)
{                    
    //{{AFX_DATA_INIT(CSplashDlg)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
    m_bmCopyright.LoadBitmap(IDB_COPYRIGHT);
}

void CSplashDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CSplashDlg)
        // NOTE: the ClassWizard will add DDX and DDV calls here
    //}}AFX_DATA_MAP
}

void CSplashDlg::PostNcDestroy()
{
    c_pSplash = NULL;
    delete this;
}               

BEGIN_MESSAGE_MAP(CSplashDlg, CDialog)
    //{{AFX_MSG_MAP(CSplashDlg)
    ON_WM_PAINT()
    ON_WM_TIMER()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSplashDlg message handlers

BOOL CSplashDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetTimer(1, 10000, NULL);
    return FALSE;
}

void CSplashDlg::OnPaint()
{
    CPaintDC dc(this); // device context for painting
    
    BITMAP bm;
    m_bmCopyright.GetObject(sizeof(bm), &bm);
    
    CDC mdc;
    mdc.CreateCompatibleDC(&dc);
    CBitmap* pbmOld = mdc.SelectObject(&m_bmCopyright);
    dc.BitBlt(0, 0, bm.bmWidth, bm.bmHeight, &mdc, 0, 0, SRCCOPY);
    mdc.SelectObject(pbmOld);        
    
    // Do not call CDialog::OnPaint() for painting messages
}

/////////////////////////////////////////////////////////////////////////////
// Static functions
                   
void CSplashDlg::Show(CWnd* pOwner)
{               
    if (c_pSplash != NULL)
    {
        return;
    }
    CSplashDlg* pSplash = new CSplashDlg();
    if (!pSplash->Create(IDD, pOwner))
    {
        return;
    }
    c_pSplash = pSplash;

    BITMAP bm;
    pSplash->m_bmCopyright.GetObject(sizeof(bm), &bm);
    pSplash->SetWindowPos(NULL, 0, 0, bm.bmWidth, bm.bmHeight,
                          SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    pSplash->CenterWindow(pOwner);
    pSplash->ShowWindow(SW_SHOWNOACTIVATE);
    pOwner->SetActiveWindow();
}

void CSplashDlg::Hide()
{
    if (IsShown())
    {
        c_pSplash->DestroyWindow();
    }
}                   
void CSplashDlg::OnTimer(UINT nIDEvent)
{
    Hide();
}
