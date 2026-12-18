#include "BallBase.h"
#include "DxLib.h"

/******************************************************************************
* @fn BallBase
* @brief コンストラクタ（初期化処理）
* @return なし
* @detail メンバ変数の初期化、選択状態やフラグのクリアを行います。
******************************************************************************/
BallBase::BallBase()
{
	ballGraph = 0;
	isSelected = false;

	blinkingCount = 0;
	type = 0;

	isDroping = false;
	dropCount = 0;

	deleteFlag = false;
	deleteblinkingCount = 0;
	deleteblinkingTimer = 30;
}

/******************************************************************************
* @fn ~BallBase
* @brief デストラクタ（解放処理）
* @return なし
* @detail ボールが保持しているグラフィックリソース（DxLibのハンドル）を解放します。
******************************************************************************/
BallBase::~BallBase()
{
	
}

/******************************************************************************
* @fn Draw
* @brief ボールの描画処理
* @param Pos_x 描画基準位置（X座標）
* @param Pos_y 描画基準位置（Y座標）
* @return なし
* @detail 非選択時は落下量を考慮して通常描画し、選択時はフレームカウントを元に点滅描画を行います。
******************************************************************************/
void BallBase::Draw(int Pos_x, int Pos_y)
{
	if (deleteFlag)
	{
		if ((deleteblinkingCount % 10) < 5)
		{
			DrawExtendGraph(Pos_x, Pos_y, Pos_x + BALLSIZE, Pos_y + BALLSIZE, ballGraph, TRUE);
		}

		deleteblinkingCount++;
		if (deleteblinkingCount == 10) deleteblinkingCount = 0;

		deleteblinkingTimer--;
	}
	else if (isSelected)
	{
		if ((blinkingCount % 30) < 20)
		{
			DrawExtendGraph(Pos_x, Pos_y, Pos_x + BALLSIZE, Pos_y + BALLSIZE, ballGraph, TRUE);
		}

		blinkingCount++;
		if (blinkingCount == 30) blinkingCount = 0;
	}
	else
	{
		DrawExtendGraph(Pos_x, Pos_y + dropCount, Pos_x + BALLSIZE, Pos_y + BALLSIZE + dropCount, ballGraph, TRUE);
	}
}

/******************************************************************************
* @fn ChangeSelected
* @brief 選択状態の変更
* @param change 選択状態にするかどうかのフラグ（true: 選択中 / false: 非選択）
* @return なし
* @detail ボールの選択状態を更新します。trueが渡された場合は点滅用のカウントをリセットします。
******************************************************************************/
void BallBase::ChangeSelected(bool change)
{
	isSelected = change;

	if (change == true) blinkingCount = 0;
}

/******************************************************************************
* @fn GetType
* @brief ボールの種類（タイプ）を取得
* @return ボールの種類を表す整数（BallType列挙型に依存）
* @detail オブジェクトがどの属性のボール（攻撃、回復など）であるかを返します。
******************************************************************************/
int BallBase::GetType()
{
	return type;
}

/******************************************************************************
* @fn ChangeDroping
* @brief 落下フラグの変更
* @param change 落下中かどうかのフラグ（true: 落下中 / false: 停止）
* @return なし
* @detail ボールの落下状態を更新します。false（落下停止）が渡された場合は、落下距離カウントをリセットします。
******************************************************************************/
void BallBase::ChangeDroping(bool change)
{
	isDroping = change;

	if (change == false)
	{
		dropCount = 0;
	}
}

/******************************************************************************
* @fn GetDroping
* @brief 落下フラグの取得
* @return ボールが落下中であればtrue、そうでなければfalse
* @detail 現在ボールが落下アニメーション中であるかどうかを判定するために使用します。
******************************************************************************/
bool BallBase::GetDroping()
{
	return isDroping;
}

/******************************************************************************
* @fn AddDropCount
* @brief 落下距離（アニメーション用）の加算
* @return なし
* @detail ボールのサイズ（BALLSIZE）を基準とした一定値を落下カウントに加算し、描画位置を下げます。
******************************************************************************/
void BallBase::AddDropCount()
{
	dropCount += BALLSIZE / 10;
}

/******************************************************************************
* @fn GetDropCount
* @brief 落下距離（アニメーション用）の取得
* @return 現在の落下距離のドット数
* @detail 描画時に本来の座標からどれだけ下方にずらして描画するかを決定するピクセル数を返します。
******************************************************************************/
int BallBase::GetDropCount()
{
	return dropCount;
}

void BallBase::ChangeDeleteFlag(bool change)
{
	deleteFlag = change;
}

bool BallBase::GetDeleteFlag()
{
	return deleteFlag;
}

int BallBase::GetDeleteBlinkingTimer()
{
	return deleteblinkingTimer;
}