#pragma once

#include "resource.h"


enum who {

	W_NONE = 0,
	W_X,
	W_O
};

enum gamestate {

	S_NONE = 0,
	S_PLAY,
	S_WON,
	S_DRAW
};

class TTT
{
public:
	TTT();
	virtual ~TTT();

	void NewGame();
	int CheckWin(int bits);
	int PickMove(int w);
	int ScoreMove(int w, int d);

	int xxx;		// 9 bits
	int ooo;		// 9 bits

	enum who whoami;
	int depth;		// search depth

	enum gamestate	state;	// what's up doc?
	int win;				// won line, if any
};

