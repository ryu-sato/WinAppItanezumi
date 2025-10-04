/*======================================================================

	Itanezumi

	progress_wnd.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include "general.h"

/* Functions in this file */

LRESULT CALLBACK ProgWndProc (HWND, UINT, WPARAM, LPARAM) ;
BOOL ProgWndRegist           (HINSTANCE) ;
void ProgWndCreate           (HWND, HINSTANCE, int, int, int, int) ;
BOOL ProgWndDestroy          (void) ;
void ProgSetPos              (int, BOOL) ;
void ProgSetRange            (int, BOOL) ;

/* Global variables */

static HWND hProgWnd ;
static int  iProgPos, iProgRange = 1 ;

//---- プログレスウィンドウを登録 ----------------------------------------
//
//	ProgWndRegist
//
//	引数
//		hInstance	:インスタンスハンドル
//
//	戻り値
//		登録の成功・失敗
//
//----------------------------------------------------------------------

BOOL ProgWndRegist (HINSTANCE hInstance)
{
	WNDCLASS   wc ;
	const char szClassName[] = "ProgressWnd" ;

	wc.style         = CS_HREDRAW | CS_VREDRAW ;
	wc.lpfnWndProc   = ProgWndProc ;
	wc.cbClsExtra    = 0 ;
	wc.cbWndExtra    = 0 ;
	wc.hInstance     = hInstance ;
	wc.hIcon         = NULL ;
	wc.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
	wc.hbrBackground = (HBRUSH) GetStockObject (BLACK_BRUSH) ;
	wc.lpszMenuName  = NULL ;
	wc.lpszClassName = szClassName ;

	return RegisterClass (&wc) ;
}

//---- プログレスウィンドウを作成 ----------------------------------------
//
//	ProgWndCreate
//
//	引数
//		hWndParent	:親ウィンドウのウィンドウハンドル
//		hInstance	:インスタンスハンドル
//		x			:ウィンドウのx座標
//		y			:ウィンドウのy座標
//		cx			:ウィンドウの幅
//		cy			:ウィンドウの高さ
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void ProgWndCreate (HWND hWndParent, HINSTANCE hInstance,
					int x, int y, int cx, int cy)
{
	hProgWnd =
		CreateWindow ("ProgressWnd", NULL, WS_CHILD | WS_VISIBLE,
					  x, y, cx, cy, hWndParent,
					  (HMENU) ID_PROG, hInstance, NULL) ;
}

//---- プログレスウィンドウを破棄 ----------------------------------------
//
//	ProgWndDestroy
//
//	引数
//		なし
//
//	戻り値
//		ウィンドウ破棄の成功・失敗
//
//----------------------------------------------------------------------

BOOL ProgWndDestroy (void)
{
	return DestroyWindow (hProgWnd) ;
}

//---- ゲージ位置を設定 -------------------------------------------------
//
//	ProgSetPos
//
//	引数
//		iPos	:新しいゲージ位置
//		bRedraw	:再描画するかどうか
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void ProgSetPos (int iPos, BOOL bRedraw)
{
	iProgPos = iPos ;

	if (bRedraw)
	{
		InvalidateRect(hProgWnd, NULL, FALSE) ;
		UpdateWindow(hProgWnd) ;
	}
}

//---- ゲージ幅を設定 ---------------------------------------------------
//
//	ProgSetRange
//
//	引数
//		iRange	:新しいゲージ幅
//		bRedraw	:再描画するかどうか
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void ProgSetRange (int iRange, BOOL bRedraw)
{
	iProgRange = max (1, iRange) ;

	if (bRedraw)
	{
		InvalidateRect(hProgWnd, NULL, FALSE) ;
		UpdateWindow(hProgWnd) ;
	}
}

//---- プログレスウィンドウのウィンドウプロシージャ -----------------------
//
//	ProgressWndProc
//
//	引数
//		hWnd	:ウィンドウハンドル
//		uMsg	:メッセージ
//		wParam	:付加情報1
//		lParam	:付加情報2
//
//----------------------------------------------------------------------

LRESULT CALLBACK ProgWndProc (HWND hWnd, UINT uMsg,
							  WPARAM wParam, LPARAM lParam)
{
	static int  cxClient, cyClient ;
	PAINTSTRUCT ps ;
	HDC         hdc ;
	RECT        rcFill ;
	POINT       point ;

	switch (uMsg)
	{
	case WM_LBUTTONDOWN:
			// 親ウィンドウからの相対的座標に変換

		point.x = LOWORD (lParam) ;
		point.y = HIWORD (lParam) ;
		ClientToScreen (hWnd, &point) ;
		ScreenToClient (GetParent (hWnd), &point) ;

		SendMessage (GetParent (hWnd), uMsg,
					 wParam, MAKELPARAM (point.x, point.y)) ;
		return 0 ;

	case WM_PAINT:
		hdc = BeginPaint (hWnd, &ps) ;

		SetRect (&rcFill, cxClient * iProgPos / iProgRange, 0, 0, cyClient) ;
		rcFill.right = 0 ;
		FillRect (hdc, &rcFill, CreateSolidBrush (COLOR_PROGRESS)) ;
		rcFill.right = cxClient ;
		FillRect (hdc, &rcFill, GetStockObject (BLACK_BRUSH)) ;

		EndPaint (hWnd, &ps) ;
		return 0 ;

	case WM_SIZE:
		cxClient = LOWORD (lParam) ;
		cyClient = HIWORD (lParam) ;
		return 0 ;
	}

	return DefWindowProc (hWnd, uMsg, wParam, lParam) ;
}
