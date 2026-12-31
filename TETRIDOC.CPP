// tetridoc.cpp : implementation of the CTetrisDoc class
//

#include "stdafx.h"
#include "tetris.h"
#include <stdlib.h>

#include "tetridoc.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// The rules of the 1993 original: the shape of each piece in its four
// rotations, as (x, y) digit pairs from 1 to 4, and the points it earns.
// The pieces are numbered 1 to 7, in the order of ElementWaehlen.

static const char* aszShapes[CTetrisDoc::NUM_PIECES][4] =
{
    { "11122122", "11122122", "11122122", "11122122" },     // 1: O
    { "11122223", "21311222", "11122223", "21311222" },     // 2: S
    { "13122221", "11212232", "13122221", "11212232" },     // 3: Z
    { "21311141", "12131114", "21311141", "12131114" },     // 4: I
    { "11122213", "11213122", "21221223", "21122232" },     // 5: T
    { "11121323", "11213112", "11212223", "12223132" },     // 6: L
    { "21221323", "11122232", "11211213", "11213132" }      // 7: J
};

static const int anPoints[CTetrisDoc::NUM_PIECES] =
    { 10, 15, 15, 17, 12, 13, 13 };

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc

IMPLEMENT_DYNCREATE(CTetrisDoc, CDocument)

BEGIN_MESSAGE_MAP(CTetrisDoc, CDocument)
    //{{AFX_MSG_MAP(CTetrisDoc)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc construction/destruction

CTetrisDoc::CTetrisDoc()
{
    m_nStartLevel = 1;
}

CTetrisDoc::~CTetrisDoc()
{
}

BOOL CTetrisDoc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;               

    // Empty the board    
    for (int row = 0; row < ROWS; row++) 
    {
        for (int col = 0; col < COLS; col++) 
        {
            m_aBoard[row][col] = 0;
        }
    }
    // Reset the game statistics
    m_nLines = 0;
    m_lPoints = 0;
    m_nLevel = m_nStartLevel;
    m_bGameOver = FALSE;    
    // Chose the first piece at random
    NewPiece();                       

    return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc serialization

static const WORD wSignature = 0x3154;

void CTetrisDoc::Serialize(CArchive& ar)
{
    int row, col;
    if (ar.IsStoring())
    {
        ar << wSignature;
        for (row = 0; row < ROWS; row++)
        {
            for (col = 0; col < COLS; col++)
            {
                ar << m_aBoard[row][col];
            }
        }
        ar << (WORD)m_nPiece 
           << (WORD)m_nRotation 
           << (WORD)m_xPos 
           << (WORD)m_yPos
           << (WORD)m_nLines 
           <<       m_lPoints 
           << (WORD)m_nLevel 
           << (WORD)m_nStartLevel;
    }
    else
    {
        WORD w;
        ar >> w;
        if (w != wSignature)
        {
            AfxThrowArchiveException(CArchiveException::badSchema);
        }
        for (row = 0; row < ROWS; row++)
        {
            for (col = 0; col < COLS; col++)
            {
                ar >> m_aBoard[row][col];
            }
        }
        WORD nPiece, nRotation, xPos, yPos, nLines, nLevel, nStartLevel;
        ar >> nPiece 
           >> nRotation 
           >> xPos 
           >> yPos 
           >> nLines 
           >> m_lPoints 
           >> nLevel
           >> nStartLevel;
        m_nPiece = nPiece;
        m_nRotation = nRotation;
        m_xPos = xPos;
        m_yPos = yPos;
        m_nLines = nLines;
        m_nLevel = nLevel;
        m_nStartLevel = nStartLevel;
        m_bGameOver = FALSE;
    }
}


/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc diagnostics

#ifdef _DEBUG
void CTetrisDoc::AssertValid() const
{
    CDocument::AssertValid();
}

void CTetrisDoc::Dump(CDumpContext& dc) const
{
    CDocument::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc commands

void CTetrisDoc::GetPieceCells(CPoint aCells[4]) const
{                          
    GetCells(m_nRotation, m_xPos, m_yPos, aCells);
}

void CTetrisDoc::NewPiece()
{
    m_nPiece = rand() % NUM_PIECES + 1;
    m_nRotation = 0;
    m_xPos = 4;
    m_yPos = 0;
    if (!Fits(m_nRotation, m_xPos, m_yPos))
    {
        m_bGameOver = TRUE;
    }
}             

void CTetrisDoc::GetCells(int nRotation, int xPos, int yPos, CPoint aCells[4]) const
{
    const char* psz = aszShapes[m_nPiece - 1][nRotation];
    for (int i = 0; i < 4; i++)
    {   
        aCells[i].x = xPos + psz[2 * i] - '1';
        aCells[i].y = yPos + psz[2 * i + 1] - '1';
    }
}

BOOL CTetrisDoc::Fits(int nRotation, int xPos, int yPos) const
{
    CPoint aCells[4];
    GetCells(nRotation, xPos, yPos, aCells);
    for (int i = 0; i < 4; i++)
    {   
        int row = aCells[i].y;
        int col = aCells[i].x;
        if (col < 0 || col >= COLS || row >= ROWS || m_aBoard[row][col] != 0)
        {
            return FALSE;
        }
    }
    return TRUE;
}

void CTetrisDoc::Move(int dx, int dy)
{
    if (!m_bGameOver && Fits(m_nRotation, m_xPos + dx, m_yPos + dy))
    {
        m_xPos += dx;
        m_yPos += dy;
        UpdateAllViews(NULL, HINT_PIECE);
    }
}

void CTetrisDoc::Drop()
{
    if (m_bGameOver)
    {
        return;
    }
    if (Fits(m_nRotation, m_xPos, m_yPos + 1))
    {
        m_yPos++;
        UpdateAllViews(NULL, HINT_PIECE);
    }
    else
    {
        PlacePiece();
        int nLines = RemoveLines();
        m_nLines += nLines;
        m_lPoints += 100 * nLines * m_nLevel + anPoints[m_nPiece - 1];
        int nLevel = m_nStartLevel + m_nLines / 10;
        m_nLevel = nLevel < MAX_LEVEL ? nLevel : MAX_LEVEL;
        if (IsTopRowTaken())
        {
            m_bGameOver = TRUE;
        }
        else
        {
            NewPiece();
        }
        UpdateAllViews(NULL, HINT_BOARD);
    }
}

void CTetrisDoc::Rotate()
{
    int nRotation = (m_nRotation + 1) % 4;
    if (!m_bGameOver && Fits(nRotation, m_xPos, m_yPos))
    {
        m_nRotation = nRotation;
        UpdateAllViews(NULL, HINT_PIECE);
    }
}

void CTetrisDoc::PlacePiece()
{
    CPoint aCells[4];
    GetPieceCells(aCells);
    for (int i = 0; i < 4; i++)
    {
        m_aBoard[aCells[i].y][aCells[i].x] = m_nPiece;
    }
}
                                                      
int CTetrisDoc::RemoveLines()
{                            
    int count = 0;
    for (int row = 0; row < ROWS; row++)
    {
        BOOL complete = TRUE;
        for (int col = 0; col < COLS; col++)
        {
            complete &= (m_aBoard[row][col] != 0);
        }
        if (complete)
        {
            count++;
            for (int up = row; up > 0; up--)
            {
                for (int col = 0; col < COLS; col++)
                {
                    m_aBoard[up][col] = m_aBoard[up - 1][col];
                }
            }
            for (int col = 0; col < COLS; col++)
            {
                m_aBoard[0][col] = 0;
            }    
        }
    }
    return count;
}                                           

BOOL CTetrisDoc::IsTopRowTaken() const
{
    for (int col = 0; col < COLS; col++)
    {
        if (m_aBoard[0][col] != 0)
        {
            return TRUE;
        }
    }
    return FALSE;
}

UINT CTetrisDoc::GetDropInterval() const
{
    return (12 - m_nLevel) * 55;
}
