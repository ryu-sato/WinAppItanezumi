/*======================================================================

	Itanezumi

	task_tray.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>

/* Functions in this file */

void TaskTrayInitalize  (UINT, UINT) ;
void TaskTrayAddIcon    (HWND, HICON, char *) ;
void TaskTrayModifyIcon (HWND, HICON, char *) ;
void TaskTrayDeleteIcon (void) ;
BOOL TaskTrayIconExist  (void) ;

/* Static variables */

static NOTIFYICONDATA nid ;
static BOOL           bIconExist ;

//---- タスクトレイの設定初期化 ------------------------------------------
//
//	TaskTrayInitalize
//
//	引数
//		uMsgID	:アプリケーション定義のメッセージ識別子
//		uIconID	:アプリケーション定義のアイコン識別子
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void TaskTrayInitalize (UINT uMsgID, UINT uIconID)
{
	ZeroMemory (&nid, sizeof (NOTIFYICONDATA)) ;
	nid.cbSize           = sizeof (NOTIFYICONDATA) ;
	nid.uCallbackMessage = uMsgID ;
	nid.uFlags           = NIF_ICON | NIF_MESSAGE | NIF_TIP ;
	nid.uID              = uIconID ;
}

//---- タスクトレイにアイコンを設定する ----------------------------------
//
//	TaskTraySetIcon
//
//	引数
//		hWnd		:親ウィンドウハンドル
//		hIcon		:設定するアイコンハンドル
//		szTip		:設定するチップ
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void TaskTrayAddIcon (HWND hWnd, HICON hIcon, char *szTip)
{
	nid.hIcon = hIcon ;
	nid.hWnd  = hWnd ;
	lstrcpy (nid.szTip, szTip) ;

	Shell_NotifyIcon (NIM_ADD, &nid) ;
	bIconExist = TRUE ;
}

//---- タスクトレイのアイコンを変更する ----------------------------------
//
//	TaskTrayModifyIcon
//
//	引数
//		hWnd		:親ウィンドウハンドル
//		hIcon		:設定するアイコンハンドル
//		szTip		:設定するチップ
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void TaskTrayModifyIcon (HWND hWnd, HICON hIcon, char *szTip)
{
	if (bIconExist)
	{
		nid.hIcon = hIcon ;
		nid.hWnd  = hWnd ;
		lstrcpy (nid.szTip, szTip) ;

		Shell_NotifyIcon (NIM_MODIFY, &nid) ;
	}
}

//---- タスクトレイのアイコン削除 ----------------------------------------
//
//	TaskTrayDeleteIcon
//
//	引数
//		なし
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void TaskTrayDeleteIcon (void)
{
	Shell_NotifyIcon (NIM_DELETE, &nid) ;
	bIconExist = FALSE ;
}

//---- タスクトレイに設定したアイコンの有無 -------------------------------
//
//	TaskTrayInitalize
//
//	引数
//		なし
//
//	戻り値
//		アイコンの有無
//
//----------------------------------------------------------------------

BOOL TaskTrayIconExist (void)
{
	return bIconExist ;
}
