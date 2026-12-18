#pragma once
#include "Publics.h"
#include "Sound.h"

class BW_CharacerSelect : public SceneBase
{
public:
	BW_CharacerSelect();
	~BW_CharacerSelect();
	Scene Update();
	void Draw();
public:
	int selectcharacterbeltGraph;

	int selectedcharacternum;

	int beltwidth;
	int beltheight;
	int beltPos_x;
	int beltPos_y;

	int selectedboxCount;
};
