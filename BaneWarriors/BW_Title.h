#pragma once
#include "Publics.h"
#include "Button.h"

#define TITLEBUTTONBOX_WIDTH BUTTONWIDTH + 20								// タイトルのボタンの枠の幅
#define TITLEBUTTONBOX_HEIGHT 240											// タイトルのボタンの枠の高さ
#define TITLEBUTTONBOX_X (SCREENSIZE_X / 2) - ((TITLEBUTTONBOX_WIDTH) / 2)	// タイトルのボタンの枠の左上のｘ
#define TITLEBUTTONBOX_Y titlelogoHeight + 35								// タイトルのボタンの枠の左上のｙ

// タイトルのクラス
class BW_Title : public SceneBase
{
public:
	BW_Title();		// コンストラクタ
	~BW_Title();	// デストラクタ
	Scene Update();	// タイトルの毎フレームの処理
	void Draw();	// タイトルの描画処理
private:
	int movieHandle;

	int	titlelogoHandle;	// ロゴのハンドル
	int titlelogoWidth;		// ロゴの幅を記録する変数
	int titlelogoHeight;	// ロゴの高さを記録する変数

	std::vector<Button*> titleButtons;	// タイトルのボタンをまとめた配列

	bool moviePlaying;
};