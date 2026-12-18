#pragma once
#include "DxLib.h"
#include "Publics.h"
#include "SpecialMove.h"
#include <string>
#include "Puzzle.h"
#include <vector>

enum Specials
{
	Special_1,
	Special_2,
	Special_3,
	Special_4,
	Special_Max
};

enum CharacterGraphs
{
	BigCharacter,	// 全体的に使うキャラ画像
	SmallCharacter,	// インゲーム中に使うキャラ画像
	Icon,			// キャラアイコンの画像
	NamePlate,		// ネームプレートの画像
	Explanation,	// キャラ説明の画像
	Hp,				// hpバーの画像
	Special,
	Ending,
	Graphs_Max
};

enum CharacterStatus
{
	MaxHP,
	HP,
	DefenseArmor,
	StanArmor,
	SpecialGauge,
	Status_Max
};

enum AbnormalType
{
	RedBallTrap,
	AddAttackToStan,
	PerfectDefense,
	StatusZero,
	DefautAttackUp,
	IfStanIgnoresDefense,
	Poison,
	UltimatePowerUp,
	HalfDamageHeal,
	isStan,
	Abnormal_Max
};

typedef struct
{
	bool flag;
	int count;
}Abnormal;

#define PLAYER_DAMAGEEFFECT_POS_X 100
#define ENEMY_DAMAGEEFFECT_POS_X SCREENSIZE_X - 350
#define DAMAGEEFFECT_POS_Y 300

#define DAMAGEEFFECTTIME 90;

class DamageEffect
{
public:
	DamageEffect(int decreaseHP, int decreaseArmor, int HealHP, int drawPos_x, int drawPos_y);
	void Update();
	void Draw();
	int GetTimer();
protected:
	int hp_damage;
	int armor_damage;
	int hp_heal;
	int timer;

	int drawpos_x;
	int drawpos_y;
};

class CharacterBase
{
public:
	CharacterBase();	// キャラクター全体のコンストラクタ

	virtual void Reset(bool isPlayer);

	// 描画処理
	virtual void DrawCharacter(int x, int y);	// 指定した位置にキャラクターを描画
	virtual void DrawCharacter_InGame(bool enemy);	// インゲーム中のキャラクター描画	
	virtual void DrawIcon(int x, int y);	// キャラクターアイコンを描画する
	virtual void DrawNamePlate();	// キャラクターのネームプレートを描画する
	virtual void DrawExplanation(int beltend_x);	// キャラクターの説明を描画
	virtual void DrawHP(bool enemy);
	virtual void DrawSpecials(int Pos_x, int Pos_y, bool drawcursor);
	virtual void DrawGuage(int Pos_x, int Pos_y);
	virtual void DrawSpecialGraph();
	virtual void DrawAbnormal_Icon(int Pos_x, int Pos_y);

	// 外部から情報を取得するための関数
	virtual int GetRival();
	virtual void GetBigCharacterGraphSize(int& width, int& height);
	virtual void GetSmallCharacterGraphSize(int& width, int& height);
	virtual void GetHpGraphSize(int& width, int& height);
	virtual int GetWaitFightIconPos(bool x);
	virtual int GetStatus(CharacterStatus status);
	virtual std::string GetMessage(bool isPlayer);
	virtual bool GetisPuzzlePlaying();
	virtual SpecialMoveBase* GetPlayingSpecial();
	virtual bool GetAbnormal(AbnormalType abnormal);
	virtual int GetAbnormalTurn(AbnormalType abnormal);
	virtual int GetDecreasedHp();
	virtual int GetEndingGraph();
	virtual std::vector<std::string> GetEndingText();
	virtual void ChangeNowEnemyID(int enemyID);
	virtual int GetNowEnemyID();
	virtual SpecialMoveBase* GetSpecialMove(int num);
	virtual std::vector<DamageEffect*>& GetDamageEffect();

	// 通常のダメージ処理
	virtual void TakeDamage(int damage);

	// HPに関する処理
	virtual void DecreaseHP(int damage);
	virtual void HealHP(int healpower);
	virtual int HealPowerUp(int amount);

	// 攻撃力に関する処理
	virtual int AttackPowerUp(int amount);

	// 防御に関する処理
	virtual void DecreaseDefenseArmor(int& damage);
	virtual void AddDefenseArmor(int defencepower);
	virtual int DefensePowerUp(int amount);

	// スタンに関する処理
	virtual void TakeStan(int stanpower);
	virtual int StanPowerUp(int amount);

	// 必殺に関する処理
	virtual void ChangeSpecialSelected(int num, bool change);
	virtual void ChangeToActivation_Special(int num);
	virtual void ChangeToinactivation_Special();
	virtual void DecreaseSpecialGauge(int cost);
	virtual void AddSpecialGauge(int specialpower);
	virtual int SpecialPowerUp(int amount);
	

	virtual void CreatePuzzle();
	virtual void DeletePuzzle();
	virtual Puzzle* GetPuzzle();

	virtual void ChangeisPuzzlePlaying(bool chnage); 
	virtual void StartupAbnormal(AbnormalType abnormal, int turn);
	virtual void CountAbnormal();
	virtual void ResetDecreasedHp();

	virtual void SetDamageEffect(int decreaseHP, int decreaseArmor, int HealHP, int drawPos_x, int drawPos_y);
	virtual int GetDagamaDrawPos(bool isX);
protected:
	// 画像をまとめた配列
	int graphs[CharacterGraphs::Graphs_Max];
	int abnormal_IconGraphs[AbnormalType::Abnormal_Max];

	// 不変のステータス
	int maxhp;					// キャラクターの最大HP
	int defaultattack;			// キャラクターの基礎攻撃力
	int defaultdefense;			// キャラクターの基礎防御力
	int defaultstanpower;		// キャラクターの基礎スタン力

	// 変動するステータス
	int hp;						// キャラクターのHP
	int defensearmor;			// キャラクターの防御値
	int stanarmor;				// キャラクターのスタン耐性値
	int specialgauge;			// キャラクターの必殺技ゲージ

	int waitfightIconPos_x;
	int waitfightIconPos_y;

	SpecialMoveBase* specialmoves[Specials::Special_Max];

	int rivalID;
	int nowenemyID;

	std::string playermessage[3];
	std::string enemymessage;
	
	Puzzle* puzzle;
	bool isPuzzlePlaying;

	SpecialMoveBase* playingSpecial;

	Abnormal abnormals[AbnormalType::Abnormal_Max];

	int decreasedeHp;

	std::vector<std::string> endingText;

	std::vector<DamageEffect*> damageeffects;
	int damagedrawpos_x;
	int damagedrawpos_y;
};
