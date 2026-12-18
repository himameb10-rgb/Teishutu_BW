#pragma once
#include "DxLib.h"
#include "Scene.h"

#define SCREENSIZE_X 1920	// 画面の横ピクセル数
#define SCREENSIZE_Y 1080	// 画面の縦のピクセル数
#define COLORBITDEPTH 32	// SetGraphMode 色調
#define FRAME_TIME 16		// 処理フレーム(16ms ≒ 60fps)

#define ASSETS "Assets/"		// 画像や音源の保管場所。これに追加で名前を入れて指定する

#define DEFAULTFONTSIZE 16 * 3	// デフォルトのフォントサイズ

#define PLAYER true
#define ENEMY false

#define LASTSTAGE 4

extern Scene NowScene; // 現在のシーンを格納する

enum KeyInput
{
	Up,
	Down,
	Left,
	Right,
	Decision,
	Cancel,
	Change,
	Pause,
	KeyInput_Max
};

extern bool previousInput[KeyInput::KeyInput_Max];	// 前フレームのマウスの入力情報
extern bool nowInput[KeyInput::KeyInput_Max];
extern char Input[256];		// 今回フレームのマウスの入力情報

// 毎フレームのキー入力を取得
void KeyInput_Update();

extern int playercharacterID;	// プレイヤーが操作するキャラクターの配列番号
extern int opponents[5];	// 対戦順の配列（各キャラのライバルは最後に戦う）
extern int stageCount;	// 対戦回数

extern int winnerNumber;

extern int publicBackGround;	// 全体の共通背景（タイトル、スタッフロール以外）

// 共通変数の初期化
void Publics_Init();

// 共通背景の描画
void PublicBackGround_Draw();

void DrawFlame(int x1, int y1, int x2, int y2, float thickness, unsigned int color);


extern bool cheating;
