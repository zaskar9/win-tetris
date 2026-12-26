// options.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// COptionsDlg dialog

class COptionsDlg : public CDialog
{
// Construction
public:
    COptionsDlg(CWnd* pParent = NULL);  // standard constructor

// Dialog Data
    //{{AFX_DATA(COptionsDlg)
    enum { IDD = IDD_OPTIONS };
    int     m_nStartLevel;
    BOOL    m_bAutoPause;
    BOOL    m_bGrid;
    //}}AFX_DATA
    COLORREF m_crBoard;
    
// Implementation
protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    CBrush m_brSample;
    
    // Generated message map functions
    //{{AFX_MSG(COptionsDlg)
    virtual BOOL OnInitDialog();
    afx_msg void OnClickedColor();
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};
