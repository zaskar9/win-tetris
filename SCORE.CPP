// score.cpp : implementation file
//

#include "stdafx.h"

#include "score.h"

IMPLEMENT_SERIAL(CHighScore, CObject, 2)

CHighScore::CHighScore()
{
    m_nLines = 0;
    m_lPoints = 0;
    m_nLevel = 0;
}

CHighScore::CHighScore(const CString& strName, int nLines, long lPoints, int nLevel)
{
    m_strName = strName;
    m_nLines = nLines;
    m_lPoints = lPoints;
    m_nLevel = nLevel;
    m_time = CTime::GetCurrentTime();
}

void CHighScore::Serialize(CArchive& ar)
{
    CObject::Serialize(ar);
    if (ar.IsStoring())
    {
        ar << m_strName << (WORD)m_nLines << m_lPoints << (WORD)m_nLevel << m_time;
    }
    else
    {
        WORD wLines, wLevel;
        ar >> m_strName >> wLines >> m_lPoints >> wLevel >> m_time;
        m_nLines = wLines;
        m_nLevel = wLevel;
    }
}