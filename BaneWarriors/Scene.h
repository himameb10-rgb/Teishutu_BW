#pragma once
#include "DxLib.h"

enum class Scene
{
	Title,
	SelectCharacter,
	WaitFight,
	RivalTalk,
	Fight,
	Result,
	Ending,
	Credits,
	End,
	None
};

class SceneBase
{
public:
	virtual Scene Update() = 0;	// [純粋仮想関数], = 0 と書くことで必ず実装しなければならない
	virtual void Draw() = 0;
	virtual ~SceneBase() {}	// デスストラクタ
};
