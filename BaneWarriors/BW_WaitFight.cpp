#include "BW_WaitFight.h"
#include <cmath>

BW_WaitFight::BW_WaitFight()
{
	backgroundGraph = LoadGraph(ASSETS"WaitFight_Background.png");
	XGraph = LoadGraph(ASSETS"X.png");
	arrow_SquareGraph = LoadGraph(ASSETS"Arrow_Square.png");
	arrow_ArrowGraph = LoadGraph(ASSETS"Arrow_Arrow.png");
	arrowquantity = 1;
	addarrowquantityCount = 0;
}

BW_WaitFight::~BW_WaitFight()
{
	DeleteGraph(backgroundGraph);
	DeleteGraph(XGraph);
}

Scene BW_WaitFight::Update()
{
	// 決定が、前フレームに押されていなくて、現在フレームに押されていたら
	if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
	{
		if (stageCount == LASTSTAGE)
		{
			return Scene::RivalTalk;
		}

		return Scene::Fight;
	}

	return NowScene;
}

void BW_WaitFight::Draw()
{
	// 共通背景の描画
	PublicBackGround_Draw();

	// 背景を描画
	DrawExtendGraph(0, 0, SCREENSIZE_X, SCREENSIZE_Y, backgroundGraph, TRUE);

	// キャラアイコンを描画（描画する場所は実行して確認して調整）
	character[CharactersID::Kutinawa_Hube]->DrawIcon(character[CharactersID::Kutinawa_Hube]->GetWaitFightIconPos(true), character[CharactersID::Kutinawa_Hube]->GetWaitFightIconPos(false));
	character[CharactersID::Momotari_Maturi]->DrawIcon(character[CharactersID::Momotari_Maturi]->GetWaitFightIconPos(true), character[CharactersID::Momotari_Maturi]->GetWaitFightIconPos(false));
	character[CharactersID::Hali]->DrawIcon(character[CharactersID::Hali]->GetWaitFightIconPos(true), character[CharactersID::Hali]->GetWaitFightIconPos(false));
	character[CharactersID::Gama]->DrawIcon(character[CharactersID::Gama]->GetWaitFightIconPos(true), character[CharactersID::Gama]->GetWaitFightIconPos(false));
	character[CharactersID::Dominica]->DrawIcon(character[CharactersID::Dominica]->GetWaitFightIconPos(true), character[CharactersID::Dominica]->GetWaitFightIconPos(false));
	character[CharactersID::Maggot]->DrawIcon(character[CharactersID::Maggot]->GetWaitFightIconPos(true), character[CharactersID::Maggot]->GetWaitFightIconPos(false));

	for (int i = 0; i < stageCount; i++)
	{
		DrawExtendGraph(character[opponents[i]]->GetWaitFightIconPos(true), character[opponents[i]]->GetWaitFightIconPos(false),
						character[opponents[i]]->GetWaitFightIconPos(true) + iconWidth, character[opponents[i]]->GetWaitFightIconPos(false) + iconHeight,
						XGraph, TRUE);
	}

	double dire_x = (character[opponents[stageCount]]->GetWaitFightIconPos(true) + (iconWidth / 2)) - (character[playercharacterID]->GetWaitFightIconPos(true) + (iconWidth / 2));
	double dire_y = (character[opponents[stageCount]]->GetWaitFightIconPos(false) + (iconHeight / 2)) - (character[playercharacterID]->GetWaitFightIconPos(false) + (iconHeight / 2));

	double angle = std::atan2(dire_y, dire_x);

	for (int i = 0; i < arrowquantity; i++)
	{
		if (i == 9)
		{
			DrawRotaGraph((character[playercharacterID]->GetWaitFightIconPos(true) + (iconWidth / 2)) + ((dire_x / 10) * i),
				(character[playercharacterID]->GetWaitFightIconPos(false) + (iconHeight / 2)) + ((dire_y / 10) * i),
				0.05, angle, arrow_ArrowGraph, TRUE);

			break;
		}

		DrawRotaGraph((character[playercharacterID]->GetWaitFightIconPos(true) + (iconWidth / 2)) + ((dire_x / 10) * i),
			(character[playercharacterID]->GetWaitFightIconPos(false) + (iconHeight / 2)) + ((dire_y / 10) * i),
			0.02, angle, arrow_SquareGraph, TRUE);
	}

	addarrowquantityCount++;
	if (addarrowquantityCount > 5)
	{
		addarrowquantityCount = 0;

		arrowquantity++;
		if (arrowquantity > 10)
		{
			arrowquantity = 1;
		}
	}
}