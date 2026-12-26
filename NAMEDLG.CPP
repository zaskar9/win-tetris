// namedlg.cpp : implementation file
//

#include "stdafx.h"
#include "tetris.h"
#include "namedlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

static void DDV_NotEmpty(CDataExchange* pDX, CString text)
{
    if (pDX->m_bSaveAndValidate && text.IsEmpty())
    {
        AfxMessageBox("Name cannot be empty.", MB_OK | MB_ICONEXCLAMATION);
        pDX->Fail();
    }
    
}


/////////////////////////////////////////////////////////////////////////////
// CNameDlg dialog

CNameDlg::CNameDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CNameDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CNameDlg)
    m_strName = "";
    //}}AFX_DATA_INIT
}

void CNameDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CNameDlg)
    DDX_Text(pDX, IDC_NAME, m_strName);
    DDV_MaxChars(pDX, m_strName, 20);
    //}}AFX_DATA_MAP
    DDV_NotEmpty(pDX, m_strName);
}

BEGIN_MESSAGE_MAP(CNameDlg, CDialog)
    //{{AFX_MSG_MAP(CNameDlg)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNameDlg message handlers

BOOL CNameDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    
    char szMsg[50];
    wsprintf(szMsg, "%ld points: a place among the best!", m_lPoints);
    SetDlgItemText(IDC_MESSAGE, szMsg);

    
    return TRUE;  // return TRUE  unless you set the focus to a control
}
