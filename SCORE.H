// score.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CHighScore data structure

class CHighScore : public CObject
{
protected:
    CHighScore();
    DECLARE_SERIAL(CHighScore)
    
public:
    CHighScore(const CString& strName, int nLines, long lPoints, int nLevel);

    virtual void Serialize(CArchive& ar);
        
    CString m_strName;
    int     m_nLines;
    long    m_lPoints;
    int     m_nLevel;
    CTime   m_time;
};    
    