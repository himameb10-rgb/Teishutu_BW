#pragma once
#include "Scene.h"
#include <string>
#include <vector>
#include "Sound.h"

#define BUTTONWIDTH 288	// ボタンの幅
#define BUTTONHEIGHT 92	// ボタンの高さ

class Button
{
public:
	Button(int x, int y, std::string text, Scene retur, SEs sound);	// ボタンのコンストラクタ
	void Draw();		// ボタンの描画処理
	Scene Clicked();	// ボタンがクリックされたときの処理
	void ChangeSelected(bool change);	// isSelectedを変更する関数
private:
	int Pos_x;	// ボタンの左上のｘ
	int Pos_y;	// ボタンの左上のｙ
	std::string Text;	// ボタンに表示するテキスト
	Scene Return;		// ボタンをクリックされたときに返すScene
	bool isSelected;	// ボタンが選択されているかのフラグ 
	SEs Sound;
};

extern int selectNumber;

Scene ButtonUpdate(std::vector<Button*>& reseavebuttons);

void ButtonDraw(std::vector<Button*>& reseavebuttons);

void ButtonDelete(std::vector<Button*>& reseavebuttons);