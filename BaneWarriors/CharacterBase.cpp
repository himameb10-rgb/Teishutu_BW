#include "CharacterBase.h"

#define DRAWHPMISALIGNMENT_X 16
#define DRAWHPMISALIGNMENT_Y 33
#define DRAWMAXHPWIDTH 889
#define DRAWHPHEIGHT 37

/******************************************************************************
* @fn CharacterBase::CharacterBase
* @brief キャラクター全体のコンストラクタ
* @return なし
* @detail すべての変数を0で初期化　(細かい設定は各キャラクターのクラスで行う)
******************************************************************************/
CharacterBase::CharacterBase()
{
	graphs[CharacterGraphs::BigCharacter] = 0;
	graphs[CharacterGraphs::SmallCharacter] = 0;
	graphs[CharacterGraphs::Icon] = 0;
	graphs[CharacterGraphs::NamePlate] = 0;
	graphs[CharacterGraphs::Explanation] = 0;
	graphs[CharacterGraphs::Hp] = 0;
	graphs[CharacterGraphs::Special] = 0;
	graphs[CharacterGraphs::Ending] = 0;
 
	maxhp = 100;
	hp = maxhp;
	defaultattack = 6;
	defaultdefense = 5;
	defaultstanpower = 4;
	defensearmor = 50;
	stanarmor = 100;
	specialgauge = 0;

	waitfightIconPos_x = 0;
	waitfightIconPos_y = 0;

	rivalID = 0;
	nowenemyID = 0;

	puzzle = nullptr;
	isPuzzlePlaying = true;

	playingSpecial = nullptr;

	for (int i = 0; i < AbnormalType::Abnormal_Max; i++)
	{
		abnormals[i].count = 0;
		abnormals[i].flag = false;
	}

	abnormal_IconGraphs[AbnormalType::RedBallTrap] = LoadGraph(ASSETS"RedBallTrap_Icon.png");
	abnormal_IconGraphs[AbnormalType::AddAttackToStan] = LoadGraph(ASSETS"AddAttackToStan_Icon.png");	
	abnormal_IconGraphs[AbnormalType::PerfectDefense] = LoadGraph(ASSETS"PerfectDefense_Icon.png");
	abnormal_IconGraphs[AbnormalType::StatusZero] = LoadGraph(ASSETS"StatusZero_Icon.png");
	abnormal_IconGraphs[AbnormalType::DefautAttackUp] = LoadGraph(ASSETS"DefautAttackUp_Icon.png");
	abnormal_IconGraphs[AbnormalType::IfStanIgnoresDefense] = LoadGraph(ASSETS"IfStanIgnoresDefense_Icon.png");
	abnormal_IconGraphs[AbnormalType::Poison] = LoadGraph(ASSETS"Poison_Icon.png");
	abnormal_IconGraphs[AbnormalType::UltimatePowerUp] = LoadGraph(ASSETS"UltimatePowerUp_Icon.png");
	abnormal_IconGraphs[AbnormalType::HalfDamageHeal] = LoadGraph(ASSETS"HalfDamageHeal_Icon.png");
	abnormal_IconGraphs[AbnormalType::isStan] = LoadGraph(ASSETS"isStan_Icon.png");

	decreasedeHp = 0;
}

void CharacterBase::Reset(bool isPlayer)
{
	hp = maxhp;
	defensearmor = 50;
	stanarmor = 100;
	specialgauge = 0;

	for (int i = 0; i < AbnormalType::Abnormal_Max; i++)
	{
		abnormals[i].flag = false;
		abnormals[i].count = 0;
	}

	isPuzzlePlaying = true;

	decreasedeHp = 0;

	if (isPlayer)
	{
		damagedrawpos_x = PLAYER_DAMAGEEFFECT_POS_X;
		damagedrawpos_y = DAMAGEEFFECT_POS_Y;
	}
	else
	{
		damagedrawpos_x = ENEMY_DAMAGEEFFECT_POS_X;
		damagedrawpos_y = DAMAGEEFFECT_POS_Y;
	}

	playingSpecial = nullptr;

	for (int i = 0; i < Specials::Special_Max; i++)
	{
		specialmoves[i]->ChangeisPlaying(false);
	}
}

void CharacterBase::DrawCharacter(int x, int y)
{
	DrawGraph(x, y, graphs[CharacterGraphs::BigCharacter], TRUE);
}

void CharacterBase::DrawCharacter_InGame(bool enemy)
{
	int hpwidth, hpheight;
	GetGraphSize(graphs[CharacterGraphs::Hp], &hpwidth, &hpheight);
	int charawidth, charaheight;
	GetGraphSize(graphs[CharacterGraphs::SmallCharacter], &charawidth, &charaheight);

	if (!enemy) DrawGraph(0, hpheight, graphs[CharacterGraphs::SmallCharacter], TRUE);
	else DrawGraph(SCREENSIZE_X - charawidth, hpheight, graphs[CharacterGraphs::SmallCharacter], TRUE);
}

/******************************************************************************
* @fn CharacterBase::DrawIcon
* @brief キャラクターアイコンを描画する
* @param x : 描画する左上のx
* @param y : 描画する左上のy
* @return なし
* @detail 受け取った x, y の位置にアイコン画像を描画する
******************************************************************************/
void CharacterBase::DrawIcon(int x, int y)
{
	// アイコン画像を描画
	DrawGraph(x, y, graphs[CharacterGraphs::Icon], FALSE);
}

/******************************************************************************
* @fn CharacterBase::DrawNmePlate
* @brief キャラクターのネームプレートを描画する
* @return なし
* @detail 
******************************************************************************/
void CharacterBase::DrawNamePlate()
{
	// ネームプレートを描画（x, y は適当）
	DrawGraph(280, 560, graphs[CharacterGraphs::NamePlate], TRUE);
}

/******************************************************************************
* @fn CharacterBase::DrawExplanation
* @brief キャラクターの説明を描画
* @param beltend_x : キャラクターアイコンが並ぶベルトの右端のx
* @return なし
* @detail ベルトの右端と説明の右端がそろうように描画
******************************************************************************/
void CharacterBase::DrawExplanation(int beltend_x)
{
	// 説明画像の幅と高さ
	int explanation_width;
	int explanation_height;

	// 説明画像の幅と高さを取得
	GetGraphSize(graphs[CharacterGraphs::Explanation], &explanation_width, &explanation_height);

	// ベルトの右端から説明画像の幅を聞いた位置に描画
	DrawGraph(beltend_x - explanation_width, 32, graphs[CharacterGraphs::Explanation], TRUE);
}

void CharacterBase::DrawHP(bool enemy)
{
	int width, height;
	GetGraphSize(graphs[CharacterGraphs::Hp], &width, &height);

	if (!enemy)
	{
		DrawGraph(0, 0, graphs[CharacterGraphs::Hp], TRUE);
		DrawBox(DRAWHPMISALIGNMENT_X, DRAWHPMISALIGNMENT_Y, DRAWHPMISALIGNMENT_X + DRAWMAXHPWIDTH, DRAWHPMISALIGNMENT_Y + DRAWHPHEIGHT,
				GetColor(255, 0, 0), TRUE);

		float hpratio = (float)hp / (float)maxhp;
		float drawhpwidth = DRAWMAXHPWIDTH * hpratio;
		DrawBox(DRAWHPMISALIGNMENT_X, DRAWHPMISALIGNMENT_Y, DRAWHPMISALIGNMENT_X + drawhpwidth, DRAWHPMISALIGNMENT_Y + DRAWHPHEIGHT,
			GetColor(0, 255, 0), TRUE);

		DrawAbnormal_Icon(width, 0);
	}
	else
	{
		DrawGraph(SCREENSIZE_X - width, 0, graphs[CharacterGraphs::Hp], TRUE);
		DrawBox(SCREENSIZE_X - width + DRAWHPMISALIGNMENT_X, DRAWHPMISALIGNMENT_Y, SCREENSIZE_X - width + DRAWHPMISALIGNMENT_X + DRAWMAXHPWIDTH, DRAWHPMISALIGNMENT_Y + DRAWHPHEIGHT,
			GetColor(255, 0, 0), TRUE);

		float hpratio = (float)hp / (float)maxhp;
		float drawhpwidth = DRAWMAXHPWIDTH * hpratio;
		DrawBox(SCREENSIZE_X - width + DRAWHPMISALIGNMENT_X, DRAWHPMISALIGNMENT_Y, SCREENSIZE_X - width + DRAWHPMISALIGNMENT_X + drawhpwidth, DRAWHPMISALIGNMENT_Y + DRAWHPHEIGHT,
			GetColor(0, 255, 0), TRUE);

		DrawAbnormal_Icon(SCREENSIZE_X, 0);
	}
}

void CharacterBase::DrawGuage(int Pos_x, int Pos_y)
{
	SetFontSize(40);
	DrawString(Pos_x, Pos_y, "スタン", GetColor(255, 255, 255));
	DrawString(Pos_x + (3 * 40) + 25, Pos_y, "防御", GetColor(255, 255, 255));
	DrawString(Pos_x + (5 * 40) + 25 + 45, Pos_y, "必殺", GetColor(255, 255, 255));

	int index;
	int pos_x = Pos_x + 10;
	for (int i = 0; i < 3; i++)
	{
		if (i == 0) index = stanarmor;
		else if (i == 1) index = defensearmor;
		else if (i == 2) index = specialgauge;

		if (index < 10) DrawFormatString(pos_x + 45, Pos_y + 55, GetColor(255, 255, 255), "%d", index);
		else if(index < 100) DrawFormatString(pos_x + 30, Pos_y + 55, GetColor(255, 255, 255), "%d", index);
		else if(index >= 100) DrawFormatString(pos_x + 15, Pos_y + 55, GetColor(255, 255, 255), "%d", index);

		pos_x += 125;
	}

	SetFontSize(DEFAULTFONTSIZE);
}

void CharacterBase::DrawSpecials(int Pos_x, int Pos_y, bool drawcursor)
{
	int width, height;	// 必殺技プレートの幅と高さ
	GetGraphSize(specialmoves[0]->GetGraphHandle(), &width, &height);	// 幅と高さを取得

	int explanationwidth, explanationheight;
	GetGraphSize(specialmoves[0]->GetExplanationHnadle(), &explanationwidth, &explanationheight);

	int drawpos_x;	// 描画する位置のX
	int drawpos_y;	// 描画する位置のY

	drawpos_x = Pos_x + 10;
	drawpos_y = Pos_y + (explanationheight + 10) + ((3 * (height + 5)) + 10);

	// 必殺技4のプレートから1に向かって処理していく
	for (int i = Specials::Special_Max - 1; i >= Specials::Special_1; i--)
	{
		// 描画
		DrawGraph(drawpos_x, drawpos_y, specialmoves[i]->GetGraphHandle(), TRUE);

		if (drawcursor)
		{
			if (specialmoves[i]->GetisSelected())
			{
				DrawFlame(drawpos_x - 5, drawpos_y - 5, drawpos_x + width + 5, drawpos_y + height + 5, 3.0f, GetColor(255, 255, 0));

				DrawGraph(drawpos_x, Pos_y + 10, specialmoves[i]->GetExplanationHnadle(), TRUE);
			}
		}

		// 描画する位置のYをプレートの高さとプレート同士の隙間分上げる
		drawpos_y -= height + 5;
	}
}

void CharacterBase::DrawSpecialGraph()
{
	int width, height;
	GetGraphSize(graphs[CharacterGraphs::Special], &width, &height);

	float Magnification = static_cast<float>(SCREENSIZE_Y) / static_cast<float>(height);

	DrawExtendGraph((SCREENSIZE_X / 2) - ((width * Magnification) / 2), 0, (SCREENSIZE_X / 2) + ((width * Magnification) / 2), SCREENSIZE_Y, graphs[CharacterGraphs::Special], TRUE);
}

void CharacterBase::DrawAbnormal_Icon(int Pos_x, int Pos_y)
{
	int howmany = 0;

	int width, height;
	GetGraphSize(abnormal_IconGraphs[0], &width, &height);

	for (int i = 0; i < static_cast<int>(AbnormalType::Abnormal_Max); i++)
	{
		if (abnormals[static_cast<AbnormalType>(i)].flag)
		{
			howmany++;

			DrawGraph(Pos_x - (width * howmany), Pos_y, abnormal_IconGraphs[i], FALSE);
		}
	}
}



/******************************************************************************
* @fn CharacterBase::GetRival
* @brief キャラクターのライバルの番号を取得
* @return キャラクターのライバルの番号
* @detail 
******************************************************************************/
int CharacterBase::GetRival()
{
	return rivalID;
}

void CharacterBase::GetBigCharacterGraphSize(int& width, int& height)
{
	// 幅と高さの取得
	GetGraphSize(graphs[CharacterGraphs::BigCharacter], &width, &height);
}

void CharacterBase::GetSmallCharacterGraphSize(int& width, int& height)
{
	// 幅と高さの取得
	GetGraphSize(graphs[CharacterGraphs::SmallCharacter], &width, &height);
}

void CharacterBase::GetHpGraphSize(int& width, int& height)
{
	// 幅と高さの取得
	GetGraphSize(graphs[CharacterGraphs::Hp], &width, &height);
}

int CharacterBase::GetStatus(CharacterStatus status)
{
	switch (status)
	{
	case MaxHP:	return maxhp;
		break;
	case HP: return hp;
		break;
	case DefenseArmor: return defensearmor;
		break;
	case StanArmor:	return stanarmor;
		break;
	case SpecialGauge: return specialgauge;
		break;
	default:
		break;
	}
}

std::string CharacterBase::GetMessage(bool isPlayer)
{
	if (isPlayer)
	{
		int randmmessage = GetRand(2);
		return playermessage[randmmessage];
	}
	else
	{
		return enemymessage;
	}
}

int CharacterBase::GetWaitFightIconPos(bool x)
{
	if (x) return waitfightIconPos_x;
	else return waitfightIconPos_y;
}

bool CharacterBase::GetisPuzzlePlaying()
{
	return isPuzzlePlaying;
}

bool CharacterBase::GetAbnormal(AbnormalType abnormal)
{
	return abnormals[abnormal].flag;
}

int CharacterBase::GetAbnormalTurn(AbnormalType abnormal)
{
	return abnormals[abnormal].count;
}

int CharacterBase::GetDecreasedHp()
{
	return decreasedeHp;
}

int CharacterBase::GetEndingGraph()
{
	return graphs[CharacterGraphs::Ending];
}

std::vector<std::string> CharacterBase::GetEndingText()
{
	return endingText;
}

SpecialMoveBase* CharacterBase::GetPlayingSpecial()
{
	return playingSpecial;
}

void CharacterBase::ChangeNowEnemyID(int enemyID)
{
	nowenemyID = enemyID;
}

int CharacterBase::GetNowEnemyID()
{
	return nowenemyID;
}

SpecialMoveBase* CharacterBase::GetSpecialMove(int num)
{
	return specialmoves[num];
}

std::vector<DamageEffect*>& CharacterBase::GetDamageEffect()
{
	return damageeffects;
}




void CharacterBase::TakeDamage(int damage)
{
	DecreaseDefenseArmor(damage);
	DecreaseHP(damage);
}

void CharacterBase::DecreaseHP(int damage)
{
	if (GetAbnormal(AbnormalType::PerfectDefense)) damage = 0;

	hp -= damage;

	if (GetAbnormal(AbnormalType::HalfDamageHeal)) decreasedeHp += damage;
	SetDamageEffect(damage, 0, 0, GetDagamaDrawPos(true), GetDagamaDrawPos(false));

	if (hp < 0) hp = 0;
}

void CharacterBase::HealHP(int healpower)
{
	hp += healpower;

	SetDamageEffect(0, 0, healpower, GetDagamaDrawPos(true), GetDagamaDrawPos(false));

	if (hp > maxhp) hp = maxhp;
}

int CharacterBase::HealPowerUp(int amount)
{
	int pulasheal = 0;

	if (amount < 5)			pulasheal = 2;
	else if (amount < 7)	pulasheal = 4;
	else if (amount < 9)	pulasheal = 7;
	else if (amount < 11)	pulasheal = 10;
	else					pulasheal = 15;

	if (amount < 3) return 0;
	else return pulasheal;
}


int CharacterBase::AttackPowerUp(int amount)
{
	int pulasattack = 0;

	if (amount < 5)			pulasattack = 5;
	else if (amount < 7)	pulasattack = 10;
	else if (amount < 9)	pulasattack = 15;
	else if (amount < 11)	pulasattack = 20;
	else					pulasattack = 25;

	if (amount < 3) return 0;
	else if(GetAbnormal(AbnormalType::StatusZero)) return pulasattack;
	else if(GetAbnormal(AbnormalType::DefautAttackUp) || GetAbnormal(AbnormalType::UltimatePowerUp)) return (pulasattack + (defaultattack * 2));
	else return (pulasattack + defaultattack);
}


void CharacterBase::DecreaseDefenseArmor(int& damage)
{
	if (GetAbnormal(AbnormalType::PerfectDefense)) damage = 0;

	if (defensearmor < damage)
	{
		SetDamageEffect(0, defensearmor, 0, GetDagamaDrawPos(true), GetDagamaDrawPos(false));

		damage -= defensearmor;
		defensearmor = 0;
	}
	else
	{
		SetDamageEffect(0, damage, 0, GetDagamaDrawPos(true), GetDagamaDrawPos(false));

		defensearmor -= damage;
		damage = 0;
	}
}

void CharacterBase::AddDefenseArmor(int defencepower)
{
	defensearmor += defencepower;

	if (defensearmor > 100) defensearmor = 100;
}

int CharacterBase::DefensePowerUp(int amount)
{
	int pulasdefense = 0;

	if (amount < 5)			pulasdefense = 2;
	else if (amount < 7)	pulasdefense = 4;
	else if (amount < 9)	pulasdefense = 7;
	else if (amount < 11)	pulasdefense = 10;
	else					pulasdefense = 15;

	if (amount < 3) return 0;
	else if (GetAbnormal(AbnormalType::StatusZero)) return pulasdefense;
	else if (GetAbnormal(AbnormalType::UltimatePowerUp)) return (pulasdefense + (defaultdefense * 2));
	else return (pulasdefense + defaultdefense);
}


void CharacterBase::TakeStan(int stanpower)
{
	if (GetAbnormal(AbnormalType::PerfectDefense)) stanpower = 0;

	stanarmor -= stanpower;

	if (stanarmor < 0) stanarmor = 0;

	if (!GetAbnormal(AbnormalType::isStan) && stanarmor == 0) StartupAbnormal(AbnormalType::isStan, 1);
}

int CharacterBase::StanPowerUp(int amount)
{
	int pulasstan = 0;

	if (amount < 5)			pulasstan = 5;
	else if (amount < 7)	pulasstan = 10;
	else if (amount < 9)	pulasstan = 15;
	else if (amount < 11)	pulasstan = 20;
	else					pulasstan = 25;

	if (amount < 3) return 0;
	else if (GetAbnormal(AbnormalType::StatusZero)) return pulasstan;
	else if (GetAbnormal(AbnormalType::UltimatePowerUp)) return (pulasstan + (defaultstanpower * 2));
	else return (pulasstan + defaultstanpower);
}


void CharacterBase::ChangeSpecialSelected(int num, bool change)
{
	specialmoves[num]->ChangeisSelected(change);
}

void CharacterBase::ChangeToActivation_Special(int num)
{
	specialmoves[num]->ChangeisPlaying(true);
	playingSpecial = specialmoves[num];
}

void CharacterBase::ChangeToinactivation_Special()
{
	playingSpecial = nullptr;
}

void CharacterBase::DecreaseSpecialGauge(int cost)
{
	specialgauge -= cost;

	if (specialgauge < 0) specialgauge = 0;
}

void CharacterBase::AddSpecialGauge(int specialpower)
{
	specialgauge += specialpower;

	if (specialgauge > 100) specialgauge = 100;
}

int CharacterBase::SpecialPowerUp(int amount)
{
	int pulasspecial = 0;

	if (amount < 5)			pulasspecial = 5;
	else if (amount < 7)	pulasspecial = 10;
	else if (amount < 9)	pulasspecial = 15;
	else if (amount < 11)	pulasspecial = 20;
	else					pulasspecial = 25;

	if (amount < 3) return 0;
	else return pulasspecial;
}



void CharacterBase::CreatePuzzle()
{
	if (puzzle == nullptr) puzzle = new Puzzle();
}

void CharacterBase::DeletePuzzle()
{
	delete puzzle;
	puzzle = nullptr;
}

Puzzle* CharacterBase::GetPuzzle()
{
	return puzzle;
}

void CharacterBase::ChangeisPuzzlePlaying(bool change)
{
	isPuzzlePlaying = change;
}

void CharacterBase::StartupAbnormal(AbnormalType abnormal, int turn)
{
	abnormals[abnormal].flag = true;
	abnormals[abnormal].count = turn;
}

void CharacterBase::CountAbnormal()
{
	for (int i = 0; i < AbnormalType::Abnormal_Max; i++)
	{
		// 発動していない異常状態は処理しない
		if (!abnormals[i].flag) continue;

		abnormals[i].count--;

		if (abnormals[i].count < 0) abnormals[i].count = 0;
		if (abnormals[i].count == 0)
		{
			abnormals[i].flag = false;
			if (i == AbnormalType::isStan)
			{
				stanarmor = 100;
			}
		}
	}
}

void CharacterBase::ResetDecreasedHp()
{
	decreasedeHp = 0;
}

void CharacterBase::SetDamageEffect(int decreaseHP, int decreaseArmor, int HealHP, int drawPos_x, int drawPos_y)
{
	damageeffects.push_back(new DamageEffect(decreaseHP, decreaseArmor, HealHP, drawPos_x, drawPos_y));
}

int CharacterBase::GetDagamaDrawPos(bool isX)
{
	if (isX == true) return damagedrawpos_x;
	else return damagedrawpos_y;
}




DamageEffect::DamageEffect(int decreaseHP, int decreaseArmor, int HealHP, int drawPos_x, int drawPos_y)
{
	hp_damage = decreaseHP;
	armor_damage = decreaseArmor;
	hp_heal = HealHP;
	timer = DAMAGEEFFECTTIME;

	drawpos_x = drawPos_x;
	drawpos_y = drawPos_y;
}

void DamageEffect::Update()
{
	timer--;
}

void DamageEffect::Draw()
{
	if (hp_damage != 0) DrawFormatString(drawpos_x, drawpos_y, GetColor(255, 0, 0), "%d", hp_damage);
	if (armor_damage != 0) DrawFormatString(drawpos_x + 100, drawpos_y, GetColor(0, 0, 255), "%d", armor_damage);
	if (hp_heal != 0) DrawFormatString(drawpos_x + 200, drawpos_y, GetColor(0, 255, 0), "%d", hp_heal);
}

int DamageEffect::GetTimer()
{
	return timer;
}