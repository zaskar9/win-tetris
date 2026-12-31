; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CTetrisView
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "tetris.h"
VbxHeaderFile=tetris.h
VbxImplementationFile=tetris.cpp

ClassCount=10
Class1=CTetrisApp
Class2=CTetrisDoc
Class3=CTetrisView
Class4=CMainFrame
Class5=CAboutDlg

ResourceCount=7
Resource1=IDD_OPTIONS
Resource2=IDD_ABOUTBOX
Class6=CSplashDlg
Resource3=IDD_SPLASH
Resource4=IDD_HOWTOPLAY
Class7=CHowToPlayDlg
Class8=COptionsDlg
Resource5=IDD_NAME
Class9=CNameDlg
Resource6=IDD_HIGHSCORES
Class10=CHighScoreDlg
Resource7=IDR_MAINFRAME

[CLS:CTetrisApp]
Type=0
HeaderFile=tetris.h
ImplementationFile=tetris.cpp
Filter=N
LastObject=ID_GAME_HIGHSCORES

[CLS:CTetrisDoc]
Type=0
HeaderFile=tetridoc.h
ImplementationFile=tetridoc.cpp
Filter=N
LastObject=ID_FILE_SAVE

[CLS:CTetrisView]
Type=0
HeaderFile=tetrivw.h
ImplementationFile=tetrivw.cpp
Filter=C
LastObject=ID_FILE_SAVE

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

[DLG:IDD_HOWTOPLAY]
Type=1
ControlCount=11
Control1=IDOK,button,1342242817
Control2=IDC_KBCOMMANDS,button,1342177287
Control3=IDC_STATIC,static,1342308352
Control4=IDC_STATIC,static,1342308352
Control5=IDC_STATIC,static,1342308352
Control6=IDC_STATIC,static,1342308352
Control7=IDC_STATIC,static,1342308352
Control8=IDC_STATIC,static,1342308352
Control9=IDC_STATIC,static,1342308352
Control10=IDC_STATIC,static,1342308352
Control11=IDC_STATIC,static,1342308352
Class=CHowToPlayDlg

[CLS:CHowToPlayDlg]
Type=0
HeaderFile=howtodlg.h
ImplementationFile=howtodlg.cpp
Filter=D
LastObject=CHowToPlayDlg

[CLS:COptionsDlg]
Type=0
HeaderFile=options.h
ImplementationFile=options.cpp
Filter=D
LastObject=IDC_COLOR

[CLS:CNameDlg]
Type=0
HeaderFile=namedlg.h
ImplementationFile=namedlg.cpp
Filter=D
LastObject=CNameDlg

[CLS:CHighScoreDlg]
Type=0
HeaderFile=hiscore.h
ImplementationFile=hiscore.cpp
Filter=D
LastObject=IDCLEAR

[DLG:IDD_ABOUTBOX]
Type=1
ControlCount=4
Control1=IDOK,button,1342373889
Control2=IDC_PICTURE,static,1342177287
Control3=IDC_STATIC,static,1342308352
Control4=IDC_STATIC,static,1342308352
Class=CAboutDlg

[DLG:IDD_NAME]
Type=1
ControlCount=6
Control1=IDC_STATIC,static,1342308352
Control2=IDC_MESSAGE,static,1342308352
Control3=IDC_STATIC,static,1342308352
Control4=IDC_NAME,edit,1350631552
Control5=IDOK,button,1342242817
Control6=IDCANCEL,button,1342242816
Class=CNameDlg

[DLG:IDD_OPTIONS]
Type=1
ControlCount=9
Control1=IDC_STATIC,static,1342308352
Control2=IDC_START_LEVEL,edit,1350631552
Control3=IDC_GRID,button,1342242819
Control4=IDC_AUTO_PAUSE,button,1342242819
Control5=IDC_STATIC,static,1342308352
Control6=IDC_COLOR,button,1342242816
Control7=IDC_SAMPLE,static,1342308352
Control8=IDOK,button,1342242817
Control9=IDCANCEL,button,1342242816
Class=COptionsDlg

[DLG:IDD_HIGHSCORES]
Type=1
ControlCount=8
Control1=IDC_STATIC,static,1342308352
Control2=IDC_STATIC,static,1342308352
Control3=IDC_STATIC,static,1342308352
Control4=IDC_STATIC,static,1342308352
Control5=IDC_SCORES,listbox,1352728961
Control6=IDOK,button,1342242817
Control7=IDCLEAR,button,1342242816
Control8=IDC_STATIC,static,1342308352
Class=CHighScoreDlg

[ACL:IDR_MAINFRAME]
Type=1
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command3=ID_GAME_PAUSE
Command4=ID_GAME_GRID
Command5=ID_FILE_SAVE
CommandCount=5
Class=CTetrisView

[MNU:IDR_MAINFRAME]
Type=1
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command3=ID_FILE_SAVE
Command4=ID_GAME_PAUSE
Command5=ID_GAME_GRID
Command6=ID_GAME_OPTIONS
Command7=ID_GAME_HIGHSCORES
Command8=ID_APP_EXIT
Command9=ID_HELP_HOWTOPLAY
Command10=ID_APP_ABOUT
CommandCount=10
Class=CTetrisView

