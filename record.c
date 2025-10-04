/*======================================================================

	Itanezumi

	record.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include "general.h"
#include <commctrl.h>

/* Functions in mhook.dll */

extern BOOL SetHook                (HWND, UINT) ;
extern void ResetHook              (void) ;

/* Functions in main.c */

LRESULT CALLBACK WindowProc        (HWND, UINT, WPARAM, LPARAM) ;
int  StringMouseData               (char *, MOUSEDATA *, int) ;
void Header                        (HDC) ;
void Footer                        (HDC) ;
void SelectFont                    (HDC hdc) ;

void ChangeMode                    (HWND, HINSTANCE, UINT) ;

/* Functinos in menu.c */

HMENU SetLoadedMenu                (HWND, char *) ;

/* Functions in this file */

LRESULT CALLBACK WindowProc_Record (HWND, UINT, WPARAM, LPARAM) ;
void DispRecordingMsg              (HDC, int, int, const char *) ;

//---- 記録時のウィンドウプロシージャ ------------------------------------
//
// WindowProc_Record
//
// 引数
//		hWnd	:ウィンドウハンドル
//		uMsg	:ウィンドウメッセージ
//		wParam	:付加情報1
//		lParam	:付加情報2
//
//----------------------------------------------------------------------

LRESULT CALLBACK WindowProc_Record (HWND hWnd, UINT uMsg,
									WPARAM wParam, LPARAM lParam)
{
	static MOUSEDATA_SELECTED *mds ;
	static MOUSEDATA          md ;
	PAINTSTRUCT               ps ;
	HDC                       hdc ;
	RECT                      rect ;
	char                      szBuffer[128] ;
	const char                szFormat[] =
								"キャンセル ... [ESC]     終了 ... [Shift + F%d]" ;
	int                       i ;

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

		DispRecordingMsg (hdc, mds->iDataNo + 1,
						  mds->md->pmaEnd - mds->md->ma,
						  (mds->md->pmaEnd == mds->md->ma) ?
							  " " : szMouseMsg[(mds->md->pmaEnd - 1)->iButtonIndex]) ;

		Footer (hdc, szFormat, mds->iDataNo + 1) ;
		DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
		EndPaint (hWnd, &ps) ;
		return 0 ;

	case ID_MOUSE:
		switch (wParam)
		{
		case WM_NCMOUSEMOVE:
		case WM_NCLBUTTONDOWN:
		case WM_NCLBUTTONUP:
		case WM_NCLBUTTONDBLCLK:
		case WM_NCRBUTTONDOWN:
		case WM_NCRBUTTONUP:
		case WM_NCRBUTTONDBLCLK:
		case WM_NCMBUTTONDOWN:
		case WM_NCMBUTTONUP:
		case WM_NCMBUTTONDBLCLK:
			wParam += WM_MOUSEMOVE - WM_NCMOUSEMOVE ;
		case WM_MOUSEMOVE:
		case WM_LBUTTONDOWN:
		case WM_LBUTTONUP:
		case WM_LBUTTONDBLCLK:
		case WM_RBUTTONDOWN:
		case WM_RBUTTONUP:
		case WM_RBUTTONDBLCLK:
		case WM_MBUTTONDOWN:
		case WM_MBUTTONUP:
		case WM_MBUTTONDBLCLK:
			if (mds->md->pmaEnd - mds->md->ma < 200)
			{
				GetCursorPos (&mds->md->pmaEnd->pos) ;
				mds->md->pmaEnd->time = GetTickCount() ;
				mds->md->pmaEnd->iButtonIndex = wParam - WM_MOUSEMOVE ;
				mds->md->pmaEnd++ ;

				hdc = GetDC(hWnd) ;
				SelectFont (hdc) ;

				DispRecordingMsg (hdc, mds->iDataNo + 1,
								  mds->md->pmaEnd - mds->md->ma,
								  szMouseMsg[(mds->md->pmaEnd - 1)->iButtonIndex]) ;

				DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
				ReleaseDC (hWnd, hdc) ;
				break ;
			}
		}
		break ;

	case WM_HOTKEY:
		switch (wParam)
		{
		case ID_RECORD_CANCEL:
			*mds->md = md ;
		case ID_RECORD_END:
			UnregisterHotKey (hWnd, ID_RECORD_END) ;
			UnregisterHotKey (hWnd, ID_RECORD_CANCEL) ;

			if (wParam == ID_RECORD_END)
			{
				mds->md->dwSumTime = 0 ;
				for (i = 1; mds->md->pmaEnd - i != mds->md->ma; i++)
				{
					(mds->md->pmaEnd - i)->time -= (mds->md->pmaEnd - i - 1)->time ;
					mds->md->dwSumTime += (mds->md->pmaEnd - i)->time ;
				}
				mds->md->ma->time = 0 ;
			}

			ChangeMode (hWnd, (HINSTANCE) GetWindowLong (hWnd, GWL_HINSTANCE),
						CMF_NORMAL) ;
/*
			SetClassLong (hWnd, GCL_HICON, (LONG) LoadIcon ((HINSTANCE)
				GetWindowLong (hWnd, GWL_HINSTANCE), "IDI_MAIN")) ;

			SetWindowLong (hWnd, GWL_WNDPROC, (LONG) WindowProc) ;
*/			ResetHook () ;
			InvalidateRect (hWnd, NULL, TRUE) ;
			if (wParam == ID_RECORD_END)
				SendMessage (hWnd, WM_COMMAND, ID_RECORD_END, 0) ;
			return 0 ;
		}
		return 0 ;

	case ID_RECORD_START:
		mds = (MOUSEDATA_SELECTED *) lParam ;

		RegisterHotKey (hWnd, ID_RECORD_END, MOD_SHIFT, VK_F1 + mds->iDataNo) ;
		RegisterHotKey (hWnd, ID_RECORD_CANCEL, 0, VK_ESCAPE) ;

		SetHook (hWnd, ID_MOUSE) ;
		md = *mds->md ;
		mds->md->pmaEnd = mds->md->ma ;
/*
		SetClassLong (hWnd, GCL_HICON, (LONG) LoadIcon ((HINSTANCE)
			GetWindowLong (hWnd, GWL_HINSTANCE), "IDI_RECORD")) ;
*/
		InvalidateRect (hWnd, NULL, TRUE) ;
		UpdateWindow (hWnd) ;
		return 0 ;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam) ;
}

void DispRecordingMsg (HDC hdc, int iDataNo, int iPercent, const char *szMouseMsg)
{
	RECT       rect ;
	const char szFormat[] = "記録中(%d) ... %s" ;
	char       szBuffer[256] ;

	SetRect(&rect, 0, 75, 400, 95) ;
	ExtTextOut (hdc, 25, 75, ETO_OPAQUE, &rect, szBuffer,
				wsprintf (szBuffer, szFormat, iPercent, szMouseMsg), NULL) ;
}
