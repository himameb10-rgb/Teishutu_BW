#include "SpecialMove.h"
#include "Publics.h"
#include "Characters.h"
#include "BW_Fight.h"

#define CHARACTERGRAPH "CharacterGraph/"	// キャラクター関連の画像が入ってるファイルを指定

#pragma region SpecialMoveBaseの関数
SpecialMoveBase::SpecialMoveBase(int owner)
{
	ownerID = owner;

	isSelected = false;
	graphHandle = 0;
	explanationHandle = 0;
	cost = 0;

	isPlaying = false;

	drawGraphCount = 0;
	finished_Initialprocessing = false;

	finished_CustomUpdateInitialprocessing = false;

	plzeffect = PlzEffect::NO_Plz;
}

SpecialMoveBase::~SpecialMoveBase()
{
	DeleteGraph(graphHandle);
}

int SpecialMoveBase::GetGraphHandle()
{
	return graphHandle;
}

void SpecialMoveBase::Update()
{
	if (!finished_Initialprocessing)
	{
		character[ownerID]->DecreaseSpecialGauge(cost);
		SE_Play(specialmovese);
		finished_Initialprocessing = true;
	}

	if (drawGraphCount > 0)
	{
		drawGraphCount--;
		return;
	}

	CustomUpdate();
}

int SpecialMoveBase::GetExplanationHnadle()
{
	return explanationHandle;
}

void SpecialMoveBase::ChangeisSelected(bool change)
{
	isSelected = change;
}

bool SpecialMoveBase::GetisSelected()
{
	return isSelected;
}

bool SpecialMoveBase::GetisPlaying()
{
	return isPlaying;
}

void SpecialMoveBase::ChangeisPlaying(bool chage)
{
	isPlaying = chage;
	finished_Initialprocessing = false;
	finished_CustomUpdateInitialprocessing = false;

	drawGraphCount = 0; // ★デフォルトで0クリアしておく
	plzeffect = PlzEffect::NO_Plz; // ★エフェクト状態もリセット
}

PlzEffect SpecialMoveBase::GetPlzEffect()
{
	return plzeffect;
}

int SpecialMoveBase::GetDrawGraphCount()
{
	return drawGraphCount;
}

int SpecialMoveBase::GetCost()
{
	return cost;
}
#pragma endregion


#pragma region KUTINAWAの関数
#pragma region KUTINAWA_1の関数
KUTINAWASpecial_1::KUTINAWASpecial_1(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Special_1.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Special_1_Explanation.png");
	cost = 25;

	specialmovese = KUTIGAMA_SpecialSE_1;
}

void KUTINAWASpecial_1::CustomUpdate()
{
	if (!finished_CustomUpdateInitialprocessing)
	{
		if (!character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetBordBusy()) character[CharactersID::Kutinawa_Hube]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Attack_Ball);		
		character[CharactersID::Kutinawa_Hube]->GetPuzzle()->BlinkAndDelete(true);

		if (character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetPowerUp(BallType::Attack_Ball) != 0)
		{
			character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->TakeDamage(character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetPowerUp(BallType::Attack_Ball));
			character[CharactersID::Kutinawa_Hube]->HealHP(character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetPowerUp(BallType::Attack_Ball) / 2);
			character[CharactersID::Kutinawa_Hube]->GetPuzzle()->ResetPowerUp();

			finished_CustomUpdateInitialprocessing = true;
		}
	}
	else
	{
		if (character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetBordBusy())
		{
			character[CharactersID::Kutinawa_Hube]->GetPuzzle()->Update();

			return;
		}
		else if(plzeffect != PlzEffect::My_Plz)
		{
			plzeffect = PlzEffect::My_Plz;

			return;
		}
		else
		{
			plzeffect = PlzEffect::NO_Plz;
			isPlaying = false;

			return;
		}
	}
}
#pragma endregion

#pragma region KUTINAWA_2の関数
KUTINAWASpecial_2::KUTINAWASpecial_2(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Special_2.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Special_2_Explanation.png");
	cost = 35;

	specialmovese = KUTIGAMA_SpecialSE_2;

	isturnKUTINAWA = true;
}

void KUTINAWASpecial_2::CustomUpdate()
{
	if (!finished_CustomUpdateInitialprocessing)
	{
		character[CharactersID::Kutinawa_Hube]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Defense_Ball);
		character[CharactersID::Kutinawa_Hube]->GetPuzzle()->JustDelete(false);
		character[CharactersID::Kutinawa_Hube]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);

		character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Defense_Ball);
		character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->GetPuzzle()->JustDelete(false);
		character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);

		character[CharactersID::Kutinawa_Hube]->GetPuzzle()->ChackMatches();
		character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->GetPuzzle()->ChackMatches();

		finished_CustomUpdateInitialprocessing = true;
	}
	else
	{
		if (isturnKUTINAWA)
		{
			if (character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetBordBusy())
			{
				character[CharactersID::Kutinawa_Hube]->GetPuzzle()->Update();

				return;
			}
			else if (plzeffect != PlzEffect::My_Plz)
			{
				plzeffect = PlzEffect::My_Plz;

				return;
			}
			else
			{
				plzeffect = PlzEffect::NO_Plz;
				isturnKUTINAWA = false;

				return;
			}
		}
		else
		{
			if (character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->GetPuzzle()->GetBordBusy())
			{
				character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->GetPuzzle()->Update();

				return;
			}
			else if (plzeffect != PlzEffect::Enemy_Plz)
			{
				plzeffect = PlzEffect::Enemy_Plz;

				return;
			}
			else
			{
				plzeffect = PlzEffect::NO_Plz;
				isturnKUTINAWA = true;
				isPlaying = false;

				return;
			}
		}
		
	}

	/*character[playercharacterID]->GetPuzzle()->SearchATypeAndDelete(BallType::Defense_Ball);
	character[playercharacterID]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);
	character[playercharacterID]->GetPuzzle()->ResetPowerUp();

	character[opponents[stageCount]]->GetPuzzle()->SearchATypeAndDelete(BallType::Defense_Ball);
	character[opponents[stageCount]]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);
	character[opponents[stageCount]]->GetPuzzle()->ResetPowerUp();

	character[CharactersID::Kutinawa_Hube]->GetPuzzle()->ChangeisPlayed(true);*/
}

void KUTINAWASpecial_2::ChangeisPlaying(bool change)
{
	SpecialMoveBase::ChangeisPlaying(change);

	isturnKUTINAWA = true;
}
#pragma endregion

#pragma region KUTINAWA_3の関数
KUTINAWASpecial_3::KUTINAWASpecial_3(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Special_3.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Special_3_Explanation.png");
	cost = 55;

	specialmovese = KUTIGAMA_SpecialSE_3;
}

void KUTINAWASpecial_3::CustomUpdate()
{
	character[CharactersID::Kutinawa_Hube]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Special_Ball);
	character[CharactersID::Kutinawa_Hube]->GetPuzzle()->JustDelete(true);
	character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->DecreaseHP(character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetPowerUp(BallType::Special_Ball));
	character[CharactersID::Kutinawa_Hube]->GetPuzzle()->FillTheEmpty(BallType::Special_Ball);
	character[CharactersID::Kutinawa_Hube]->GetPuzzle()->ResetPowerUp();

	isPlaying = false;

	/*character[CharactersID::Kutinawa_Hube]->GetPuzzle()->SearchATypeAndDelete(BallType::Special_Ball);
	if (CharactersID::Kutinawa_Hube == playercharacterID)	character[opponents[stageCount]]->DecreaseHP(character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetPowerUp(BallType::Special_Ball));
	else character[playercharacterID]->DecreaseHP(character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetPowerUp(BallType::Special_Ball));
	character[CharactersID::Kutinawa_Hube]->GetPuzzle()->FillTheEmpty(BallType::Special_Ball);
	character[CharactersID::Kutinawa_Hube]->GetPuzzle()->ResetPowerUp();

	character[CharactersID::Kutinawa_Hube]->GetPuzzle()->ChangeisPlayed(true);*/
}
#pragma endregion

#pragma region KUTINAWA_4の関数
KUTINAWASpecial_4::KUTINAWASpecial_4(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Special_4.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Special_4_Explanation.png");
	cost = 100;

	specialmovese = ULT_SpecialSE;
}

void KUTINAWASpecial_4::CustomUpdate()
{
	if (!finished_CustomUpdateInitialprocessing)
	{
		character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->TakeStan(100);
		character[character[CharactersID::Kutinawa_Hube]->GetNowEnemyID()]->StartupAbnormal(AbnormalType::isStan, 2);

		character[CharactersID::Kutinawa_Hube]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Defense_Ball);
		character[CharactersID::Kutinawa_Hube]->GetPuzzle()->JustDelete(false);
		character[CharactersID::Kutinawa_Hube]->GetPuzzle()->FillTheEmpty(BallType::Attack_Ball);

		character[CharactersID::Kutinawa_Hube]->GetPuzzle()->ChackMatches();

		finished_CustomUpdateInitialprocessing = true;
	}
	else
	{
		if (character[CharactersID::Kutinawa_Hube]->GetPuzzle()->GetBordBusy())
		{
			character[CharactersID::Kutinawa_Hube]->GetPuzzle()->Update();

			return;
		}
		else if (plzeffect != PlzEffect::My_Plz)
		{
			plzeffect = PlzEffect::My_Plz;

			return;
		}
		else
		{
			plzeffect = PlzEffect::NO_Plz;
			isPlaying = false;

			return;
		}
	}
}

void KUTINAWASpecial_4::ChangeisPlaying(bool change)
{
	SpecialMoveBase::ChangeisPlaying(change);

	drawGraphCount = DRAWGRAPHCOUNTDEFAULT;
}
#pragma endregion
#pragma endregion

#pragma region MOMOTARIの関数
#pragma region MOMOTARI_1の関数
MOMOTARISpecial_1::MOMOTARISpecial_1(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Special_1.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Special_1_Explanation.png");

	cost = 25;

	specialmovese = WOMEN_SpecialSE_1;
}

void MOMOTARISpecial_1::CustomUpdate()
{
	character[CharactersID::Momotari_Maturi]->HealHP(character[CharactersID::Momotari_Maturi]->GetStatus(CharacterStatus::MaxHP) * 0.2f);

	isPlaying = false;

	return;
}
#pragma endregion

#pragma region MOMOTARI_2の関数
MOMOTARISpecial_2::MOMOTARISpecial_2(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Special_2.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Special_2_Explanation.png");

	cost = 35;

	specialmovese = WOMEN_SpecialSE_2;
}

void MOMOTARISpecial_2::CustomUpdate()
{
	character[character[CharactersID::Momotari_Maturi]->GetNowEnemyID()]->StartupAbnormal(AbnormalType::RedBallTrap, 1);

	/*if (CharactersID::Momotari_Maturi == playercharacterID) character[opponents[stageCount]]->StartupAbnormal(AbnormalType::RedBallTrap);
	else character[playercharacterID]->StartupAbnormal(AbnormalType::RedBallTrap);*/

	isPlaying = false;
}
#pragma endregion

#pragma region MOMOTARI_3の関数
MOMOTARISpecial_3::MOMOTARISpecial_3(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Special_3.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Special_3_Explanation.png");

	cost = 35;

	specialmovese = WOMEN_SpecialSE_3;
}

void MOMOTARISpecial_3::CustomUpdate()
{
	if (!finished_CustomUpdateInitialprocessing)
	{
		character[CharactersID::Momotari_Maturi]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Annoying_Ball);
		character[CharactersID::Momotari_Maturi]->GetPuzzle()->JustDelete(false);

		character[CharactersID::Momotari_Maturi]->GetPuzzle()->ChackMatches();

		finished_CustomUpdateInitialprocessing = true;
	}
	else
	{
		if (character[CharactersID::Momotari_Maturi]->GetPuzzle()->GetBordBusy())
		{
			character[CharactersID::Momotari_Maturi]->GetPuzzle()->Update();

			return;
		}
		else if (plzeffect != PlzEffect::My_Plz)
		{
			plzeffect = PlzEffect::My_Plz;

			return;
		}
		else
		{
			plzeffect = PlzEffect::NO_Plz;
			isPlaying = false;

			return;
		}
	}

	/*character[CharactersID::Momotari_Maturi]->GetPuzzle()->SearchATypeAndDelete(BallType::Annoying_Ball);
	character[CharactersID::Momotari_Maturi]->GetPuzzle()->FillTheEmpty(BallType::Balls_Max);
	character[CharactersID::Momotari_Maturi]->GetPuzzle()->ResetPowerUp();

	character[CharactersID::Momotari_Maturi]->GetPuzzle()->ChackMatches();
	character[CharactersID::Momotari_Maturi]->GetPuzzle()->Update();
	character[CharactersID::Momotari_Maturi]->ChangeisPuzzlePlaying(true);
	character[CharactersID::Momotari_Maturi]->GetPuzzle()->ChangeisPlayed(true);*/
}
#pragma endregion

#pragma region MOMOTARI_4の関数
MOMOTARISpecial_4::MOMOTARISpecial_4(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Special_4.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Special_4_Explanation.png");

	cost = 100;

	specialmovese = ULT_SpecialSE;
}

void MOMOTARISpecial_4::CustomUpdate()
{
	int enemydefensearmor;

	enemydefensearmor = character[character[CharactersID::Momotari_Maturi]->GetNowEnemyID()]->GetStatus(CharacterStatus::DefenseArmor);

	character[CharactersID::Momotari_Maturi]->AddDefenseArmor(enemydefensearmor);
	character[character[CharactersID::Momotari_Maturi]->GetNowEnemyID()]->TakeDamage(enemydefensearmor * 2);

	/*if (CharactersID::Momotari_Maturi == playercharacterID)
	{
		enemydefensearmor = character[opponents[stageCount]]->GetStatus(CharacterStatus::DefenseArmor);

		character[playercharacterID]->AddDefenseArmor(enemydefensearmor);
		character[opponents[stageCount]]->TakeDamage(enemydefensearmor * 2);
	}
	else
	{
		enemydefensearmor = character[playercharacterID]->GetStatus(CharacterStatus::DefenseArmor);

		character[opponents[stageCount]]->AddDefenseArmor(enemydefensearmor);
		character[playercharacterID]->TakeDamage(enemydefensearmor * 2);
	}*/

	isPlaying = false;
}

void MOMOTARISpecial_4::ChangeisPlaying(bool change)
{
	SpecialMoveBase::ChangeisPlaying(change);

	drawGraphCount = DRAWGRAPHCOUNTDEFAULT;
}
#pragma endregion
#pragma endregion

#pragma region HALIの関数
#pragma region HALI_1の関数
HALISpecial_1::HALISpecial_1(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Special_1.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Special_1_Explanation.png");

	cost = 25;

	specialmovese = HALI_SpecialSE_1;
}

void HALISpecial_1::CustomUpdate()
{
	character[CharactersID::Hali]->StartupAbnormal(AbnormalType::AddAttackToStan, 1);

	isPlaying = false;
}
#pragma endregion

#pragma region HALI_2の関数
HALISpecial_2::HALISpecial_2(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Special_2.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Special_2_Explanation.png");

	cost = 35;

	specialmovese = HALI_SpecialSE_2;
}

void HALISpecial_2::CustomUpdate()
{

	if (!finished_CustomUpdateInitialprocessing)
	{
		for (int i = 0; i < static_cast<int>(BallType::Balls_Max); i++)
		{
			character[CharactersID::Hali]->GetPuzzle()->SearchATypeAndAddDisappearArray(static_cast<BallType>(i));
		}
		
		character[CharactersID::Hali]->GetPuzzle()->JustDelete(false);

		finished_CustomUpdateInitialprocessing = true;
	}
	else
	{
		if (character[CharactersID::Hali]->GetPuzzle()->GetBordBusy())
		{
			character[CharactersID::Hali]->GetPuzzle()->Update();

			return;
		}
		else if (plzeffect != PlzEffect::My_Plz)
		{
			plzeffect = PlzEffect::My_Plz;

			return;
		}
		else
		{
			plzeffect = PlzEffect::NO_Plz;
			isPlaying = false;

			return;
		}
	}

	/*character[CharactersID::Hari]->GetPuzzle()->Reset();*/
}
#pragma endregion

#pragma region HALI_3の関数
HALISpecial_3::HALISpecial_3(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Special_3.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Special_3_Explanation.png");

	cost = 35;

	specialmovese = HALI_SpecialSE_3;
}

void HALISpecial_3::CustomUpdate()
{
	if (!finished_CustomUpdateInitialprocessing)
	{
		character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Heal_Ball);
		character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->JustDelete(false);

		character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->ChackMatches();

		finished_CustomUpdateInitialprocessing = true;
	}
	else
	{
		if (character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->GetBordBusy())
		{
			character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->Update();

			return;
		}
		else if(plzeffect != PlzEffect::Enemy_Plz)
		{
			plzeffect = PlzEffect::Enemy_Plz;

			return;
		}
		else
		{
			plzeffect = PlzEffect::NO_Plz;
			isPlaying = false;

			return;
		}
	}

	/*if (CharactersID::Hari == playercharacterID)
	{
		character[opponents[stageCount]]->GetPuzzle()->SearchATypeAndDelete(BallType::Heal_Ball);
		character[opponents[stageCount]]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);
		character[opponents[stageCount]]->GetPuzzle()->ResetPowerUp();
	}
	else
	{
		character[playercharacterID]->GetPuzzle()->SearchATypeAndDelete(BallType::Heal_Ball);
		character[playercharacterID]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);
		character[playercharacterID]->GetPuzzle()->ResetPowerUp();
	}*/
}
#pragma endregion

#pragma region HALI_4の関数
HALISpecial_4::HALISpecial_4(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Special_4.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Special_4_Explanation.png");

	cost = 100;

	specialmovese = ULT_SpecialSE;
}

void HALISpecial_4::CustomUpdate()
{
	if (!finished_CustomUpdateInitialprocessing)
	{
		character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Attack_Ball);
		character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Stan_Ball);
		character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Special_Ball);
		character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->JustDelete(true);

		character[character[CharactersID::Hali]->GetNowEnemyID()]->TakeDamage(character[CharactersID::Hali]->AttackPowerUp(character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->GetPowerUp(BallType::Attack_Ball)));
		character[character[CharactersID::Hali]->GetNowEnemyID()]->TakeStan(character[CharactersID::Hali]->StanPowerUp(character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->GetPowerUp(BallType::Stan_Ball)));
		character[CharactersID::Hali]->AddSpecialGauge(character[CharactersID::Hali]->SpecialPowerUp(character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->GetPowerUp(BallType::Special_Ball)));

		character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->ResetPowerUp();

		for (int i = 0; i < static_cast<int>(BallType::Balls_Max); i++)
		{
			character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->SearchATypeAndAddDisappearArray(static_cast<BallType>(i));
		}
		
		character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->JustDelete(false);

		finished_CustomUpdateInitialprocessing = true;
	}
	else
	{
		if (character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->GetBordBusy())
		{
			character[character[CharactersID::Hali]->GetNowEnemyID()]->GetPuzzle()->Update();

			return;
		}
		else if(plzeffect != PlzEffect::Enemy_Plz)
		{
			plzeffect = PlzEffect::Enemy_Plz;

			return;
		}
		else
		{
			plzeffect = PlzEffect::NO_Plz;
			isPlaying = false;

			return;
		}
	}

	/*if (CharactersID::Hali == playercharacterID)
	{
		character[opponents[stageCount]]->GetPuzzle()->SearchATypeAndDelete(BallType::Attack_Ball);
		character[opponents[stageCount]]->GetPuzzle()->SearchATypeAndDelete(BallType::Stan_Ball);
		character[opponents[stageCount]]->GetPuzzle()->SearchATypeAndDelete(BallType::Special_Ball);

		character[opponents[stageCount]]->TakeDamage(character[playercharacterID]->AttackPowerUp(character[opponents[stageCount]]->GetPuzzle()->GetPowerUp(BallType::Attack_Ball)));
		character[opponents[stageCount]]->TakeStan(character[playercharacterID]->StanPowerUp(character[opponents[stageCount]]->GetPuzzle()->GetPowerUp(BallType::Stan_Ball)));
		character[playercharacterID]->AddSpecialGauge(character[playercharacterID]->SpecialPowerUp(character[opponents[stageCount]]->GetPuzzle()->GetPowerUp(BallType::Special_Ball)));

		character[opponents[stageCount]]->GetPuzzle()->ResetPowerUp();

		character[opponents[stageCount]]->GetPuzzle()->Reset();
	}
	else
	{
		character[playercharacterID]->GetPuzzle()->SearchATypeAndDelete(BallType::Attack_Ball);
		character[playercharacterID]->GetPuzzle()->SearchATypeAndDelete(BallType::Stan_Ball);
		character[playercharacterID]->GetPuzzle()->SearchATypeAndDelete(BallType::Special_Ball);

		character[playercharacterID]->TakeDamage(character[opponents[stageCount]]->AttackPowerUp(character[playercharacterID]->GetPuzzle()->GetPowerUp(BallType::Attack_Ball)));
		character[playercharacterID]->TakeStan(character[opponents[stageCount]]->StanPowerUp(character[opponents[stageCount]]->GetPuzzle()->GetPowerUp(BallType::Stan_Ball)));
		character[opponents[stageCount]]->AddSpecialGauge(character[opponents[stageCount]]->SpecialPowerUp(character[playercharacterID]->GetPuzzle()->GetPowerUp(BallType::Special_Ball)));

		character[playercharacterID]->GetPuzzle()->ResetPowerUp();

		character[playercharacterID]->GetPuzzle()->Reset();
	}*/
}

void HALISpecial_4::ChangeisPlaying(bool change)
{
	SpecialMoveBase::ChangeisPlaying(change);

	drawGraphCount = DRAWGRAPHCOUNTDEFAULT;
}
#pragma endregion
#pragma endregion

#pragma region GAMAの関数
#pragma region GAMAの_1関数
GAMASpecial_1::GAMASpecial_1(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Special_1.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Special_1_Explanation.png");

	cost = 25;

	specialmovese = KUTIGAMA_SpecialSE_1;
}

void GAMASpecial_1::CustomUpdate()
{
	character[CharactersID::Gama]->AddDefenseArmor(10);
	character[CharactersID::Gama]->StartupAbnormal(AbnormalType::PerfectDefense, 2);

	isPlaying = false;
}
#pragma endregion

#pragma region GAMA_2の関数
GAMASpecial_2::GAMASpecial_2(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Special_2.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Special_2_Explanation.png");

	cost = 35;

	specialmovese = KUTIGAMA_SpecialSE_2;
}

void GAMASpecial_2::CustomUpdate()
{
	character[CharactersID::Gama]->StartupAbnormal(AbnormalType::DefautAttackUp, 3);

	isPlaying = false;
}
#pragma endregion

#pragma region GAMA_3の関数
GAMASpecial_3::GAMASpecial_3(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Special_3.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Special_3_Explanation.png");

	cost = 55;

	specialmovese = KUTIGAMA_SpecialSE_3;
}

void GAMASpecial_3::CustomUpdate()
{
	int defensearmor;

	defensearmor = character[character[CharactersID::Gama]->GetNowEnemyID()]->GetStatus(CharacterStatus::DefenseArmor);
	character[character[CharactersID::Gama]->GetNowEnemyID()]->DecreaseDefenseArmor(defensearmor);

	/*if (CharactersID::Gama == playercharacterID)
	{
		defensearmor = character[opponents[stageCount]]->GetStatus(CharacterStatus::DefenseArmor);

		character[opponents[stageCount]]->DecreaseDefenseArmor(defensearmor);
	}
	else
	{
		defensearmor = character[playercharacterID]->GetStatus(CharacterStatus::DefenseArmor);

		character[playercharacterID]->DecreaseDefenseArmor(defensearmor);
	}*/

	isPlaying = false;
}
#pragma endregion

#pragma region GAMA_4の関数
GAMASpecial_4::GAMASpecial_4(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Special_4.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Special_4_Explanation.png");

	cost = 100;

	specialmovese = ULT_SpecialSE;
}

void GAMASpecial_4::CustomUpdate()
{
	if (!finished_CustomUpdateInitialprocessing)
	{
		character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Attack_Ball);
		character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Defense_Ball);
		character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Special_Ball);
		character[CharactersID::Gama]->GetPuzzle()->JustDelete(false);
		character[CharactersID::Gama]->GetPuzzle()->FillTheEmpty(BallType::Almighty_Ball);
		character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Stan_Ball);
		character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Heal_Ball);
		character[CharactersID::Gama]->GetPuzzle()->JustDelete(false);
		character[CharactersID::Gama]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);

		character[CharactersID::Gama]->GetPuzzle()->ChackMatches();

		finished_CustomUpdateInitialprocessing = true;
	}
	else
	{
		if (character[CharactersID::Gama]->GetPuzzle()->GetBordBusy())
		{
			character[CharactersID::Gama]->GetPuzzle()->Update();

			return;
		}
		else if (plzeffect != PlzEffect::My_Plz)
		{
			plzeffect = PlzEffect::My_Plz;

			return;
		}
		else
		{
			plzeffect = PlzEffect::NO_Plz;
			isPlaying = false;

			return;
		}
	}



	/*character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndDelete(BallType::Attack_Ball);
	character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndDelete(BallType::Defense_Ball);
	character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndDelete(BallType::Special_Ball);
	character[CharactersID::Gama]->GetPuzzle()->FillTheEmpty(BallType::Almighty_Ball);
	character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndDelete(BallType::Stan_Ball);
	character[CharactersID::Gama]->GetPuzzle()->SearchATypeAndDelete(BallType::Heal_Ball);
	character[CharactersID::Gama]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);
	character[CharactersID::Gama]->GetPuzzle()->ResetPowerUp();*/
}

void GAMASpecial_4::ChangeisPlaying(bool change)
{
	SpecialMoveBase::ChangeisPlaying(change);

	drawGraphCount = DRAWGRAPHCOUNTDEFAULT;
}
#pragma endregion
#pragma endregion

#pragma region DOMINICAの関数
#pragma region DOMINICA_1の関数
DOMINICASpecial_1::DOMINICASpecial_1(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Special_1.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Special_1_Explanation.png");

	cost = 25;

	specialmovese = WOMEN_SpecialSE_1;
}

void DOMINICASpecial_1::CustomUpdate()
{
	character[CharactersID::Dominica]->StartupAbnormal(AbnormalType::IfStanIgnoresDefense, 3);

	isPlaying = false;
}
#pragma endregion

#pragma region DOMINICA_2の関数
DOMINICASpecial_2::DOMINICASpecial_2(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Special_2.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Special_2_Explanation.png");

	cost = 35;

	specialmovese = WOMEN_SpecialSE_2;
}

void DOMINICASpecial_2::CustomUpdate()
{
	int defensearmor;
	int stanarmor;

	defensearmor = character[character[CharactersID::Dominica]->GetNowEnemyID()]->GetStatus(CharacterStatus::DefenseArmor);
	stanarmor = character[character[CharactersID::Dominica]->GetNowEnemyID()]->GetStatus(CharacterStatus::StanArmor);

	character[character[CharactersID::Dominica]->GetNowEnemyID()]->TakeDamage(defensearmor / 2);
	character[character[CharactersID::Dominica]->GetNowEnemyID()]->TakeStan(stanarmor / 2);

	/*if (CharactersID::Dominica == playercharacterID)
	{
		defensearmor = character[opponents[stageCount]]->GetStatus(CharacterStatus::DefenseArmor);
		stanarmor = character[opponents[stageCount]]->GetStatus(CharacterStatus::StanArmor);

		character[opponents[stageCount]]->TakeDamage(defensearmor);
		character[opponents[stageCount]]->TakeStan(stanarmor / 2);
	}*/

	isPlaying = false;
}
#pragma endregion

#pragma region DOMINICA_3の関数
DOMINICASpecial_3::DOMINICASpecial_3(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Special_3.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Special_3_Explanation.png");

	cost = 55;

	specialmovese = WOMEN_SpecialSE_3;

	isturnDOMINICA = true;
}

void DOMINICASpecial_3::CustomUpdate()
{
	if (!finished_CustomUpdateInitialprocessing)
	{
		character[character[CharactersID::Dominica]->GetNowEnemyID()]->GetPuzzle()->SearchATypeAndAddDisappearArray(BallType::Heal_Ball);
		character[character[CharactersID::Dominica]->GetNowEnemyID()]->GetPuzzle()->JustDelete(false);
		character[character[CharactersID::Dominica]->GetNowEnemyID()]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);

		character[CharactersID::Dominica]->GetPuzzle()->SearchATypeAndAddDisappearArray(Heal_Ball);
		character[CharactersID::Dominica]->GetPuzzle()->JustDelete(false);
		character[CharactersID::Dominica]->GetPuzzle()->FillTheEmpty(BallType::Attack_Ball);

		character[character[CharactersID::Dominica]->GetNowEnemyID()]->GetPuzzle()->ChackMatches();
		character[CharactersID::Dominica]->GetPuzzle()->ChackMatches();

		finished_CustomUpdateInitialprocessing = true;
	}
	else
	{
		if (isturnDOMINICA)
		{
			if (character[CharactersID::Dominica]->GetPuzzle()->GetBordBusy())
			{
				character[CharactersID::Dominica]->GetPuzzle()->Update();

				return;
			}
			else if(plzeffect != PlzEffect::My_Plz)
			{
				plzeffect = PlzEffect::My_Plz;

				return;
			}
			else
			{
				plzeffect = PlzEffect::NO_Plz;
				isturnDOMINICA = false;

				return;
			}
		}
		else
		{
			if (character[character[CharactersID::Dominica]->GetNowEnemyID()]->GetPuzzle()->GetBordBusy())
			{
				character[character[CharactersID::Dominica]->GetNowEnemyID()]->GetPuzzle()->Update();

				return;
			}
			else if (plzeffect != PlzEffect::Enemy_Plz)
			{
				plzeffect = PlzEffect::Enemy_Plz;

				return;
			}
			else
			{
				plzeffect = PlzEffect::NO_Plz;
				isturnDOMINICA = true;
				isPlaying = false;

				return;
			}
		}
	}

	/*if (CharactersID::Dominica == playercharacterID)
	{
		character[opponents[stageCount]]->GetPuzzle()->SearchATypeAndDelete(BallType::Heal_Ball);
		character[opponents[stageCount]]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);
		character[opponents[stageCount]]->GetPuzzle()->ResetPowerUp();

		character[playercharacterID]->GetPuzzle()->SearchATypeAndDelete(Heal_Ball);
		character[playercharacterID]->GetPuzzle()->FillTheEmpty(BallType::Attack_Ball);
		character[playercharacterID]->GetPuzzle()->ResetPowerUp();
	}
	else
	{
		character[playercharacterID]->GetPuzzle()->SearchATypeAndDelete(BallType::Heal_Ball);
		character[playercharacterID]->GetPuzzle()->FillTheEmpty(BallType::Annoying_Ball);
		character[playercharacterID]->GetPuzzle()->ResetPowerUp();

		character[opponents[stageCount]]->GetPuzzle()->SearchATypeAndDelete(Heal_Ball);
		character[opponents[stageCount]]->GetPuzzle()->FillTheEmpty(BallType::Attack_Ball);
		character[opponents[stageCount]]->GetPuzzle()->ResetPowerUp();
	}

	character[CharactersID::Dominica]->GetPuzzle()->ChackMatches();
	character[CharactersID::Dominica]->GetPuzzle()->Update();
	character[CharactersID::Dominica]->ChangeisPuzzlePlaying(true);*/
}

void DOMINICASpecial_3::ChangeisPlaying(bool change)
{
	SpecialMoveBase::ChangeisPlaying(change);

	isturnDOMINICA = true;
}
#pragma endregion

#pragma region DOMINICA_4の関数
DOMINICASpecial_4::DOMINICASpecial_4(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Special_4.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Special_4_Explanation.png");

	cost = 100;

	specialmovese = ULT_SpecialSE;
}

void DOMINICASpecial_4::CustomUpdate()
{
	character[character[CharactersID::Dominica]->GetNowEnemyID()]->TakeDamage(character[CharactersID::Dominica]->GetStatus(CharacterStatus::HP) / 2);
	character[CharactersID::Dominica]->DecreaseHP(character[CharactersID::Dominica]->GetStatus(CharacterStatus::HP) / 4);

	/*if (CharactersID::Dominica == playercharacterID)
	{
		character[opponents[stageCount]]->TakeDamage(character[playercharacterID]->GetStatus(CharacterStatus::HP) / 2);
		character[playercharacterID]->DecreaseHP(character[playercharacterID]->GetStatus(CharacterStatus::HP) / 4);
	}
	else
	{
		character[playercharacterID]->TakeDamage(character[opponents[stageCount]]->GetStatus(CharacterStatus::HP) / 2);
		character[opponents[stageCount]]->DecreaseHP(character[opponents[stageCount]]->GetStatus(CharacterStatus::HP) / 4);
	}*/

	isPlaying = false;
}

void DOMINICASpecial_4::ChangeisPlaying(bool change)
{
	SpecialMoveBase::ChangeisPlaying(change);

	drawGraphCount = DRAWGRAPHCOUNTDEFAULT;
}
#pragma endregion
#pragma endregion

#pragma region MAGGOTの関数
#pragma region MAGGOT_1の関数
MAGGOTSpecial_1::MAGGOTSpecial_1(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Special_1.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Special_1_Explanation.png");

	cost = 25;

	specialmovese = MAGGOT_SpecialSE_1;
}

void MAGGOTSpecial_1::CustomUpdate()
{
	character[CharactersID::Maggot]->StartupAbnormal(AbnormalType::HalfDamageHeal, 5);

	isPlaying = false;
}
#pragma endregion

#pragma region MAGGOT_2の関数
MAGGOTSpecial_2::MAGGOTSpecial_2(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Special_2.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Special_2_Explanation.png");

	cost = 35;

	specialmovese = MAGGOT_SpecialSE_2;
}

void MAGGOTSpecial_2::CustomUpdate()
{
	character[character[CharactersID::Maggot]->GetNowEnemyID()]->StartupAbnormal(AbnormalType::Poison, 3);

	//if (CharactersID::Maggot == playercharacterID) character[opponents[stageCount]]->StartupAbnormal(AbnormalType::Poison);
	//else character[playercharacterID]->StartupAbnormal(AbnormalType::Poison);

	isPlaying = false;
}
#pragma endregion

#pragma region MAGGOT_3の関数
MAGGOTSpecial_3::MAGGOTSpecial_3(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Special_3.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Special_3_Explanation.png");

	cost = 55;

	specialmovese = MAGGOT_SpecialSE_3;
}

void MAGGOTSpecial_3::CustomUpdate()
{
	character[character[CharactersID::Maggot]->GetNowEnemyID()]->StartupAbnormal(AbnormalType::StatusZero, 1);

	/*if (CharactersID::Maggot == playercharacterID) character[opponents[stageCount]]->StartupAbnormal(AbnormalType::StatusZero);
	else character[playercharacterID]->StartupAbnormal(AbnormalType::StatusZero);*/

	isPlaying = false;
}
#pragma endregion

#pragma region MAGGOT_4の関数
MAGGOTSpecial_4::MAGGOTSpecial_4(int owner) : SpecialMoveBase(owner)
{
	graphHandle = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Special_4.png");
	explanationHandle = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Special_4_Explanation.png");

	cost = 100;

	specialmovese = ULT_SpecialSE;
}

void MAGGOTSpecial_4::CustomUpdate()
{
	character[CharactersID::Maggot]->StartupAbnormal(AbnormalType::UltimatePowerUp, 3);

	isPlaying = false;
}

void MAGGOTSpecial_4::ChangeisPlaying(bool change)
{
	SpecialMoveBase::ChangeisPlaying(change);

	drawGraphCount = DRAWGRAPHCOUNTDEFAULT;
}
#pragma endregion
#pragma endregion