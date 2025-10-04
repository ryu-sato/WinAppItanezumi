/*======================================================================

	Itanezumi

	general.h

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <time.h>

#define  ITANEZUMI_STAMP		"[ITANEZUMI DATA]\n"
#define  IDS_APPNAME			"板ねずみ"
#define  IDS_PLAY				"再生中"
#define  IDS_ERR_SAVE			"ファイルを保存できませんでした。"
#define  IDS_ERR_OPEN			"ファイルを開けませんでした。"
#define  IDS_ERR_EXTRAACTION	"再生後の特殊動作を実行できませんでした"
#define  IDS_ERR_AUTOPLAYTIME	"自動再生時間が Data%d と重なってます\n" \
								"同時には再生できません。\n" \
								"時間を変更してください"

#define  MARGIN_TOP		5
#define  MARGIN_BOTTOM	5
#define  MARGIN_LEFT	5
#define  MARGIN_RIGHT	5
#define  CYLINE			16
#define  POSY(y)		MARGIN_TOP + CYLINE * (y)

#define  ID_TIMER				1
#define  ID_MOUSE				WM_USER + 100
#define  ID_PROG				1
#define  ID_STATUS				2

#define  IDI_TASKTRAY	10
#define  IDM_TASKTRAY	11

#define  ID_RECORD_START		0
#define  ID_RECORD_END			1
#define  ID_RECORD_CANCEL		2
#define  ID_PLAY_START			3
#define  ID_PLAY_END			4
#define  ID_PLAY_CANCEL			5

#define  COLOR_PROGRESS			RGB (255,   0,   0)
#define  COLOR_CURSOR			RGB (  0,   0,   0)
#define  COLOR_SEPALATE			RGB (  0,   0,   0)

#define  MF_NORMAL				0
#define  MF_PLAY				1
#define  MF_RECORD				2

#define  CMF_NORMAL				0
#define  CMF_PLAY				1
#define  CMF_RECORD				2

#define  NUMMOUSEMSG			sizeof (szMouseMsg) / sizeof (szMouseMsg[0])
#define  NUMMOUSEDATA			5

typedef struct
{
	int   mouse ;
	POINT pos ;
	DWORD time ;
}
MOUSEACTION ;

typedef struct
{
	char   szComment[50] ;
	time_t tmAutoPlay ;
	DWORD  dwSumTime ;
	BOOL   bAutoPlay ;
	int    iExtra ;
	UINT   uAutoPlay ;
	UINT   uRecord ;
	UINT   uWait ;
}
OPTION ;

typedef struct
{
	MOUSEACTION ma[200] ;
	MOUSEACTION *pmaEnd ;
	OPTION      option ;
	char        szFileName[MAX_PATH] ;
	char        szFileTitle[_MAX_FNAME] ;
}
MOUSEDATA ;

typedef struct
{
	MOUSEDATA *md ;
	int       iDataNo ;
}
MOUSEDATA_SELECTED ;

static const char *szMouseMsg[] =
{
	"mouse 'move'",

	"mouse 'L button down'",
	"mouse 'L button up'",
	"mouse 'L button double click'",

	"mouse 'R button down'",
	"mouse 'R button up'",
	"mouse 'R button double click'",

	"mouse 'M button down'",
	"mouse 'M button up'",
	"mouse 'M button double click'"
} ;
