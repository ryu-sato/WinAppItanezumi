# Microsoft Developer Studio Generated NMAKE File, Format Version 4.00
# ** 編集しないでください **

# TARGTYPE "Win32 (x86) Application" 0x0101

!IF "$(CFG)" == ""
CFG=itanezumi - Win32 Release
!MESSAGE 構成が指定されていません。ﾃﾞﾌｫﾙﾄの itanezumi - Win32 Release を設定します。
!ENDIF 

!IF "$(CFG)" != "itanezumi - Win32 Release" && "$(CFG)" !=\
 "itanezumi - Win32 Debug"
!MESSAGE 指定された ﾋﾞﾙﾄﾞ ﾓｰﾄﾞ "$(CFG)" は正しくありません。
!MESSAGE ｺﾏﾝﾄﾞ ﾗｲﾝ上でﾏｸﾛ 'CFG' を定義することによって
!MESSAGE NMAKE 実行時にﾋﾞﾙﾄﾞ ﾓｰﾄﾞを指定できます。例えば:
!MESSAGE 
!MESSAGE NMAKE /f "itanezumi.mak" CFG="itanezumi - Win32 Release"
!MESSAGE 
!MESSAGE 選択可能なﾋﾞﾙﾄﾞ ﾓｰﾄﾞ:
!MESSAGE 
!MESSAGE "itanezumi - Win32 Release" ("Win32 (x86) Application" 用)
!MESSAGE "itanezumi - Win32 Debug" ("Win32 (x86) Application" 用)
!MESSAGE 
!ERROR 無効な構成が指定されています。
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 
################################################################################
# Begin Project
# PROP Target_Last_Scanned "itanezumi - Win32 Release"
RSC=rc.exe
CPP=cl.exe
MTL=mktyplib.exe

!IF  "$(CFG)" == "itanezumi - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
OUTDIR=.\Release
INTDIR=.\Release

ALL : "$(OUTDIR)\itanezumi.exe"

CLEAN : 
	-@erase ".\Release\itanezumi.exe"
	-@erase ".\Release\option.obj"
	-@erase ".\Release\status_wnd.obj"
	-@erase ".\Release\tast_tray.obj"
	-@erase ".\Release\listbox.obj"
	-@erase ".\Release\progress_wnd.obj"
	-@erase ".\Release\edit_data.obj"
	-@erase ".\Release\file.obj"
	-@erase ".\Release\display.obj"
	-@erase ".\Release\itanezumi.res"
	-@erase ".\Release\main_temp.obj"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W3 /GX /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /W3 /GX /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
CPP_PROJ=/nologo /ML /W3 /GX /D "WIN32" /D "NDEBUG" /D "_WINDOWS"\
 /Fp"$(INTDIR)/itanezumi.pch" /YX /Fo"$(INTDIR)/" /c 
CPP_OBJS=.\Release/
CPP_SBRS=
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /win32
MTL_PROJ=/nologo /D "NDEBUG" /win32 
# ADD BASE RSC /l 0x411 /d "NDEBUG"
# ADD RSC /l 0x411 /d "NDEBUG"
RSC_PROJ=/l 0x411 /fo"$(INTDIR)/itanezumi.res" /d "NDEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/itanezumi.bsc" 
BSC32_SBRS=
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:windows /incremental:no\
 /pdb:"$(OUTDIR)/itanezumi.pdb" /machine:I386 /out:"$(OUTDIR)/itanezumi.exe" 
LINK32_OBJS= \
	"$(INTDIR)/option.obj" \
	"$(INTDIR)/status_wnd.obj" \
	"$(INTDIR)/tast_tray.obj" \
	"$(INTDIR)/listbox.obj" \
	"$(INTDIR)/progress_wnd.obj" \
	"$(INTDIR)/edit_data.obj" \
	"$(INTDIR)/file.obj" \
	"$(INTDIR)/display.obj" \
	"$(INTDIR)/main_temp.obj" \
	"$(INTDIR)/itanezumi.res" \
	"..\mhook\Release\mhook.lib" \
	"..\..\Lib\Comctl32.lib"

"$(OUTDIR)\itanezumi.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "itanezumi - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
OUTDIR=.\Debug
INTDIR=.\Debug

ALL : "$(OUTDIR)\itanezumi.exe"

CLEAN : 
	-@erase ".\Debug\vc40.pdb"
	-@erase ".\Debug\vc40.idb"
	-@erase ".\Debug\itanezumi.exe"
	-@erase ".\Debug\tast_tray.obj"
	-@erase ".\Debug\display.obj"
	-@erase ".\Debug\progress_wnd.obj"
	-@erase ".\Debug\listbox.obj"
	-@erase ".\Debug\edit_data.obj"
	-@erase ".\Debug\status_wnd.obj"
	-@erase ".\Debug\option.obj"
	-@erase ".\Debug\file.obj"
	-@erase ".\Debug\itanezumi.res"
	-@erase ".\Debug\main_temp.obj"
	-@erase ".\Debug\itanezumi.ilk"
	-@erase ".\Debug\itanezumi.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /c
CPP_PROJ=/nologo /MLd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /Fp"$(INTDIR)/itanezumi.pch" /YX /Fo"$(INTDIR)/" /Fd"$(INTDIR)/" /c 
CPP_OBJS=.\Debug/
CPP_SBRS=
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /win32
MTL_PROJ=/nologo /D "_DEBUG" /win32 
# ADD BASE RSC /l 0x411 /d "_DEBUG"
# ADD RSC /l 0x411 /d "_DEBUG"
RSC_PROJ=/l 0x411 /fo"$(INTDIR)/itanezumi.res" /d "_DEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/itanezumi.bsc" 
BSC32_SBRS=
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:windows /incremental:yes\
 /pdb:"$(OUTDIR)/itanezumi.pdb" /debug /machine:I386\
 /out:"$(OUTDIR)/itanezumi.exe" 
LINK32_OBJS= \
	"$(INTDIR)/tast_tray.obj" \
	"$(INTDIR)/display.obj" \
	"$(INTDIR)/progress_wnd.obj" \
	"$(INTDIR)/listbox.obj" \
	"$(INTDIR)/edit_data.obj" \
	"$(INTDIR)/status_wnd.obj" \
	"$(INTDIR)/option.obj" \
	"$(INTDIR)/file.obj" \
	"$(INTDIR)/main_temp.obj" \
	"$(INTDIR)/itanezumi.res" \
	"..\mhook\Release\mhook.lib" \
	"..\..\Lib\Comctl32.lib"

"$(OUTDIR)\itanezumi.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 

.c{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.c{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

################################################################################
# Begin Target

# Name "itanezumi - Win32 Release"
# Name "itanezumi - Win32 Debug"

!IF  "$(CFG)" == "itanezumi - Win32 Release"

!ELSEIF  "$(CFG)" == "itanezumi - Win32 Debug"

!ENDIF 

################################################################################
# Begin Source File

SOURCE=.\file.c
DEP_CPP_FILE_=\
	".\general.h"\
	

"$(INTDIR)\file.obj" : $(SOURCE) $(DEP_CPP_FILE_) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\general.h

!IF  "$(CFG)" == "itanezumi - Win32 Release"

!ELSEIF  "$(CFG)" == "itanezumi - Win32 Debug"

!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\option.c
DEP_CPP_OPTIO=\
	".\general.h"\
	

"$(INTDIR)\option.obj" : $(SOURCE) $(DEP_CPP_OPTIO) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\progress_wnd.c
DEP_CPP_PROGR=\
	".\general.h"\
	

"$(INTDIR)\progress_wnd.obj" : $(SOURCE) $(DEP_CPP_PROGR) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\resource.h

!IF  "$(CFG)" == "itanezumi - Win32 Release"

!ELSEIF  "$(CFG)" == "itanezumi - Win32 Debug"

!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\itanezumi.rc
DEP_RSC_ITANE=\
	".\record.ico"\
	".\play.ico"\
	".\icon1.ico"\
	

"$(INTDIR)\itanezumi.res" : $(SOURCE) $(DEP_RSC_ITANE) "$(INTDIR)"
   $(RSC) $(RSC_PROJ) $(SOURCE)


# End Source File
################################################################################
# Begin Source File

SOURCE=.\tast_tray.c

"$(INTDIR)\tast_tray.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\edit_data.c
DEP_CPP_EDIT_=\
	".\general.h"\
	

"$(INTDIR)\edit_data.obj" : $(SOURCE) $(DEP_CPP_EDIT_) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=\Msdevstd\Lib\Comctl32.lib

!IF  "$(CFG)" == "itanezumi - Win32 Release"

!ELSEIF  "$(CFG)" == "itanezumi - Win32 Debug"

!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\display.c
DEP_CPP_DISPL=\
	".\general.h"\
	

"$(INTDIR)\display.obj" : $(SOURCE) $(DEP_CPP_DISPL) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=\Msdevstd\Projects\mhook\Release\mhook.lib

!IF  "$(CFG)" == "itanezumi - Win32 Release"

!ELSEIF  "$(CFG)" == "itanezumi - Win32 Debug"

!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\listbox.c

"$(INTDIR)\listbox.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\status_wnd.c
DEP_CPP_STATU=\
	".\general.h"\
	

"$(INTDIR)\status_wnd.obj" : $(SOURCE) $(DEP_CPP_STATU) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\main_temp.c
DEP_CPP_MAIN_=\
	".\general.h"\
	

"$(INTDIR)\main_temp.obj" : $(SOURCE) $(DEP_CPP_MAIN_) "$(INTDIR)"


# End Source File
# End Target
# End Project
################################################################################
