#include "Button.h"
#include "Publics.h"

/******************************************************************************
* @fn Button::Button
* @brief ボタンのコンストラクタ
* @param x : 左上のx
* @param y : 左上のy
* @param text : ボタンに表示するテキスト
* @param retur : クリックされたときの移動先のScene
* @return なし
* @detail 引数で受け取ったものを自身の変数に格納する
******************************************************************************/
Button::Button(int x, int y, std::string text , Scene retur, SEs sound)
{
	Pos_x = x;
	Pos_y = y;
	Text = text;
	Return = retur;
	isSelected = false;
	Sound = sound;
}

/******************************************************************************
* @fn Button::Draw
* @brief ボタンの描画処理
* @return なし
* @detail 変数にある x, y , 定数定義の幅と高さ、をもとにボタンを描画 
******************************************************************************/
void Button::Draw()
{
	if (isSelected)
	{
		DrawBox(Pos_x, Pos_y, Pos_x + BUTTONWIDTH, Pos_y + BUTTONHEIGHT, GetColor(255, 0, 0), TRUE);
	}

	DrawString((SCREENSIZE_X / 2) - (((Text.length() / 2) * DEFAULTFONTSIZE) / 2), Pos_y + 20, Text.c_str(), GetColor(255, 255, 255));
}

/******************************************************************************
* @fn Button::Clicked
* @brief ボタンがクリックされたときの処理
* @return なし
* @detail 変数に格納してあるSceneを返す
******************************************************************************/
Scene Button::Clicked()
{
	SE_Play(Sound);

	return Return;
}

/******************************************************************************
* @fn Button::ChangeSelected
* @brief isSelectedを変更する
* @return なし
* @detail isSelectedを引数で受け取ったものに変更する
******************************************************************************/
void Button::ChangeSelected(bool change)
{
	isSelected = change;
}

int selectNumber = 0;

Scene ButtonUpdate(std::vector<Button*>& reseavebuttons)
{
	/*std::vector<Button*> buttons = reseavebuttons;*/

	// 上が、前フレームに押されていなくて、現在フレームに押されていたら
	if (previousInput[KeyInput::Up] == false && nowInput[KeyInput::Up] == true)
	{
		// 選ばれてるボタンの番号を1減らす
		selectNumber--;
		// 番号がマイナスになったら、最大値にする
		if (selectNumber < 0) selectNumber = reseavebuttons.size() - 1;

		// 番号変更後の選ばれてるボタンのisSelectedをtrueにし、ほかのボタンのisSelectedをfalseにする
		reseavebuttons[selectNumber]->ChangeSelected(true);
		for (int i = 0; i < reseavebuttons.size(); i++)
		{
			if (i != selectNumber) reseavebuttons[i]->ChangeSelected(false);
		}
	}

	// 下が、前フレームに押されていなくて、現在フレームに押されていたら
	if (previousInput[KeyInput::Down] == false && nowInput[KeyInput::Down] == true)
	{
		// 選ばれてるボタンの番号を1増やす
		selectNumber++;
		// 番号が最大値を超えていたらになったら、0にする
		if (selectNumber == reseavebuttons.size()) selectNumber = 0;

		// 番号変更後の選ばれてるボタンのisSelectedをtrueにし、ほかのボタンのisSelectedをfalseにする
		reseavebuttons[selectNumber]->ChangeSelected(true);
		for (int i = 0; i < reseavebuttons.size(); i++)
		{
			if (i != selectNumber) reseavebuttons[i]->ChangeSelected(false);
		}
	}

	// 決定が、前フレームに押されていなくて、現在フレームに押されていたら
	if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
	{
		return reseavebuttons[selectNumber]->Clicked();
	}

	return NowScene;
}

void ButtonDraw(std::vector<Button*>& reseavebuttons)
{
	for (int i = 0; i < reseavebuttons.size(); i++)
	{
		reseavebuttons[i]->Draw();
	}
}

void ButtonDelete(std::vector<Button*>& reseavebuttons)
{
	for (int i = 0; i < reseavebuttons.size(); i++)
	{
		delete reseavebuttons[i];
		reseavebuttons[i] = nullptr;
	}
}