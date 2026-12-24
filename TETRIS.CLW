; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CAboutDlg
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "tetris.h"
VbxHeaderFile=tetris.h
VbxImplementationFile=tetris.cpp

ClassCount=6
Class1=CTetrisApp
Class2=CTetrisDoc
Class3=CTetrisView
Class4=CMainFrame
Class5=CAboutDlg

ResourceCount=3
Resource1=IDR_MAINFRAME
Resource2=IDD_ABOUTBOX
Class6=CSplashDlg
Resource3=IDD_SPLASH

[CLS:CTetrisApp]
Type=0
HeaderFile=tetris.h
ImplementationFile=tetris.cpp
Filter=N
LastObject=ID_HELP_HOWTOPLAY

[CLS:CTetrisDoc]
Type=0
HeaderFile=tetridoc.h
ImplementationFile=tetridoc.cpp
Filter=N
LastObject=ID_HELP_HOWTOPLAY

[CLS:CTetrisView]
Type=0
HeaderFile=tetrivw.h
ImplementationFile=tetrivw.cpp
Filter=C
LastObject=ID_APP_ABOUT

[CLS:CMainFrame]
Type=0
HeaderFile=mainfrm.h
ImplementationFile=mainfrm.cpp
Filter=T
LastObject=ID_APP_ABOUT

[CLS:CAboutDlg]
Type=0
HeaderFile=tetris.cpp
ImplementationFile=tetris.cpp
Filter=D
LastObject=CAboutDlg

[MNU:IDR_MAINFRAME]
Type=1
Command1=ID_FILE_NEW
Command2=ID_GAME_PAUSE
Command3=ID_GAME_GRID
Command4=ID_APP_EXIT
Command5=ID_HELP_HOWTOPLAY
Command6=ID_APP_ABOUT
CommandCount=6
Class=CTetrisView

[ACL:IDR_MAINFRAME]
Type=1
Command1=ID_FILE_NEW
Command2=ID_GAME_PAUSE
Command3=ID_GAME_GRID
CommandCount=3
Class=CTetrisView

[DLG:IDD_ABOUTBOX]
Type=1
ControlCount=4
Control1=IDOK,button,1342373889
Control2=IDC_PICTURE,static,1342177287
Control3=IDC_STATIC,static,1342308352
Control4=IDC_STATIC,static,1342308352
Class=CAboutDlg

[CLS:CSplashDlg]
Type=0
HeaderFile=splash.h
ImplementationFile=splash.cpp
Filter=D
LastObject=CSplashDlg

[DLG:IDD_SPLASH]
Type=1
ControlCount=0
Class=CSplashDlg

