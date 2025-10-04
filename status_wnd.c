/*======================================================================

	Itanezumi

	status_wnd.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include <commctrl.h>
#include "general.h"

void StatusWndCreate (HWND, HINSTANCE) ;
void StatusSetSize   (WPARAM, LPARAM) ;
void StatusSetText   (HINSTANCE, int, int) ;

static HWND hStatus ;

void StatusWndCreate (HWND hWndParent, HINSTANCE hInstance)
{
	hStatus =
		CreateWindowEx (0, STATUSCLASSNAME, NULL,
						WS_CHILD | CCS_BOTTOM | WS_VISIBLE, 0, 0, 0, 0,
						hWndParent, (HMENU) ID_STATUS, hInstance, NULL) ;
	SendMessage (hStatus, SB_SIMPLE, TRUE, 0) ;
}

void StatusSetSize (WPARAM wParam, LPARAM lParam)
{
	SendMessage (hStatus, WM_SIZE, wParam, lParam) ;
}

void StatusSetText (HINSTANCE hInstance, int iStatusNumber, int iDataNo)
{
	char szFormat[64], szBuffer[128] ;

	LoadString (hInstance, iStatusNumber, szFormat, 64) ;
	wsprintf (szBuffer, szFormat, iDataNo) ;

	SendMessage (hStatus, SB_SETTEXT, 255 | 0, (LPARAM) szBuffer) ;
}
