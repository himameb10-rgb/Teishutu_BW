#include "BW_Result.h"
#include "Characters.h"

BW_Result::BW_Result()
{
	messagewindowGraph = LoadGraph(ASSETS"MessageWindow.png");
	if (winnerNumber == playercharacterID) message = character[winnerNumber]->GetMessage(PLAYER);
	else message = character[winnerNumber]->GetMessage(ENEMY);

	isbuttondrowing = false;

	resultButtons.push_back(new Button((SCREENSIZE_X / 2) - (BUTTONWIDTH / 2), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 10), "再戦", Scene::WaitFight, SEs::DecisionSE));
	resultButtons.push_back(new Button((SCREENSIZE_X / 2) - (BUTTONWIDTH / 2), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 10) + (BUTTONHEIGHT + 10), "タイトル", Scene::Title, SEs::DecisionSE));
	resultButtons.push_back(new Button((SCREENSIZE_X / 2) - (BUTTONWIDTH / 2), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 10) + (2 * (BUTTONHEIGHT + 10)), "終了", Scene::End, SEs::DecisionSE));

	selectNumber = 0;
	resultButtons[selectNumber]->ChangeSelected(true);
}

BW_Result::~BW_Result()
{
	DeleteGraph(messagewindowGraph);
}

Scene BW_Result::Update()
{
	if (winnerNumber == playercharacterID)
	{
		if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
		{
			if (stageCount == LASTSTAGE) return Scene::Ending;
			else
			{
				stageCount++;

				return Scene::WaitFight;
			}
		}
	}
	else
	{
		if (!isbuttondrowing)
		{
			if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
			{
				isbuttondrowing = true;
			}
		}
		else
		{
			return ButtonUpdate(resultButtons);
		}
	}

	return NowScene;
}

void BW_Result::Draw()
{
	PublicBackGround_Draw();

	int chara_x, chara_y;	// 描画する位置
	int chara_width, chara_height;	// キャラ画像の幅と高さ
	character[winnerNumber]->GetBigCharacterGraphSize(chara_width, chara_height);	// 幅と高さを取得
	chara_x = (SCREENSIZE_X / 2) - (chara_width / 2);	// キャラ画像の真ん中が中央に来る位置
	chara_y = 0;
	// 選択中のキャラを画面中央に描画
	character[winnerNumber]->DrawCharacter(chara_x, chara_y);

	if (!isbuttondrowing)
	{
		int message_x, message_y;
		int message_width, message_height;
		GetGraphSize(messagewindowGraph, &message_width, &message_height);
		message_x = (SCREENSIZE_X / 2) - (message_width / 2);
		message_y = SCREENSIZE_Y - message_height;
		DrawGraph(message_x, message_y, messagewindowGraph, TRUE);

		DrawString(message_x + 80, message_y + 50, message.c_str(), GetColor(255, 255, 255));
	}
	else
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		DrawBox(0, 0, SCREENSIZE_X, SCREENSIZE_Y, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 155);	// 透明度を約50%にする
		DrawBox(0, 0, SCREENSIZE_X, SCREENSIZE_Y, GetColor(0, 0, 0), TRUE);	// 画面全体を半透明の黒で覆う
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);	// 透明度をもとに戻す

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 200);	// 透明度を約80%にする
		DrawBox((SCREENSIZE_X / 2) - ((BUTTONWIDTH / 2) + 10), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 15),
			(SCREENSIZE_X / 2) + ((BUTTONWIDTH / 2) + 10), (SCREENSIZE_Y / 2) + ((BUTTONHEIGHT * 1.5f) + 15), GetColor(0, 0, 0), TRUE);	// 画面中央にボタンを配置する箱を描画する
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);	// 透明度をもとに戻す
		DrawFlame((SCREENSIZE_X / 2) - ((BUTTONWIDTH / 2) + 10), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 15),
			(SCREENSIZE_X / 2) + ((BUTTONWIDTH / 2) + 10), (SCREENSIZE_Y / 2) + ((BUTTONHEIGHT * 1.5f) + 15), 3.0f, GetColor(255, 255, 0));	// 箱を黄色い枠で覆う

		ButtonDraw(resultButtons);
	}
}