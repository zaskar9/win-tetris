// splash.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSplashDlg dialog

class CSplashDlg : public CDialog
{
// Construction
public:
    CSplashDlg(CWnd* pParent = NULL);   // standard constructor

    static void Show(CWnd* pOwner);
    static void Hide();
    static BOOL IsShown()
      { return c_pSplash != NULL; }
    
// Dialog Data
    //{{AFX_DATA(CSplashDlg)
    enum { IDD = IDD_SPLASH };
        // NOTE: the ClassWizard will add data members here
    //}}AFX_DATA

// Implementation
protected:
    static CSplashDlg* c_pSplash;
    CBitmap m_bmCopyright;

    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual void PostNcDestroy();
                           
    // Generated message map functions
    //{{AFX_MSG(CSplashDlg)
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg void OnTimer(UINT nIDEvent);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};
