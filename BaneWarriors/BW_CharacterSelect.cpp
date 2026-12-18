#include "BW_CharacterSelect.h"
#include "Characters.h"
#include <cmath>

/******************************************************************************
* @fn BW_CharacerSelect::BW_CharacerSelect
* @brief キャラクター選択画面のコンストラクタ
* @return なし
* @detail 画像の読み込み、キャラクターアイコンの並ぶベルトの幅、高さ、位置を決定する
******************************************************************************/
BW_CharacerSelect::BW_CharacerSelect()
{
	// ベルトの画像の読み込み
	selectcharacterbeltGraph = LoadGraph(ASSETS"CharacterScelectBelt.png");

	// 選ばれているキャラの番号を０にする
	selectedcharacternum = 0;

	// ベルトの幅と高さを取得
	GetGraphSize(selectcharacterbeltGraph, &beltwidth, &beltheight);
	// ベルトの位置は中心。高さは適当
	beltPos_x = (SCREENSIZE_X / 2) - (beltwidth / 2);
	beltPos_y = SCREENSIZE_Y - (beltheight + 32);

	// 選択中のキャラを光らせるアニメーションのカウントを０にする
	selectedboxCount = 0;
}

/******************************************************************************
* @fn BW_CharacerSelect::~BW_CharacerSelect
* @brief キャラクター選択画面のデストラクタ
* @return なし
* @detail 背景とベルトの画像の破棄
******************************************************************************/
BW_CharacerSelect::~BW_CharacerSelect()
{
	DeleteGraph(selectcharacterbeltGraph);
}

/******************************************************************************
* @fn BW_CharacerSelect::Update
* @brief 毎フレーム実行する処理
* @return Enterが押されたら戦闘前画面シーン、ESCが押されていたらタイトルシーン、何もなければ現在シーン
* @detail キャラクター選択の入力の受付け
******************************************************************************/
Scene BW_CharacerSelect::Update()
{
	// キャンセルが押されていたらタイトルに戻る
	if (previousInput[KeyInput::Cancel] == false && nowInput[KeyInput::Cancel] == true) return Scene::Title;

	// 右が、前フレームに押されていなくて、現在フレームに押されていたら
	if (previousInput[KeyInput::Right] == false && nowInput[KeyInput::Right] == true)
	{
		// 選択中のキャラを一つ右のキャラにする
		selectedcharacternum++;
		// キャラクターの上限に達していたら最初（一番左）のキャラに戻す
		if (selectedcharacternum == Characters_Max) selectedcharacternum = 0;
	}

	// 左が、前フレームに押されていなくて、現在フレームに押されていたら
	if (previousInput[KeyInput::Left] == false && nowInput[KeyInput::Left] == true)
	{
		// 選択中のキャラを一つ左のキャラにする
		selectedcharacternum--;
		// キャラクターの下限に達していたら最後（一番右）のキャラにする
		if (selectedcharacternum < 0) selectedcharacternum = Characters_Max - 1;
	}

	// 決定が、前フレームに押されていなくて、現在フレームに押されていたら
	if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
	{
		SE_Play(SEs::CharacterSelectSE);

		// 選択中のキャラクターをプレイヤーキャラクターにする
		playercharacterID = selectedcharacternum;

		// 対戦相手の配列を無効な数で初期化する
		for (int i = 0; i < 5; i++)
		{
			opponents[i] = CharactersID::Characters_Max;
		}

		// 全キャラクターから自身とライバルを除いた回数繰り返す
		for (int i = 0; i < 4;)
		{
			// ランダムで人キャラの番号を取得する
			int charaNum = GetRand(CharactersID::Characters_Max - 1);

			// 選ばれた番号が自身でもライバルでもなければ
			if (charaNum != playercharacterID && charaNum != character[playercharacterID]->GetRival())
			{
				// 今まで選ばれた人数分繰り返す
				for (int j = 0; j <= i; j++)
				{
					// もし既に選ばれたキャラと今回選ばれたキャラの番号がかぶっていたら
					if (charaNum == opponents[j])
					{
						// ループを抜ける（ランダムで番号を取得するところからやり直す）
						break;
					}

					// かぶらずキャラクターの番号が入っていないところまで来たら
					if (j == i)
					{
						// 今回選ばれたキャラクターの番号を対戦相手の配列に入れる
						opponents[i] = charaNum;
						// 大きいループのカウントを進める
						i++;
						break;
					}
				}
			}
		}

		// プレイヤーキャラクターのライバルキャラを最後の対戦相手にする
		opponents[4] = character[playercharacterID]->GetRival();

		// 対戦前画面のシーンを返す
		return Scene::WaitFight;
	}

	// 何もなければ現在シーンを返す
	return NowScene;
}

/******************************************************************************
* @fn BW_CharacerSelect::Draw
* @brief キャラクター選択画面の描画処理
* @return なし
* @detail キャラ絵、名前、説明、全キャラのアイコンが表示される。選択中のキャラアイコンは黄色に点滅する
******************************************************************************/
void BW_CharacerSelect::Draw()
{
	// 共通背景の描画
	PublicBackGround_Draw();

	int x, y;	// 描画する位置
	int width, height;	// キャラ画像の幅と高さ
	character[selectedcharacternum]->GetBigCharacterGraphSize(width, height);	// 幅と高さを取得
	x = (SCREENSIZE_X / 2) - (width / 2);	// キャラ画像の真ん中が中央に来る位置
	y = 0;	
	// 選択中のキャラを画面中央に描画
	character[selectedcharacternum]->DrawCharacter(x, y);
	// ベルトの描画。位置はコンストラクタで指定
	DrawGraph(beltPos_x, beltPos_y, selectcharacterbeltGraph, TRUE);
	// アイコンとアイコンを光らせる処理
	// キャラが６体のため、アイコン３つ分左の位置化に最初位置を設定。高さは適当（今はベルトの中央になっている）
	int iconPos_x = (SCREENSIZE_X / 2) - (iconWidth * 3);
	int iconPos_y = beltPos_y + 32;
	// キャラクター数分繰り返す
	for (int i = 0; i < Characters_Max; i++)
	{
		// キャラクターアイコンを指定の位置に描画
		character[i]->DrawIcon(iconPos_x, iconPos_y);

		// もしこの番号のキャラが選択中なら
		if (i == selectedcharacternum)
		{
			// 透過設定。透過率は255分の10から90を行き来する
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, 50 + 40 * sin(selectedboxCount * 0.1f));
			// 黄色い箱を描画
			DrawBox(iconPos_x, iconPos_y, iconPos_x + iconWidth, iconPos_y + iconHeight, GetColor(255, 255, 0), TRUE);
			// 透過設定をもとに戻す
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			// 透過率を決めるカウントを進める
			selectedboxCount++;
			// 霧の良いところまでカウントが進んだら大きくなりすぎるのを防ぐため０に戻す
			if (selectedboxCount > 126) selectedboxCount = 0;
		}

		// 描画位置をアイコン一つ分右にずらす
		iconPos_x += iconWidth;
	}

	// ネームプレートの描画
	character[selectedcharacternum]->DrawNamePlate();
	// 説明の描画
	character[selectedcharacternum]->DrawExplanation(beltPos_x + beltwidth);
}