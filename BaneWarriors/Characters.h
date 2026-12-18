#pragma once
#include "CharacterBase.h"

#define CHARACTERGRAPH "CharacterGraph/"	// キャラクター関連の画像が入ってるファイルを指定

// キャラクターの種類
enum CharactersID
{
	Kutinawa_Hube,
	Momotari_Maturi,
	Hali,
	Gama,
	Dominica,
	Maggot,
	Characters_Max
};

// キャラクターをまとめた配列
//extern CharacterBase* character[Characters_Max];
extern CharacterBase* character[];

// キャラクターアイコンの幅と高さ
extern int iconWidth;
extern int iconHeight;

// キャラクター実体の生成
void Characters_Init();

// 蛇のクラス
class KUTINAWA_HUBE : public CharacterBase
{
public:
	KUTINAWA_HUBE();
};

// 百足のクラス
class MOMOTARI_MATSURI : public CharacterBase
{
public:
	MOMOTARI_MATSURI();
};

// ハリのクラス
class HALI : public CharacterBase
{
public:
	HALI();
};

// ガマのクラス
class GAMA : public CharacterBase
{
public:
	GAMA();
};

// ドミニカのクラス
class DOMINICA : public CharacterBase
{
public:
	DOMINICA();
};

// マーゴットのクラス
class MAGGOT : public CharacterBase
{
public:
	MAGGOT();
};