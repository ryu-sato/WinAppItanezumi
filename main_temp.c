/*======================================================================

	Itanezumi

	main.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include <commctrl.h>
#include "general.h"
#include "resource.h"

#define APPNAME	"ITANEZUMI"

/* Functions in this file */

LRESULT CALLBACK WindowProc     (HWND, UINT, WPARAM, LPARAM) ;
LRESULT CALLBACK MessageNormal  (HWND, UINT, WPARAM, LPARAM) ;

void DataSetAction              (int, int, int, int, DWORD, int) ;
void DataGetAction              (int, int, MOUSEACTION *) ;
void DataInsertAction           (int, int, MOUSEACTION *) ;
void DataDeleteAction           (int, int) ;

int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE hPrevInst,
					LPSTR lpsCmdLine, int nCmdShow)
{
	HWND     hWnd ;
	WNDCLASS wc ;
	MSG      msg ;
	HACCEL   hAccel ;

	wc.style         = CS_HREDRAW | CS_VREDRAW ;
	wc.lpfnWndProc   = MessageNormal ;//WindowProc ;
	wc.cbClsExtra    = 0 ;
	wc.cbWndExtra    = 0 ;
	wc.hInstance     = hInstance ;
	wc.hIcon         = LoadIcon (hInstance, "IDI_MAIN") ;
	wc.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
	wc.hbrBackground = (HBRUSH) GetStockObject (WHITE_BRUSH) ;
	wc.lpszMenuName  = APPNAME ;
	wc.lpszClassName = APPNAME ;

	if (!RegisterClass (&wc))
		return 0 ;

	hWnd = CreateWindow (APPNAME, APPNAME,
						 WS_OVERLAPPED |
						 WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
						 0,
						 0,
						 403,
						 GetSystemMetrics (SM_CYBORDER) * 2 +
						 GetSystemMetrics (SM_CYMENU) +
						 GetSystemMetrics (SM_CYCAPTION) + CYLINE * 9 +
						 10 + 20,
						 NULL, NULL, hInstance, NULL) ;

	ShowWindow (hWnd, nCmdShow) ;
	UpdateWindow (hWnd) ;

	while (GetMessage (&msg, NULL, 0, 0))
	{
		if (!TranslateAccelerator (hWnd, hAccel, &msg))
		{
			TranslateMessage (&msg) ;
			DispatchMessage (&msg) ;
		}
	}
	return msg.wParam ;
}

//---- 通常時のメッセージ処理 -------------------------------------------
//
// MessageNoraml
//
// 引数
//		hWnd	:ウィンドウハンドル
//		uMsg	:ウィンドウメッセージ
//		wParam	:付加情報1
//		lParam	:付加情報2
//		hInst	:インスタンスハンドル
//		uMode	:モード
//
//----------------------------------------------------------------------

LRESULT CALLBACK MessageNormal (HWND hWnd, UINT uMsg,
								WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_CREATE:
		InitCommonControls () ;

	case WM_SIZE: // 常駐
		return 0 ;

	case IDM_TASKTRAY:
		return 0 ;

	case WM_CLOSE:
		DestroyWindow (hWnd) ;
		return 0 ;

	case WM_DESTROY:
		PostQuitMessage (0) ;
		return 0 ;

	case WM_TIMER:	// 自動再生
		return 0 ;

	case WM_COMMAND:
	switch (LOWORD (wParam))
	{
	case IDM_FILE_EXIT:
		return 0 ;

	case IDM_FILE_NEW:
		break ;

	case IDM_FILE_SAVE_ALL:
		return 0 ;

	case IDM_FILE_SAVE:
	case IDM_FILE_SAVE_AS:
		return 0 ;

	case IDM_FILE_OPEN:
		return 0 ;

	case IDM_EDIT_DATA:
		break ;

	case IDM_EDIT_OPTION:
		break ;

	case IDM_PLAY1:
	case IDM_PLAY2:
	case IDM_PLAY3:
	case IDM_PLAY4:
	case IDM_PLAY5:
		return 0 ;

	case ID_PLAY_END:
		return 0 ;

	case IDM_RECORD1:
	case IDM_RECORD2:
	case IDM_RECORD3:
	case IDM_RECORD4:
	case IDM_RECORD5:
		return 0 ;

	case ID_RECORD_END:
		return 0 ;

	case IDM_HELP_APPLICATION:
		MessageBox (hWnd, "板ねずみ ver.1.2β", IDS_APPNAME, MB_ICONINFORMATION) ;
		return 0 ;

	case IDM_SHOW:
		return 0 ;
	}
	break ;

	case WM_PAINT:
		break ;

	case WM_RBUTTONUP:
	case WM_LBUTTONDOWN:
		break ;

	case WM_KEYDOWN:
		break ;

	default:
		return DefWindowProc (hWnd, uMsg, wParam, lParam) ;
	}
	return 0 ;
}

void DataSetAction (int iDataNo, int iActionNo,
					int x, int y, DWORD time, int mouse)
{
	if (iActionNo < 200)
	{
	}
}

void DataGetAction (int iDataNo, int iActionNo, MOUSEACTION *ma)
{
	if (iActionNo < 200)
	{
	}
}

void DataInsertAction (int iDataNo, int iActionNo, MOUSEACTION *ma)
{
	if (iActionNo < 200)
	{
	}
}

void DataDeleteAction (int iDataNo, int iActionNo)
{
	if (iActionNo < 200)
	{
	}
}
