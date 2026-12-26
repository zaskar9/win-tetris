// options.cpp : implementation file
//

#include "stdafx.h"
#include "tetris.h"
#include "options.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COptionsDlg dialog

COptionsDlg::COptionsDlg(CWnd* pParent /*=NULL*/)
    : CDialog(COptionsDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(COptionsDlg)
    m_nStartLevel = 0;
    m_bAutoPause = FALSE;
    m_bGrid = FALSE;
    //}}AFX_DATA_INIT
    m_crBoard = RGB(0, 0, 0);
}

void COptionsDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(COptionsDlg)
    DDX_Text(pDX, IDC_START_LEVEL, m_nStartLevel);
    DDV_MinMaxInt(pDX, m_nStartLevel, 1, 10);
    DDX_Check(pDX, IDC_AUTO_PAUSE, m_bAutoPause);
    DDX_Check(pDX, IDC_GRID, m_bGrid);
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(COptionsDlg, CDialog)
    //{{AFX_MSG_MAP(COptionsDlg)
    ON_WM_CTLCOLOR()
    ON_BN_CLICKED(IDC_COLOR, OnClickedColor)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COptionsDlg message handlers

void COptionsDlg::OnClickedColor()
{
    CColorDialog dlg(m_crBoard, CC_RGBINIT, this);
    if (dlg.DoModal() == IDOK)
    {
        CClientDC dc(this);
        m_crBoard = dc.GetNearestColor(dlg.GetColor());
        m_brSample.DeleteObject();
        m_brSample.CreateSolidBrush(m_crBoard);
        CWnd* pSample = GetDlgItem(IDC_SAMPLE);
        pSample->Invalidate(FALSE);
    }    
}

BOOL COptionsDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    m_brSample.CreateSolidBrush(m_crBoard);
    return TRUE;
}

HBRUSH COptionsDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    if (pWnd->GetDlgCtrlID() == IDC_SAMPLE)
    {
        return (HBRUSH)m_brSample.GetSafeHandle();
    }
    return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}
