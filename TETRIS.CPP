// tetris.cpp : The application object.
//
// Learn Visual C++ 1.0, Lesson 4.
// You write this file yourself, step by step, as the lesson describes.
// Look for the TODO comments.

#include <afxwin.h>
// #include "resource.h"
#include "tetris.h"

// TODO (step 2): include the header of the main window class
#include "mainfrm.h" 
                   
// TODO (step 1): define the one and only application object
CTetrisApp theApp;

// TODO (step 1): implement InitInstance. It creates the main window,
// shows it, and returns TRUE. In step 2, the window becomes a CMainFrame.
BOOL CTetrisApp::InitInstance()
{
    m_pMainWnd = new CMainFrame();
    m_pMainWnd->ShowWindow(m_nCmdShow);
    m_pMainWnd->UpdateWindow();
    return TRUE;
}                                   