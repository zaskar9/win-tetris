// howtodlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CHowToPlayDlg dialog

class CHowToPlayDlg : public CDialog
{
// Construction
public:
    CHowToPlayDlg(CWnd* pParent = NULL);    // standard constructor
    static void Open();

// Dialog Data
    //{{AFX_DATA(CHowToPlayDlg)
    enum { IDD = IDD_HOWTOPLAY };
        // NOTE: the ClassWizard will add data members here
    //}}AFX_DATA

// Implementation
protected:
    static CHowToPlayDlg* c_pDlg;
    
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support  
    virtual void OnOK();
    virtual void OnCancel();
    virtual void PostNcDestroy();

    // Generated message map functions
    //{{AFX_MSG(CHowToPlayDlg)
        // NOTE: the ClassWizard will add member functions here
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};
