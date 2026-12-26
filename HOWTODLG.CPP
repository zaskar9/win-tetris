// howtodlg.cpp : implementation file
//

#include "stdafx.h"
#include "tetris.h"
#include "howtodlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHowToPlayDlg dialog

CHowToPlayDlg* CHowToPlayDlg::c_pDlg = NULL;

CHowToPlayDlg::CHowToPlayDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CHowToPlayDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CHowToPlayDlg)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
}

void CHowToPlayDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CHowToPlayDlg)
        // NOTE: the ClassWizard will add DDX and DDV calls here
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHowToPlayDlg, CDialog)
    //{{AFX_MSG_MAP(CHowToPlayDlg)
        // NOTE: the ClassWizard will add message map macros here
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHowToPlayDlg message handlers 

void CHowToPlayDlg::Open()
{   
    if (c_pDlg != NULL)
    {   
        c_pDlg->SetActiveWindow();
        return;
    }
    CHowToPlayDlg* pDlg = new CHowToPlayDlg();
    if (!pDlg->Create(CHowToPlayDlg::IDD, AfxGetApp()->m_pMainWnd))
    {
        return;
    }
    c_pDlg = pDlg;
    pDlg->ShowWindow(SW_SHOW);
}

void CHowToPlayDlg::OnOK()
{
    DestroyWindow();
}

void CHowToPlayDlg::OnCancel()
{
    DestroyWindow();
}

void CHowToPlayDlg::PostNcDestroy()
{
    c_pDlg = NULL;
    delete this;
}
