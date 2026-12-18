#pragma once
#include "Scene.h"
#include "Characters.h"

class BW_WaitFight : public  SceneBase
{
public:
	BW_WaitFight();
	~BW_WaitFight();
	Scene Update();
	void Draw();
private:
	int backgroundGraph;
	int XGraph;
	int arrow_SquareGraph;
	int arrow_ArrowGraph;
	int arrowquantity;
	int addarrowquantityCount;
};