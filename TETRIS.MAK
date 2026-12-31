# Microsoft Visual C++ generated build script - Do not modify

PROJ = TETRIS
DEBUG = 1
PROGTYPE = 0
CALLER = 
ARGS = 
DLLS = 
D_RCDEFINES = /d_DEBUG
R_RCDEFINES = /dNDEBUG
ORIGIN = MSVC
ORIGIN_VER = 1.00
PROJPATH = C:\TETRIS\
USEMFC = 1
CC = cl
CPP = cl
CXX = cl
CCREATEPCHFLAG = 
CPPCREATEPCHFLAG = /YcSTDAFX.H
CUSEPCHFLAG = 
CPPUSEPCHFLAG = /YuSTDAFX.H
FIRSTC =             
FIRSTCPP = STDAFX.CPP  
RC = rc
CFLAGS_D_WEXE = /nologo /G2 /W3 /Zi /AM /Od /D "_DEBUG" /FR /GA /Fd"TETRIS.PDB" /Fp"TETRIS.PCH" 
CFLAGS_R_WEXE = /nologo /Gs /G2 /W3 /AM /O1 /D "NDEBUG" /FR /GA 
LFLAGS_D_WEXE = /NOLOGO /NOD /PACKC:61440 /STACK:10240 /ALIGN:16 /ONERROR:NOEXE /CO
LFLAGS_R_WEXE = /NOLOGO /NOD /PACKC:61440 /STACK:10240 /ALIGN:16 /ONERROR:NOEXE
LIBS_D_WEXE = mafxcwd oldnames libw mlibcew commdlg olesvr olecli shell 
LIBS_R_WEXE = mafxcw oldnames libw mlibcew commdlg olesvr olecli shell 
RCFLAGS = /nologo /z
RESFLAGS = /nologo /t
RUNFLAGS = 
DEFFILE = TETRIS.DEF
OBJS_EXT = 
LIBS_EXT = 
!if "$(DEBUG)" == "1"
CFLAGS = $(CFLAGS_D_WEXE)
LFLAGS = $(LFLAGS_D_WEXE)
LIBS = $(LIBS_D_WEXE)
MAPFILE = nul
RCDEFINES = $(D_RCDEFINES)
!else
CFLAGS = $(CFLAGS_R_WEXE)
LFLAGS = $(LFLAGS_R_WEXE)
LIBS = $(LIBS_R_WEXE)
MAPFILE = nul
RCDEFINES = $(R_RCDEFINES)
!endif
!if [if exist MSVC.BND del MSVC.BND]
!endif
SBRS = STDAFX.SBR \
		TETRIS.SBR \
		MAINFRM.SBR \
		TETRIDOC.SBR \
		TETRIVW.SBR \
		SPLASH.SBR \
		HOWTODLG.SBR \
		OPTIONS.SBR \
		NAMEDLG.SBR \
		HISCORE.SBR \
		SCORE.SBR


TETRIS_RCDEP = c:\tetris\res\tetris.ico \
	c:\tetris\res\title.bmp \
	c:\tetris\res\score.bmp \
	c:\tetris\res\gameover.bmp \
	c:\tetris\res\copy.bmp \
	c:\tetris\res\tetris.rc2


STDAFX_DEP = c:\tetris\stdafx.h


TETRIS_DEP = c:\tetris\stdafx.h \
	c:\tetris\tetris.h \
	c:\tetris\score.h \
	c:\tetris\mainfrm.h \
	c:\tetris\tetridoc.h \
	c:\tetris\tetrivw.h \
	c:\tetris\splash.h \
	c:\tetris\howtodlg.h \
	c:\tetris\hiscore.h


MAINFRM_DEP = c:\tetris\stdafx.h \
	c:\tetris\tetris.h \
	c:\tetris\score.h \
	c:\tetris\mainfrm.h


TETRIDOC_DEP = c:\tetris\stdafx.h \
	c:\tetris\tetris.h \
	c:\tetris\score.h \
	c:\tetris\tetridoc.h


TETRIVW_DEP = c:\tetris\stdafx.h \
	c:\tetris\tetris.h \
	c:\tetris\score.h \
	c:\tetris\tetridoc.h \
	c:\tetris\tetrivw.h \
	c:\tetris\splash.h \
	c:\tetris\options.h \
	c:\tetris\namedlg.h \
	c:\tetris\hiscore.h


SPLASH_DEP = c:\tetris\stdafx.h \
	c:\tetris\tetris.h \
	c:\tetris\score.h \
	c:\tetris\splash.h


HOWTODLG_DEP = c:\tetris\stdafx.h \
	c:\tetris\tetris.h \
	c:\tetris\score.h \
	c:\tetris\howtodlg.h


OPTIONS_DEP = c:\tetris\stdafx.h \
	c:\tetris\tetris.h \
	c:\tetris\score.h \
	c:\tetris\options.h


NAMEDLG_DEP = c:\tetris\stdafx.h \
	c:\tetris\tetris.h \
	c:\tetris\score.h \
	c:\tetris\namedlg.h


HISCORE_DEP = c:\tetris\stdafx.h \
	c:\tetris\tetris.h \
	c:\tetris\score.h \
	c:\tetris\hiscore.h


SCORE_DEP = c:\tetris\stdafx.h \
	c:\tetris\score.h


all:	$(PROJ).EXE $(PROJ).BSC

TETRIS.RES:	TETRIS.RC $(TETRIS_RCDEP)
	$(RC) $(RCFLAGS) $(RCDEFINES) -r TETRIS.RC

STDAFX.OBJ:	STDAFX.CPP $(STDAFX_DEP)
	$(CPP) $(CFLAGS) $(CPPCREATEPCHFLAG) /c STDAFX.CPP

TETRIS.OBJ:	TETRIS.CPP $(TETRIS_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c TETRIS.CPP

MAINFRM.OBJ:	MAINFRM.CPP $(MAINFRM_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c MAINFRM.CPP

TETRIDOC.OBJ:	TETRIDOC.CPP $(TETRIDOC_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c TETRIDOC.CPP

TETRIVW.OBJ:	TETRIVW.CPP $(TETRIVW_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c TETRIVW.CPP

SPLASH.OBJ:	SPLASH.CPP $(SPLASH_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c SPLASH.CPP

HOWTODLG.OBJ:	HOWTODLG.CPP $(HOWTODLG_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c HOWTODLG.CPP

OPTIONS.OBJ:	OPTIONS.CPP $(OPTIONS_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c OPTIONS.CPP

NAMEDLG.OBJ:	NAMEDLG.CPP $(NAMEDLG_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c NAMEDLG.CPP

HISCORE.OBJ:	HISCORE.CPP $(HISCORE_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c HISCORE.CPP

SCORE.OBJ:	SCORE.CPP $(SCORE_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c SCORE.CPP


$(PROJ).EXE::	TETRIS.RES

$(PROJ).EXE::	STDAFX.OBJ TETRIS.OBJ MAINFRM.OBJ TETRIDOC.OBJ TETRIVW.OBJ SPLASH.OBJ \
	HOWTODLG.OBJ OPTIONS.OBJ NAMEDLG.OBJ HISCORE.OBJ SCORE.OBJ $(OBJS_EXT) $(DEFFILE)
	echo >NUL @<<$(PROJ).CRF
STDAFX.OBJ +
TETRIS.OBJ +
MAINFRM.OBJ +
TETRIDOC.OBJ +
TETRIVW.OBJ +
SPLASH.OBJ +
HOWTODLG.OBJ +
OPTIONS.OBJ +
NAMEDLG.OBJ +
HISCORE.OBJ +
SCORE.OBJ +
$(OBJS_EXT)
$(PROJ).EXE
$(MAPFILE)
c:\msvc\lib\+
c:\msvc\mfc\lib\+
$(LIBS)
$(DEFFILE);
<<
	link $(LFLAGS) @$(PROJ).CRF
	$(RC) $(RESFLAGS) TETRIS.RES $@
	@copy $(PROJ).CRF MSVC.BND

$(PROJ).EXE::	TETRIS.RES
	if not exist MSVC.BND 	$(RC) $(RESFLAGS) TETRIS.RES $@

run: $(PROJ).EXE
	$(PROJ) $(RUNFLAGS)


$(PROJ).BSC: $(SBRS)
	bscmake @<<
/o$@ $(SBRS)
<<
