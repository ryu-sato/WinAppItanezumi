/*======================================================================

	Itanezumi

	play.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include <time.h>
#include <commctrl.h>
#include "general.h"

#define  ID_TIMER_PLAYING	10

/* Functions in main.c */

LRESULT CALLBACK WindowProc      (HWND, UINT, WPARAM, LPARAM) ;
int  StringMouseData             (char *, MOUSEDATA *, int) ;
void Header                      (HDC) ;
void Footer                      (HDC) ;
void SelectFont                  (HDC hdc) ;

void ChangeMode                  (HWND, HINSTANCE, UINT) ;

/* Functions in progress_wnd.c */

void ProgSetPos                  (int, BOOL) ;
void ProgSetRange                (int, BOOL) ;

/* Functinos in menu.c */

HMENU SetLoadedMenu              (HWND, char *) ;

/* Functions in task_tray.c */

void TaskTraySetIcon             (HWND, HICON, char *, DWORD) ;

/* Functions in this file */

LRESULT CALLBACK WindowProc_Play (HWND, UINT, WPARAM, LPARAM) ;
static void DispPlayingMsg       (HDC, int, int, const char *) ;

//---- 再生時のウィンドウプロシージャ ------------------------------------
//
// WindowProc_Play
//
// 引数
//		hWnd	:ウィンドウハンドル
//		uMsg	:ウィンドウメッセージ
//		wParam	:付加情報1
//		lParam	:付加情報2
//
//----------------------------------------------------------------------

LRESULT CALLBACK WindowProc_Play (HWND hWnd, UINT uMsg,
								  WPARAM wParam, LPARAM lParam)
{
	static MOUSEDATA_SELECTED *mds ;
	static MOUSEACTION        *p ;
	static DWORD              dwTime, dwOrgTime ;
	PAINTSTRUCT               ps ;
	HDC                       hdc ;
	MSG                       msg ;
	RECT                      rect ;
	char                      szBuffer[256] ;
	const DWORD               dwMouseEvent[] =
	{
		MOUSEEVENTF_ABSOLUTE,

		MOUSEEVENTF_LEFTDOWN,
		MOUSEEVENTF_LEFTUP,
		MOUSEEVENTF_LEFTDOWN/* WM_LBUTTONDBLCLK */,

		MOUSEEVENTF_RIGHTDOWN,
		MOUSEEVENTF_RIGHTUP,
		MOUSEEVENTF_RIGHTDOWN/* WM_RBUTTONDBLCLK */,

		MOUSEEVENTF_MIDDLEDOWN,
		MOUSEEVENTF_MIDDLEUP,
		MOUSEEVENTF_MIDDLEDOWN/* WM_MBUTTONDBLCLK */
	} ;

	switch (uMsg)
	{
	case WM_PAINT:
		hdc = BeginPaint (hWnd, &ps) ;
		SelectFont (hdc) ;
		Header (hdc) ;

		SetRect (&rect, 7, 5 + CYLINE * 2, 389, 5 + CYLINE * 3) ;
		ExtTextOut (hdc, 10, 5 + CYLINE * 2 + (CYLINE - 12) / 2,
					ETO_OPAQUE, &rect, szBuffer,
					StringMouseData (szBuffer, mds->md, mds->iDataNo + 1), NULL) ;
		FrameRect (hdc, &rect, CreateSolidBrush (COLOR_CURSOR)) ;

		DispPlayingMsg (hdc, mds->iDataNo, (mds->md->pmaEnd == mds->md->ma) ?
			0 : (p - mds->md->ma) * 100 / (mds->md->pmaEnd - mds->md->ma),
			szMouseMsg[p->iButtonIndex]) ;

		Footer (hdc, "%s", "キャンセル ... [ESC]") ;

		DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
		EndPaint (hWnd, &ps) ;
		return 0 ;

	case ID_PLAY_START:
		mds = (MOUSEDATA_SELECTED *) lParam ;
		p = mds->md->ma ;

		InvalidateRect (hWnd, NULL, TRUE) ;
		UpdateWindow (hWnd) ;
/*
		SetClassLong (hWnd, GCL_HICON, (LONG) LoadIcon ((HINSTANCE)
			GetWindowLong (hWnd, GWL_HINSTANCE), "IDI_PLAY")) ;
		TaskTraySetIcon (hWnd, LoadIcon ((HINSTANCE) GetWindowLong (hWnd, GWL_HINSTANCE),
						 "IDI_PLAY"), "再生中", NIM_MODIFY) ;
*/
		ProgSetRange (mds->md->dwSumTime, FALSE) ;
		ProgSetPos (0, TRUE) ;

		dwOrgTime = GetTickCount () ;
		dwTime = 0 ;
		SetTimer (hWnd, ID_TIMER_PLAYING, 50, NULL) ;

		while (p != mds->md->pmaEnd)
		{
			if (PeekMessage (&msg, NULL, 0, 0, PM_REMOVE))
			{
				if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE)
					break ;

				if (msg.message == WM_TIMER)
				{
					TranslateMessage (&msg) ;
					DispatchMessage (&msg) ;
				}
			}
			if (GetTickCount () - dwOrgTime > dwTime)
			{
				SetCursorPos (p->pos.x, p->pos.y) ;
				mouse_event (dwMouseEvent[p->iButtonIndex],
							 p->pos.x, p->pos.y, 0, 0) ;

				SendMessage (hWnd, WM_TIMER, 0, 0) ;

				p++ ;
				dwTime += p->time ;
			}
		}

		KillTimer (hWnd, ID_TIMER_PLAYING) ;

		ProgSetPos (0, TRUE) ;
/*
		SetClassLong (hWnd, GCL_HICON, (LONG) LoadIcon ((HINSTANCE)
			GetWindowLong (hWnd, GWL_HINSTANCE), "IDI_MAIN")) ;
		TaskTraySetIcon (hWnd, LoadIcon (NULL, IDI_APPLICATION),
						 IDS_APPNAME, NIM_MODIFY) ;

		SetWindowLong (hWnd, GWL_WNDPROC, (LONG) WindowProc) ;
*/
		ChangeMode (hWnd, (HINSTANCE) GetWindowLong (hWnd, GWL_HINSTANCE),
					CMF_NORMAL) ;

		InvalidateRect (hWnd, NULL, TRUE) ;
		SendMessage (hWnd, WM_COMMAND, ID_PLAY_END, 0) ;
		return 0 ;

	case WM_TIMER:
		hdc = GetDC (hWnd) ;
		SelectFont (hdc) ;

		DispPlayingMsg (hdc, mds->iDataNo,
			(GetTickCount () - dwOrgTime) * 100 / mds->md->dwSumTime,
			szMouseMsg[p->iButtonIndex]) ;

		ProgSetPos (GetTickCount () - dwOrgTime, TRUE) ;

		DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
		ReleaseDC (hWnd, hdc) ;
		return 0 ;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam) ;
}

void DispPlayingMsg (HDC hdc, int iDataNo, int iPercent, const char *szMouseMsg)
{
	RECT       rect ;
	const char szFormat[] = "再生中(%2d%%) ... %s" ;
	char       szBuffer[256] ;

	SetRect(&rect, 0, 75, 400, 95) ;
	ExtTextOut (hdc, 25, 75, ETO_OPAQUE, &rect, szBuffer,
				wsprintf (szBuffer, szFormat, iPercent, szMouseMsg), NULL) ;
}
