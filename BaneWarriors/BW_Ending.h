#pragma once
#include "Publics.h"
#include <string>
#include <vector>

class BW_Ending : public SceneBase
{
public:
	BW_Ending();		// コンストラクタ
	~BW_Ending();	// デストラクタ
	Scene Update();	// タイトルの毎フレームの処理
	void Draw();	// タイトルの描画処理
private:
	int backgroundHandle;
	int messagewindowGraph;

	std::vector<std::string> endingText;

	int textCount;
};