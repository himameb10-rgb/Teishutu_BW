#pragma once

#include "Publics.h"
#include <string>

// タイトルのクラス
class BW_Credits : public SceneBase
{
public:
	BW_Credits();		// コンストラクタ
	~BW_Credits();	// デストラクタ
	Scene Update();	// タイトルの毎フレームの処理
	void Draw();	// タイトルの描画処理
private:
	std::string creditsText;
	int drawPos_x;
	int drawPos_y;
	std::string skipText;
};