/*======================================================================

	Itanezumi

	file.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include "general.h"

/* Functions in this file */

static void FileGetMouseAction (char *, MOUSEACTION *) ;
BOOL        FileCheck          (FILE *) ;
BOOL        FileOpenDlg        (HWND, char *, char *) ;
BOOL        FileSaveDlg        (HWND, char *, char *) ;
BOOL        FileSave           (MOUSEDATA *) ;
BOOL        FileRead           (MOUSEDATA *) ;
void        FileIniSetOption   (HWND, MOUSEDATA *) ;
void        FileIniGetOption   (int *, int *, MOUSEDATA *) ;
BOOL        FileTempSave       (MOUSEDATA *) ;
BOOL        FileTempRead       (int, MOUSEDATA *) ;

static void FilePutData        (FILE *, MOUSEDATA *) ;
static void FileGetData        (FILE *, MOUSEDATA *) ;

/* Static variables */

static OPENFILENAME ofn ;
static char         szIniFilePath[MAX_PATH], szTempFilePath[MAX_PATH] ;

//---- ファイルに保存 ---------------------------------------------------
//
//	FileSave
//
//	引数
//		pmd	:保存するデータ
//
//	戻り値
//		保存の成功・失敗
//
//----------------------------------------------------------------------

BOOL FileSave (MOUSEDATA *pmd)
{
	FILE *file ;

	if ((file = fopen (pmd->szFileName, "w")) == NULL)
		return FALSE ;

	fputs (ITANEZUMI_STAMP, file) ;
	FilePutData (file, pmd) ;

	fclose (file) ;

	return TRUE ;
}

//---- ファイルを読みこむ -----------------------------------------------
//
//	FileRead
//
//	引数
//		pmd	:読み込んだデータの格納先
//
//	戻り値
//		読みこみの成功・失敗
//
//----------------------------------------------------------------------

BOOL FileRead (MOUSEDATA *pmd)
{
	FILE *file ;
	char /**token, */szBuffer[256] ;
//	int  i ;

	if ((file = fopen (pmd->szFileName, "r")) == NULL)
		return FALSE ;

		// 板ネズミ用ファイルか調べる

	fgets (szBuffer, 256, file) ;

	if (strcmp (szBuffer, ITANEZUMI_STAMP) != 0)
		return FALSE ;

	FileGetData (file, pmd) ;

	fclose (file) ;

	return TRUE ;
}

//---- データを要素ごとに分割して格納 ------------------------------------
//
//	FileGetMouseAction
//
//	引数
//		pData	:要素を持つ文字列へのポインタ
//		pmd		:要素の格納先
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void FileGetMouseAction (char *pData, MOUSEACTION *pma)
{
	char *token ;
	int  i ;
	int  *key[] = {&pma->mouse,
				   &pma->pos.x,
				   &pma->pos.y,
				   &pma->time} ;

	token = strtok (pData, ",\n") ;
	for (i = 0; token; i++)
	{
		*key[i] = atoi (token) ;
		token = strtok (NULL, ",\n") ;
	}
}

//---- ファイル操作ダイアログ用データの初期化 ----------------------------
//
//	FileInitalize
//
//	引数
//		なし
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void FileInitalize (void)
{
	static char szFilter[] = "テキスト文章 (*.txt)\0*.txt\0" \
							 "すべてのファイル (*.*)\0*.*\0\0" ;
	char        drive[_MAX_DRIVE] ;
	char        dir[_MAX_DIR] ;
	char        fname[_MAX_FNAME] ;
	char        ext[_MAX_EXT] ;

	ZeroMemory (&ofn, sizeof (OPENFILENAME)) ;
	ofn.lStructSize   = sizeof (OPENFILENAME) ;
	ofn.lpstrFilter   = szFilter ;
	ofn.nMaxFile      = MAX_PATH ;
	ofn.nMaxFileTitle = _MAX_FNAME ;
	ofn.lpstrDefExt   = "txt" ;

	GetModuleFileName (NULL, szIniFilePath, MAX_PATH - 1) ;
	_splitpath (szIniFilePath, drive, dir, fname, ext) ;
	_makepath (szIniFilePath, drive, dir, fname, ".ini") ;
	_makepath (szTempFilePath, drive, dir, fname, ".tmp") ;
}

//---- ”ファイルを開く”ダイアログの表示 --------------------------------
//
//	FileOpenDlg
//
//	引数
//		hWnd		:親ウィンドウハンドル
//		szFileName	:ファイルパスの格納先
//		szFileTitle	:ファイルタイトルの格納先
//
//	戻り値
//		文字列の長さ
//
//----------------------------------------------------------------------

BOOL FileOpenDlg (HWND hWnd, char *szFileName, char *szFileTitle)
{
	ofn.hwndOwner      = hWnd ;
	ofn.lpstrFile      = szFileName ;
	ofn.lpstrFileTitle = szFileTitle ;
	ofn.Flags          = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY ;

	return GetOpenFileName(&ofn) ;
}

//---- ”ファイルを保存”ダイアログの表示 --------------------------------
//
//	FileSaveDlg
//
//	引数
//		hWnd		:親ウィンドウハンドル
//		szFileName	:ファイルパスの格納先
//		szFileTitle	:ファイルタイトルの格納先
//
//	戻り値
//		OK・キャンセル
//
//----------------------------------------------------------------------

BOOL FileSaveDlg (HWND hWnd, char *szFileName, char *szFileTitle)
{
	ofn.hwndOwner      = hWnd ;
	ofn.lpstrFile      = szFileName ;
	ofn.lpstrFileTitle = szFileTitle ;
	ofn.Flags          = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT ;

	return GetSaveFileName(&ofn) ;
}

//---- INIファイルに設定を保存 ------------------------------------------
//
//	FileIniSetOption
//
//	引数
//		hWnd	:メインウィンドウハンドル
//		md		:今回開いているファイルのデータ
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void FileIniSetOption (HWND hWnd, MOUSEDATA md[])
{
	RECT       rect ;
	const char *szData[]  = {"Data1", "Data2", "Data3", "Data4", "Data5"} ;
	char       szBuffer[256] ;
	int        i ;

		// WINDOW

	if (IsWindowVisible (hWnd))
	{
		GetWindowRect (hWnd, &rect) ;

		wsprintf (szBuffer, "%d", rect.left) ;
		WritePrivateProfileString ("WINDOW", "left", szBuffer, szIniFilePath) ;
		wsprintf (szBuffer, "%d", rect.top) ;
		WritePrivateProfileString ("WINDOW", "top", szBuffer, szIniFilePath) ;
	}

		// FILE

	for (i = 0; i < NUMMOUSEDATA; i++)
		WritePrivateProfileString ("FILE", szData[i],
			md[i].szFileName[0] ? md[i].szFileName : NULL, szIniFilePath) ;
}

//---- INIファイルから設定を取得 ----------------------------------------
//
//	FileIniGetOption
//
//	引数
//		lpRect	:ウィンドウの初期位置の格納先
//		md		:前回開いていたファイルのデータの格納先
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void FileIniGetOption (int *x, int *y, MOUSEDATA *md)
{
	const char *szData[]  = {"Data1", "Data2", "Data3", "Data4", "Data5"} ;
	int        i ;

		// WINDOW

	*x = GetPrivateProfileInt ("WINDOW", "left", 0, szIniFilePath) ;
	*y = GetPrivateProfileInt ("WINDOW", "top",  0, szIniFilePath) ;

		// FILE

	for (i = 0; i < NUMMOUSEDATA; i++)
	{
		GetPrivateProfileString ("FILE", szData[i], "", md[i].szFileName,
								 MAX_PATH - 1, szIniFilePath) ;
		GetFileTitle (md[i].szFileName, md[i].szFileTitle, _MAX_FNAME) ;
	}
}

BOOL FileTempSave (MOUSEDATA *md)
{
	MOUSEACTION *pma ;
	OPTION      *popt ;
	FILE *file ;
	char szBuffer[64] ;
	int  i ;

	if ((file = fopen (szTempFilePath, "w")) == NULL)
		return FALSE ;

	fputs (ITANEZUMI_STAMP, file) ;

	for (i = 0 ; i < NUMMOUSEDATA ; i++)
	{
		wsprintf (szBuffer, "DATANUM %d\n", i) ;
		fputs (szBuffer, file) ;

		if (!md[i].szFileName[0])
		{
			popt = &md[i].option ;
			wsprintf (szBuffer, "@%s,%d,%d,%d,%d,%d,%d\n",
					  popt->szComment, popt->bAutoPlay, popt->tmAutoPlay,
					  popt->uAutoPlay, popt->uRecord,
					  popt->uWait,     popt->iExtra) ;
			fputs (szBuffer, file) ;

			for (pma = md[i].ma ; pma != md[i].pmaEnd ; pma++)
			{
				wsprintf (szBuffer, "%d,%d,%d,%d\n",
						  pma->mouse, pma->pos.x, pma->pos.y, pma->time) ;
				fputs (szBuffer, file) ;
			}
		}
	}

	fclose (file) ;

	return TRUE ;
}

BOOL FileTempRead (int iDataNo, MOUSEDATA *pmd)
{
	FILE *file ;
	char szBuffer[64], key[64] ;
	int  no ;

	if ((file = fopen (szTempFilePath, "r")) == NULL)
		return FALSE ;

	while (fgets (szBuffer, 64, file))
	{
		switch (sscanf (szBuffer, "%s%d", &key, &no))
		{
		case 2:
			if (strcmp (key, "DATANUM") == 0 && no == iDataNo)
			{
				FileGetData (file, pmd) ;
				wsprintf (pmd->szFileTitle, "Temp file%d", iDataNo) ;
			}
			break ;

		default:
			break ;
		}
	}

	fclose (file) ;
	return TRUE ;
}

void FilePutData (FILE *file, MOUSEDATA *pmd)
{
	MOUSEACTION *pma ;
	OPTION      *popt ;
	char        szBuffer[256] ;

	popt = &pmd->option ;
	wsprintf (szBuffer, "@%s,%d,%d,%d,%d,%d,%d\n",
			  popt->szComment, popt->bAutoPlay, popt->tmAutoPlay,
			  popt->uAutoPlay, popt->uRecord,
			  popt->uWait,     popt->iExtra) ;
	fputs (szBuffer, file) ;

	for (pma = pmd->ma ; pma != pmd->pmaEnd ; pma++)
	{
		wsprintf (szBuffer, "%d,%d,%d,%d\n",
				  pma->mouse, pma->pos.x, pma->pos.y, pma->time) ;
		fputs (szBuffer, file) ;
	}
}

void FileGetData (FILE *file, MOUSEDATA *pmd)
{
	MOUSEACTION *pma ;
	OPTION      *popt ;
	char        szBuffer[256], *token ;
	int         i ;

	fgets (szBuffer, 256, file) ;
	token = strtok (szBuffer, ",\n") ;
	for (i = 0; token; i++)
	{
		popt = &pmd->option ;
		switch (i)
		{
		case 0: lstrcpy (popt->szComment, token) ;
				memmove (popt->szComment, popt->szComment + 1,
						 lstrlen (popt->szComment + 1) + 1) ; break ;
		case 1: popt->bAutoPlay  = atoi (token) ; break ;
		case 2: popt->tmAutoPlay = atol (token) ; break ;
		case 3: popt->uAutoPlay  = atoi (token) ; break ;
		case 4: popt->uRecord    = atoi (token) ; break ;
		case 5: popt->uWait      = atoi (token) ; break ;
		case 6: popt->iExtra     = atoi (token) ; break ;
		}
		token = strtok (NULL, ",\n") ;
	}

	pmd->option.dwSumTime = 0 ;
	while (fgets (szBuffer, 256, file))
	{
		pma = pmd->ma ;
		FileGetMouseAction (szBuffer, pma) ;
		pmd->option.dwSumTime += pma->time ;
		pma++ ;
	}
	pmd->pmaEnd = pma ;
}

