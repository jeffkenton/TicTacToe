// NewTTT.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "NewTTT.h"

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

TTT game;			// global tictactoe game
void DrawGame(HDC hdc, RECT* rt);
void doclick(LPARAM lParam, RECT* rt);

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_NEWTTT, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_NEWTTT));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_NEWTTT));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_NEWTTT);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0,         // x, y position
      500, 500,                 // width, height
      nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    RECT rt;
    HDC hdc;

    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case ID_FILE_NEWGAME:
                game.NewGame();
                InvalidateRect(hWnd, NULL, true);	// force redraw
                break;
            case ID_SKILLLEVEL_WEAK:			// set search depth
                CheckMenuItem(GetMenu(hWnd), ID_SKILLLEVEL_WEAK, MF_BYCOMMAND | MF_CHECKED);
                CheckMenuItem(GetMenu(hWnd), ID_SKILLLEVEL_GOOD, MF_BYCOMMAND | MF_UNCHECKED);
                CheckMenuItem(GetMenu(hWnd), ID_SKILLLEVEL_PERFECT, MF_BYCOMMAND | MF_UNCHECKED);
                game.depth = 2;
                break;
            case ID_SKILLLEVEL_GOOD:
                CheckMenuItem(GetMenu(hWnd), ID_SKILLLEVEL_WEAK, MF_BYCOMMAND | MF_UNCHECKED);
                CheckMenuItem(GetMenu(hWnd), ID_SKILLLEVEL_GOOD, MF_BYCOMMAND | MF_CHECKED);
                CheckMenuItem(GetMenu(hWnd), ID_SKILLLEVEL_PERFECT, MF_BYCOMMAND | MF_UNCHECKED);
                game.depth = 4;
                break;
            case ID_SKILLLEVEL_PERFECT:
                CheckMenuItem(GetMenu(hWnd), ID_SKILLLEVEL_WEAK, MF_BYCOMMAND | MF_UNCHECKED);
                CheckMenuItem(GetMenu(hWnd), ID_SKILLLEVEL_GOOD, MF_BYCOMMAND | MF_UNCHECKED);
                CheckMenuItem(GetMenu(hWnd), ID_SKILLLEVEL_PERFECT, MF_BYCOMMAND | MF_CHECKED);
                game.depth = 5;
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_LBUTTONUP:
        hdc = GetDC(hWnd);
        GetClientRect(hWnd, &rt);
        doclick(lParam, &rt);
        DrawGame(hdc, &rt);
        ReleaseDC(hWnd, hdc);
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            GetClientRect(hWnd, &rt);
             DrawGame(hdc, &rt);
             EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

/*
 * Drawing routines
 */
static double gridlines[4][4] = {	// 4 lines: (x,y) -> (x,y)

    0.35, 0.05, 0.35, 0.95,
    0.65, 0.05, 0.65, 0.95,
    0.05, 0.35, 0.95, 0.35,
    0.05, 0.65, 0.95, 0.65
};

static double xorects[9][4] = {		// enclosing rectangles for Xs and Os

    0.10, 0.10, 0.30, 0.30,			// square 1
    0.40, 0.10, 0.60, 0.30,			// square 2
    0.70, 0.10, 0.90, 0.30,			// square 3

    0.10, 0.40, 0.30, 0.60,			// square 4
    0.40, 0.40, 0.60, 0.60,			// square 5
    0.70, 0.40, 0.90, 0.60,			// square 6

    0.10, 0.70, 0.30, 0.90,			// square 7
    0.40, 0.70, 0.60, 0.90,			// square 8
    0.70, 0.70, 0.90, 0.90,			// square 9
};

static double winlines[8][4] = {	// corresponds to wins array below

    0.20, 0.10, 0.20, 0.90,			// 1-4-7
    0.50, 0.10, 0.50, 0.90,			// 2-5-8
    0.80, 0.10, 0.80, 0.90,			// 3-6-9

    0.10, 0.20, 0.90, 0.20,			// 1-2-3
    0.10, 0.50, 0.90, 0.50,			// 4-5-6
    0.10, 0.80, 0.90, 0.80,			// 7-8-9

    0.12, 0.10, 0.88, 0.90,			// 1-5-9
    0.12, 0.90, 0.88, 0.10			// 3-5-7
};

void DrawGame(HDC hdc, RECT* rt)
{
    int w, h;		// width and height
    int penwidth;
    int i;
    HBRUSH hbr;

    hbr = (HBRUSH)GetStockObject(LTGRAY_BRUSH);

    FillRect(hdc, rt, hbr);
    SelectObject(hdc, hbr);

    w = rt->right;
    h = rt->bottom;
    penwidth = (w + h) / 80;

    HPEN oldpen;
    HPEN mypen = CreatePen(PS_SOLID | PS_ENDCAP_ROUND, penwidth, RGB(0, 0, 0));
    oldpen = (HPEN)SelectObject(hdc, mypen);

    // Draw Grid
    for (i = 0; i < 4; ++i) {

        MoveToEx(hdc, (int)(w * gridlines[i][0]), (int)(h * gridlines[i][1]), NULL);
        LineTo(hdc, (int)(w * gridlines[i][2]), (int)(h * gridlines[i][3]));
    }

    // Draw X's
    int bits;
    bits = game.xxx;
    for (i = 0; bits; ++i, bits >>= 1) {

        if (bits & 1) {

            MoveToEx(hdc, (int)(w * xorects[i][0]), (int)(h * xorects[i][1]), NULL);
            LineTo(hdc, (int)(w * xorects[i][2]), (int)(h * xorects[i][3]));
            MoveToEx(hdc, (int)(w * xorects[i][2]), (int)(h * xorects[i][1]), NULL);
            LineTo(hdc, (int)(w * xorects[i][0]), (int)(h * xorects[i][3]));
        }
    }

    // Draw O's
    bits = game.ooo;
    for (i = 0; bits; ++i, bits >>= 1) {

        if (bits & 1) {

            Ellipse(hdc, (int)(w * xorects[i][0]), (int)(h * xorects[i][1]),
                (int)(w * xorects[i][2]), (int)(h * xorects[i][3]));
        }
    }

    // Draw win line
    if (game.state == S_WON) {

        HPEN redpen = CreatePen(PS_SOLID | PS_ENDCAP_ROUND, penwidth, RGB(255, 0, 0));
        SelectObject(hdc, redpen);

        MoveToEx(hdc, (int)(w * winlines[game.win][0]), (int)(h * winlines[game.win][1]), NULL);
        LineTo(hdc, (int)(w * winlines[game.win][2]), (int)(h * winlines[game.win][3]));

        SelectObject(hdc, mypen);
        DeleteObject(redpen);
    }

    SelectObject(hdc, oldpen);
    DeleteObject(mypen);
}

void doclick(LPARAM lParam, RECT* rt)
{
    int n;
    int x, y;
    int bit;
    int* bp;
    int who;

    if (game.state != S_PLAY)
        return;

    if (game.whoami == W_X) {

        who = W_O;
        bp = &game.ooo;

    }
    else {

        who = W_X;
        bp = &game.xxx;
    }

    x = lParam & 0xffff;
    y = (lParam >> 16) & 0xffff;

    n = 3 * ((3 * y) / rt->bottom) + (3 * x) / rt->right;	// which square clicked?
    bit = 1 << n;
    if ((game.xxx | game.ooo) & bit)
        return;

    *bp |= bit;

    n = game.CheckWin(*bp);
    if (n >= 0) {

        game.state = S_WON;
        game.win = n;
        return;
    }

    if ((game.xxx | game.ooo) == 0777) {

        game.state = S_DRAW;
        return;
    }

    if (who == W_X) {

        n = game.PickMove(W_O);
        game.ooo |= 1 << n;
        n = game.CheckWin(game.ooo);
        if (n >= 0) {

            game.state = S_WON;
            game.win = n;
        }

    }
    else {

        n = game.PickMove(W_X);
        game.xxx |= 1 << n;
        n = game.CheckWin(game.xxx);
        if (n >= 0) {

            game.state = S_WON;
            game.win = n;
        }
    }
}



//////////////////////////////////////////////////////////////////////
// TTT Class
//////////////////////////////////////////////////////////////////////

TTT::TTT()
{
    whoami = W_X;
    depth = 3;
    NewGame();
}

TTT::~TTT()
{

}

static int order[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };	// random move order

static void shuffle()
{
    int i;
    int n = rand();

    for (i = 0; i < 9; ++i) {
        order[i] = n % 9;
        ++n;
    }
}

void TTT::NewGame()
{
    shuffle();

    // Clear board
    xxx = 0;
    ooo = 0;

    state = S_PLAY;
    win = 0;

    if (whoami == W_X) {			// alternate X and O

        whoami = W_O;

    }
    else {

        whoami = W_X;			// X goes first ...
        xxx = 1 << order[0];	// make random first move
    }
}

// bit patterns for 8 winning lines (notice the octal constants)
static int wins[8] = { 0111, 0222, 0444, 0007, 0070, 0700, 0421, 0124 };

int TTT::CheckWin(int bits)
{
    int i;

    for (i = 0; i < 8; ++i) {

        if ((bits & wins[i]) == wins[i])
            return i;
    }

    return -1;
}

int TTT::PickMove(int w)
{
    int i;
    int n;
    int* bp;

    int best;
    int score;
    int s;

    score = -10;
    best = 0;

    if (w == W_X)
        bp = &xxx;
    else
        bp = &ooo;

    for (i = 0; i < 9; ++i) {

        n = order[i];
        if ((xxx | ooo) & (1 << n))
            continue;

        *bp |= 1 << n;
        s = ScoreMove(w, depth);
        *bp &= ~(1 << n);

        if (s >= 1)
            return n;

        if (s > score) {

            score = s;
            best = n;
        }
    }

    return best;
}

int TTT::ScoreMove(int w, int d)
{
    int i;
    int* bp;

    int score;
    int s;

    if (w == W_X) {

        if (CheckWin(xxx) >= 0)		// winning move for X
            return d + 1;			// early wins score more

        w = W_O;
        bp = &ooo;

    }
    else {

        if (CheckWin(ooo) >= 0)		// winning move for O
            return d + 1;

        w = W_X;
        bp = &xxx;
    }

    if (d <= 0)					// can't search deeper -- call it a draw
        return 0;

    if ((xxx | ooo) == 0777)		// board full -- draw
        return 0;

    score = -10;

    for (i = 0; i < 9; ++i) {

        if ((xxx | ooo) & (1 << i))
            continue;

        *bp |= 1 << i;
        s = ScoreMove(w, d - 1);
        *bp &= ~(1 << i);

        if (s > score) {

            score = s;
        }
    }

    return -score;
}

