; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CTetrisApp
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "tetris.h"
VbxHeaderFile=tetris.h
VbxImplementationFile=tetris.cpp

ClassCount=5
Class1=CTetrisApp
Class2=CTetrisDoc
Class3=CTetrisView
Class4=CMainFrame
Class5=CAboutDlg

ResourceCount=2
Resource1=IDD_ABOUTBOX
Resource2=IDR_MAINFRAME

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

[DLG:IDD_ABOUTBOX]
Type=1
ControlCount=4
Control1=-1,static,1342177283
Control2=-1,static,1342308352
Control3=-1,static,1342308352
Control4=IDOK,button,1342373889
Class=CAboutDlg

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

