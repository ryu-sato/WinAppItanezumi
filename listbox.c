/*======================================================================

	Itanezumi

	listbox.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>

void ListBoxSetText (HWND, int, char *) ;
void ListBoxReplace (HWND, int, int) ;

void ListBoxSetText (HWND hListBox, int iIndex, char *szBuffer)
{
	SendMessage (hListBox, LB_DELETESTRING, iIndex, 0) ;
	SendMessage (hListBox, LB_INSERTSTRING, iIndex, (LPARAM) szBuffer) ;
}

void ListBoxReplace (HWND hListBox, int iIndexFrom, int iIndexTo)
{
	char *pText ;

	iIndexTo -= (iIndexTo > iIndexFrom) ? 1 : 0 ;

	pText = malloc (SendMessage (hListBox, LB_GETTEXTLEN, iIndexFrom, 0) + 1) ;
	SendMessage (hListBox, LB_GETTEXT, iIndexFrom, (LPARAM) pText) ;
	SendMessage (hListBox, LB_DELETESTRING, iIndexFrom, 0) ;

	SendMessage (hListBox, LB_INSERTSTRING, iIndexTo, (LPARAM) pText) ;
	free (pText) ;
}
