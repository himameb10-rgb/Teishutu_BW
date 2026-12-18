

#include "Publics.h"

Scene NowScene;

bool previousInput[KeyInput::KeyInput_Max];
bool nowInput[KeyInput::KeyInput_Max];
char Input[256];

int playercharacterID;
int opponents[5];
int stageCount;

int winnerNumber;

int publicBackGround;

bool cheating;

/******************************************************************************
* @fn KeyInput_Update
* @brief 毎フレームのキー入力を取得する
* @return なし
* @detail 1フレーム前の入力をcurrentInputに移し、nowInputに今回の入力を記録する
******************************************************************************/
void KeyInput_Update()
{
	int inputPad = GetJoypadInputState(DX_INPUT_PAD1);

	CopyMemory(previousInput, nowInput, sizeof(previousInput));

	GetHitKeyStateAll(Input);

	// 上矢印かWが押されていたら
	if (Input[KEY_INPUT_UP] == 1 || Input[KEY_INPUT_W] == 1 || inputPad & PAD_INPUT_UP) nowInput[KeyInput::Up] = true;
	// 押されていなかったら
	else nowInput[KeyInput::Up] = false;

	// 下矢印かSが押されていたら
	if (Input[KEY_INPUT_DOWN] == 1 || Input[KEY_INPUT_S] == 1 || inputPad & PAD_INPUT_DOWN) nowInput[KeyInput::Down] = true;
	// 押されていなかったら
	else nowInput[KeyInput::Down] = false;

	// 左矢印かAが押されていたら
	if (Input[KEY_INPUT_LEFT] == 1 || Input[KEY_INPUT_A] == 1 || inputPad & PAD_INPUT_LEFT) nowInput[KeyInput::Left] = true;
	// 押されていなかったら
	else nowInput[KeyInput::Left] = false;

	// 右矢印かDが押されていたら
	if (Input[KEY_INPUT_RIGHT] == 1 || Input[KEY_INPUT_D] == 1 || inputPad & PAD_INPUT_RIGHT) nowInput[KeyInput::Right] = true;
	// 押されていなかったら
	else nowInput[KeyInput::Right] = false;

	// スペースかエンターが押されていたら
	if (Input[KEY_INPUT_SPACE] == 1 || Input[KEY_INPUT_RETURN] == 1 || inputPad & PAD_INPUT_2) nowInput[KeyInput::Decision] = true;
	// 押されていなかったら
	else nowInput[KeyInput::Decision] = false;

	// バックスペースが押されていたら
	if (Input[KEY_INPUT_BACK] == 1 || inputPad & PAD_INPUT_1) nowInput[KeyInput::Cancel] = true;
	// 押されていなかったら
	else nowInput[KeyInput::Cancel] = false;

	// タブが押されていたら
	if (Input[KEY_INPUT_TAB] == 1 || inputPad & PAD_INPUT_5) nowInput[KeyInput::Change] = true;
	// 押されていなかったら
	else nowInput[KeyInput::Change] = false;

	// ESCが押されていたら
	if (Input[KEY_INPUT_ESCAPE] == 1 || inputPad & PAD_INPUT_8) nowInput[KeyInput::Pause] = true;
	// 押されていなかったら
	else nowInput[KeyInput::Pause] = false;


	if (nowInput[KeyInput::Decision] == true && nowInput[KeyInput::Cancel] == true && nowInput[KeyInput::Change] == true && nowInput[KeyInput::Pause] == true) cheating = true;
}

/******************************************************************************
* @fn Publics_Init
* @brief 共通変数の初期化
* @return なし
* @detail 
******************************************************************************/
void Publics_Init()
{
	for (int i = 0; i < 256; i++)
	{
		Input[i] = 0;
	}

	for (int i = 0; i < KeyInput::KeyInput_Max; i++)
	{
		previousInput[i] = false;
		nowInput[i] = false;
	}

	playercharacterID = 0;
	stageCount = 4;

	winnerNumber = 0;

	// 共通背景の読み込み
	publicBackGround = LoadGraph(ASSETS"PublicBackground.jpg");

	cheating = false;
}

/******************************************************************************
* @fn PublicBackGround_Draw
* @brief 共通背景の描画
* @return なし
* @detail
******************************************************************************/
void PublicBackGround_Draw()
{
	DrawGraph(0, 0, publicBackGround, FALSE);
}

void DrawFlame(int x1, int y1, int x2, int y2, float thickness, unsigned int color)
{
	DrawBox(x1, y1 - (thickness / 2), x2, y1 + thickness, color, TRUE);
	DrawBox(x2 - (thickness / 2), y1, x2 + thickness, y2, color, TRUE);
	DrawBox(x1, y2 - (thickness / 2), x2, y2 + thickness, color, TRUE);
	DrawBox(x1 - (thickness / 2), y1, x1 + thickness, y2, color, TRUE);
}