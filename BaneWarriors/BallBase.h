#pragma once

#define BALLSIZE 86	// ボールの描画時のサイズ

class BallBase
{
public:
	BallBase();	// コンストラクタ（初期化処理）
	~BallBase();	// デストラクタ（解放処理）
	void Draw(int Pos_x, int Pos_y);	//ボールの描画処理
	void ChangeSelected(bool change);	// 選択状態の変更
	int GetType();	// ボールの種類（タイプ）を取得
	void ChangeDroping(bool change);	// 落下フラグの変更
	bool GetDroping();	// 落下フラグの取得
	void AddDropCount();	// 落下距離（アニメーション用）の加算
	int GetDropCount();	// 落下距離（アニメーション用）の取得
	void ChangeDeleteFlag(bool change);
	bool GetDeleteFlag();
	int GetDeleteBlinkingTimer();
protected:
	int ballGraph;	// ボールの画像ハンドル
	int type;	// ボールのタイプ（攻撃、防御　等）

	bool isSelected;	// 選択されてるかのフラグ(true: 選択中 / false: 非選択)
	int blinkingCount;	// 選択中の点滅の感覚を管理するためのカウント

	bool isDroping;	// 落下中かのフラグ(true: 落下中 / false: 停止)
	int dropCount;	// 落下距離を管理する

	bool deleteFlag;
	int deleteblinkingCount;
	int deleteblinkingTimer;
};