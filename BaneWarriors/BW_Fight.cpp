#include "BW_Fight.h"

BW_Fight::BW_Fight()
{
	playerPuzzle = character[playercharacterID]->GetPuzzle();
	enemyPuzzle = character[opponents[stageCount]]->GetPuzzle();

	character[playercharacterID]->ChangeNowEnemyID(opponents[stageCount]);
	character[opponents[stageCount]]->ChangeNowEnemyID(playercharacterID);

	graphs[BW_FightGraphs::PuzzleBord] = LoadGraph(ASSETS"PuzzleBord.png");
	graphs[BW_FightGraphs::SpecialBord] = LoadGraph(ASSETS"SpecialBord.png");
	graphs[BW_FightGraphs::GuageBord] = LoadGraph(ASSETS"GuageBord.png");

	fightButtons.push_back(new Button((SCREENSIZE_X / 2) - (BUTTONWIDTH / 2), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 10), "ギブアップ", Scene::WaitFight, SEs::DecisionSE));
	fightButtons.push_back(new Button((SCREENSIZE_X / 2) - (BUTTONWIDTH / 2), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 10) + (BUTTONHEIGHT + 10), "タイトル", Scene::Title, SEs::DecisionSE));
	fightButtons.push_back(new Button((SCREENSIZE_X / 2) - (BUTTONWIDTH / 2), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 10) + (2 * (BUTTONHEIGHT + 10)), "終了", Scene::End, SEs::DecisionSE));

	selectNumber = 0;
	fightButtons[selectNumber]->ChangeSelected(true);

	isPause = false;

	selectSpecial = 0;
	character[playercharacterID]->ChangeSpecialSelected(0, true);

	tarnendFlag = false;
	isPlayertarun = true;

	powers.attack = 0;
	powers.defense = 0;
	powers.heal = 0;
	powers.special = 0;
	powers.stan = 0;
}

BW_Fight::~BW_Fight()
{
	for (int i = 0; i < BW_FightGraphs::BW_FightGraphs_Max; i++)
	{
		DeleteGraph(graphs[i]);
	}

	ButtonDelete(fightButtons);
}

Scene BW_Fight::Update()
{
	if (playerwinFlag)
	{
		winnerNumber = playercharacterID;

		if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true) return Scene::Result;

		return NowScene;
	}

	if (playerloseFlag)
	{
		winnerNumber = opponents[stageCount];

		if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true) return Scene::Result;

		return NowScene;
	}

	if (previousInput[KeyInput::Pause] == 0 && nowInput[KeyInput::Pause] == 1)
	{
		isPause = !isPause;
	}

	if (isPause)
	{
		return ButtonUpdate(fightButtons);
	}
	else
	{
		for (auto it = character[playercharacterID]->GetDamageEffect().begin(); it != character[playercharacterID]->GetDamageEffect().end();)
		{
			DamageEffect* de = *it;
			de->Update();
			if (de->GetTimer() < 0)
			{
				delete de;
				it = character[playercharacterID]->GetDamageEffect().erase(it);
			}
			else
			{
				++it;
			}
		}

		for (auto it = character[opponents[stageCount]]->GetDamageEffect().begin(); it != character[opponents[stageCount]]->GetDamageEffect().end();)
		{
			DamageEffect* de = *it;
			de->Update();
			if (de->GetTimer() < 0)
			{
				delete de;
				it = character[opponents[stageCount]]->GetDamageEffect().erase(it);
			}
			else
			{
				++it;
			}
		}

		if (isPlayertarun) TurnProces(playercharacterID);
		else EnemyTurnProces(opponents[stageCount]);

		/*if (tarnendFlag)
		{
			StatusEffectProces();

			if (isPlayertarun)
			{
				if (character[playercharacterID]->GetAbnormal(AbnormalType::UltimatePowerUp))
				{
					character[playercharacterID]->HealHP(character[playercharacterID]->GetStatus(CharacterStatus::MaxHP) * 0.05f);
				}

				if (character[playercharacterID]->GetAbnormal(AbnormalType::Poison))
				{
					character[playercharacterID]->TakeDamage(character[playercharacterID]->GetStatus(CharacterStatus::HP) * 0.05f);
				}

				character[playercharacterID]->CountAbnormal();
			}
			else
			{
				if (character[opponents[stageCount]]->GetAbnormal(AbnormalType::UltimatePowerUp))
				{
					character[opponents[stageCount]]->HealHP(character[playercharacterID]->GetStatus(CharacterStatus::MaxHP) * 0.05f);
				}

				if (character[opponents[stageCount]]->GetAbnormal(AbnormalType::Poison))
				{
					character[opponents[stageCount]]->TakeDamage(character[opponents[stageCount]]->GetStatus(CharacterStatus::HP) * 0.05f);
				}

				character[opponents[stageCount]]->CountAbnormal();
			}

			tarnendFlag = false;

			isPlayertarun = !isPlayertarun;

			if (isPlayertarun)
			{
				playerPuzzle->ResetCursor();
				character[playercharacterID]->ChangeisPuzzlePlaying(true);
			}
			else
			{
				enemyPuzzle->ResetCursor();
				character[opponents[stageCount]]->ChangeisPuzzlePlaying(true);
			}
		}*/

		if (character[opponents[stageCount]]->GetStatus(CharacterStatus::HP) < (character[opponents[stageCount]]->GetStatus(CharacterStatus::MaxHP) / 10) * 3 ||
			character[playercharacterID]->GetStatus(CharacterStatus::HP) < (character[playercharacterID]->GetStatus(CharacterStatus::MaxHP) / 10) * 3)
		{
			if (!CheckSoundMem(bgm[BGMs::FinalPushBGM]))
			{
				BGM_Stop();
				BGM_Play(BGMs::FinalPushBGM);
			}
		}
		else if (!CheckSoundMem(bgm[BGMs::FightBGM]))
		{
			BGM_Stop();
			BGM_Play(BGMs::FightBGM);
		}

		if (character[opponents[stageCount]]->GetStatus(CharacterStatus::HP) == 0)
		{
			BGM_Stop();
			BGM_Play(BGMs::WinBGM);
			SE_Play(SEs::KOSE);
			playerwinFlag = true;
		}

		if (character[playercharacterID]->GetStatus(CharacterStatus::HP) == 0)
		{
			BGM_Stop();
			SE_Play(SEs::LoseSE);
			SE_Play(SEs::KOSE);
			playerloseFlag = true;
		}

		
	}		

	return NowScene;
}

void BW_Fight::Draw()
{
	// 背景の描画
	PublicBackGround_Draw();

	// キャラクターを描画
	character[playercharacterID]->DrawCharacter_InGame(false);
	character[opponents[stageCount]]->DrawCharacter_InGame(true);


	// HPを描画
	character[playercharacterID]->DrawHP(false);
	character[opponents[stageCount]]->DrawHP(true);


	// パズルの描画に必要な情報を取得
	int hpwidth, hpheight;	// hpバーの高さと幅
	character[playercharacterID]->GetHpGraphSize(hpwidth, hpheight);	// hpバーの高さと幅を取得
	int puzzlebordwidth, puzzlebordheight;	// ボードの高さと幅
	GetGraphSize(graphs[BW_FightGraphs::PuzzleBord], &puzzlebordwidth, &puzzlebordheight);	// ボードの高さと幅を取得する
	// プレイヤー側のパズルボードの描画
	DrawGraph(hpwidth - puzzlebordwidth, SCREENSIZE_Y - puzzlebordheight, graphs[BW_FightGraphs::PuzzleBord], TRUE);	// ボードの描画
	if (isPlayertarun && character[playercharacterID]->GetisPuzzlePlaying()) playerPuzzle->Draw(hpwidth - puzzlebordwidth + 10, SCREENSIZE_Y - puzzlebordheight + 10, true);	// パズルの描画
	else playerPuzzle->Draw(hpwidth - puzzlebordwidth + 10, SCREENSIZE_Y - puzzlebordheight + 10, false);	// パズルの描画
	// 敵側のパズルボードの描画
	DrawGraph(SCREENSIZE_X - hpwidth, SCREENSIZE_Y - puzzlebordheight, graphs[BW_FightGraphs::PuzzleBord], TRUE);	// ボードの描画
	if (!isPlayertarun && character[opponents[stageCount]]->GetisPuzzlePlaying()) enemyPuzzle->Draw(SCREENSIZE_X - hpwidth + 10, SCREENSIZE_Y - puzzlebordheight + 10, true);	// パズルの描画
	else enemyPuzzle->Draw(SCREENSIZE_X - hpwidth + 10, SCREENSIZE_Y - puzzlebordheight + 10, false);	// パズルの描画


	// 必殺技ウィンドウの描画に必要な情報を取得
	int specialbordwidth, specialbordheight;	// ウィンドウの幅と高さ
	GetGraphSize(graphs[BW_FightGraphs::SpecialBord], &specialbordwidth, &specialbordheight);	// ウィンドウの幅と高さを取得
	// プレイヤー側ウィンドウを描画
	DrawGraph(0, SCREENSIZE_Y - specialbordheight, graphs[BW_FightGraphs::SpecialBord], TRUE);
	if (isPlayertarun && !character[playercharacterID]->GetisPuzzlePlaying()) character[playercharacterID]->DrawSpecials(0, SCREENSIZE_Y - specialbordheight, true);
	else character[playercharacterID]->DrawSpecials(0, SCREENSIZE_Y - specialbordheight, false);
	// 敵側のウィンドウを描画
	DrawGraph(SCREENSIZE_X - specialbordwidth, SCREENSIZE_Y - specialbordheight, graphs[BW_FightGraphs::SpecialBord], TRUE);
	if (!isPlayertarun && !character[opponents[stageCount]]->GetisPuzzlePlaying()) character[opponents[stageCount]]->DrawSpecials(SCREENSIZE_X - specialbordwidth, SCREENSIZE_Y - specialbordheight, true);
	else character[opponents[stageCount]]->DrawSpecials(SCREENSIZE_X - specialbordwidth, SCREENSIZE_Y - specialbordheight, false);

	// ゲージウィンドウの描画に必要な情報を取得
	int guagebordwidth, guagebordheight;
	GetGraphSize(graphs[BW_FightGraphs::GuageBord], &guagebordwidth, &guagebordheight);
	// プレイヤー側ウィンドウを描画
	DrawGraph(0, SCREENSIZE_Y - (specialbordheight + guagebordheight + 5), graphs[BW_FightGraphs::GuageBord], TRUE);
	character[playercharacterID]->DrawGuage(0, SCREENSIZE_Y - (specialbordheight + guagebordheight + 5));
	// 敵側のウィンドウを描画
	DrawGraph(SCREENSIZE_X - guagebordwidth, SCREENSIZE_Y - (specialbordheight + guagebordheight + 5), graphs[BW_FightGraphs::GuageBord], TRUE);
	character[opponents[stageCount]]->DrawGuage(SCREENSIZE_X - guagebordwidth, SCREENSIZE_Y - (specialbordheight + guagebordheight + 5));

	for (DamageEffect* de : character[playercharacterID]->GetDamageEffect())
	{
		de->Draw();
	}

	for (DamageEffect* de : character[opponents[stageCount]]->GetDamageEffect())
	{
		de->Draw();
	}

	if (character[playercharacterID]->GetPlayingSpecial() != nullptr && character[playercharacterID]->GetPlayingSpecial()->GetDrawGraphCount() > 0)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		DrawBox(0, 0, SCREENSIZE_X, SCREENSIZE_Y, GetColor(255, 255, 255), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		character[playercharacterID]->DrawSpecialGraph();
	}
	if (character[opponents[stageCount]]->GetPlayingSpecial() != nullptr && character[opponents[stageCount]]->GetPlayingSpecial()->GetDrawGraphCount() > 0)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		DrawBox(0, 0, SCREENSIZE_X, SCREENSIZE_Y, GetColor(255, 255, 255), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		character[opponents[stageCount]]->DrawSpecialGraph();
	}

	if (playerwinFlag)
	{
		SetFontSize(368);
		DrawString((SCREENSIZE_X / 2) - (GetFontSize() / 2 * 1.5f), (SCREENSIZE_Y / 2) - (GetFontSize() / 2), "WIN", GetColor(255, 255, 0));
		SetFontSize(DEFAULTFONTSIZE);
	}

	if (playerloseFlag)
	{
		SetFontSize(368);
		DrawString((SCREENSIZE_X / 2) - (GetFontSize() / 2 * 2), (SCREENSIZE_Y / 2) - (GetFontSize() / 2), "LOSE", GetColor(0, 0, 255));
		SetFontSize(DEFAULTFONTSIZE);
	}

	// ポーズ中なら
	if (isPause)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 155);	// 透明度を約50%にする
		DrawBox(0, 0, SCREENSIZE_X, SCREENSIZE_Y, GetColor(0, 0, 0), TRUE);	// 画面全体を半透明の黒で覆う
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);	// 透明度をもとに戻す

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 200);	// 透明度を約80%にする
		DrawBox((SCREENSIZE_X / 2) - ((BUTTONWIDTH / 2) + 10), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 15),
				(SCREENSIZE_X / 2) + ((BUTTONWIDTH / 2) + 10), (SCREENSIZE_Y / 2) + ((BUTTONHEIGHT * 1.5f) + 15), GetColor(0, 0, 0), TRUE);	// 画面中央にボタンを配置する箱を描画する
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);	// 透明度をもとに戻す
		DrawFlame((SCREENSIZE_X / 2) - ((BUTTONWIDTH / 2) + 10), (SCREENSIZE_Y / 2) - ((BUTTONHEIGHT * 1.5f) + 15),
			(SCREENSIZE_X / 2) + ((BUTTONWIDTH / 2) + 10), (SCREENSIZE_Y / 2) + ((BUTTONHEIGHT * 1.5f) + 15), 3.0f, GetColor(255, 255, 0));	// 箱を黄色い枠で覆う

		ButtonDraw(fightButtons);
	}
}

void BW_Fight::TurnProces(int characternumber)
{
	if(cheating) if (Input[KEY_INPUT_I] == 1) character[characternumber]->AddSpecialGauge(100);

	if (character[characternumber]->GetPlayingSpecial() != nullptr)
	{
		if (character[characternumber]->GetPlayingSpecial()->GetisPlaying())
		{
			character[characternumber]->GetPlayingSpecial()->Update();

			if (character[characternumber]->GetPlayingSpecial()->GetPlzEffect() == PlzEffect::My_Plz) PlayEffect(characternumber);
			else if (character[characternumber]->GetPlayingSpecial()->GetPlzEffect() == PlzEffect::Enemy_Plz) PlayEffect(character[characternumber]->GetNowEnemyID());
			else if (!character[characternumber]->GetPlayingSpecial()->GetisPlaying())
			{
				TurnEndProces(characternumber);

				character[characternumber]->ChangeToinactivation_Special();
			}
		}
		else
		{
			character[characternumber]->ChangeToinactivation_Special();
		}

		return;
	}

	if (character[characternumber]->GetAbnormal(AbnormalType::StatusZero)) character[characternumber]->DecreaseSpecialGauge(character[characternumber]->GetStatus(CharacterStatus::SpecialGauge));

	character[characternumber]->HealHP(character[characternumber]->GetDecreasedHp() / 2);
	character[characternumber]->ResetDecreasedHp();

	if (character[characternumber]->GetAbnormal(AbnormalType::isStan))
	{
		TurnEndProces(characternumber);

		return;
	}

	//if (character[characternumber]->GetisStan())
	//{
	//	if (character[characternumber]->GetStanTurn() == 0)
	//	{
	//		character[characternumber]->ChangeisStan(false, 0);
	//	}
	//	else
	//	{
	//		character[characternumber]->StanTurnCount();

	//		/*tarnendFlag = true;*/

	//		TurnEndProces(characternumber);

	//		return;
	//	}	
	//}

	if (character[characternumber]->GetPuzzle()->GetBordBusy())
	{
		character[characternumber]->GetPuzzle()->Update();

		return;
	}
	else if (character[characternumber]->GetPuzzle()->GetisPlayed())
	{
		/*BallEffectProces(characternumber);

		character[characternumber]->GetPuzzle()->ChangeisPlayed(false);
		tarnendFlag = true;*/

		PlayEffect(characternumber);

		TurnEndProces(characternumber);

		return;
	}

	if (previousInput[KeyInput::Change] == false && nowInput[KeyInput::Change] == true)
	{
		character[characternumber]->ChangeisPuzzlePlaying(!character[characternumber]->GetisPuzzlePlaying());

		if (character[characternumber]->GetisPuzzlePlaying())
		{
			character[characternumber]->GetPuzzle()->ResetCursor();
		}
		else
		{
			selectSpecial = 0;
			// 番号変更後の選ばれてるボタンのisSelectedをtrueにし、ほかのボタンのisSelectedをfalseにする
			character[characternumber]->ChangeSpecialSelected(selectSpecial, true);
			for (int i = 0; i < Specials::Special_Max; i++)
			{
				if (i != selectSpecial) character[characternumber]->ChangeSpecialSelected(i, false);
			}

			character[characternumber]->GetPuzzle()->CancelSelect();
		}
	}

	if (character[characternumber]->GetisPuzzlePlaying()) character[characternumber]->GetPuzzle()->Update();
	else
	{
		// 上が、前フレームに押されていなくて、現在フレームに押されていたら
		if (previousInput[KeyInput::Up] == false && nowInput[KeyInput::Up] == true)
		{
			// 選ばれてるボタンの番号を1減らす
			selectSpecial--;
			// 番号がマイナスになったら、最大値にする
			if (selectSpecial < 0) selectSpecial = Specials::Special_Max - 1;

			// 番号変更後の選ばれてるボタンのisSelectedをtrueにし、ほかのボタンのisSelectedをfalseにする
			character[characternumber]->ChangeSpecialSelected(selectSpecial, true);
			for (int i = 0; i < Specials::Special_Max; i++)
			{
				if (i != selectSpecial) character[characternumber]->ChangeSpecialSelected(i, false);
			}
		}

		// 下が、前フレームに押されていなくて、現在フレームに押されていたら
		if (previousInput[KeyInput::Down] == false && nowInput[KeyInput::Down] == true)
		{
			// 選ばれてるボタンの番号を1増やす
			selectSpecial++;
			// 番号がマイナスになったら、最大値にする
			if (selectSpecial == Specials::Special_Max) selectSpecial = 0;

			// 番号変更後の選ばれてるボタンのisSelectedをtrueにし、ほかのボタンのisSelectedをfalseにする
			character[characternumber]->ChangeSpecialSelected(selectSpecial, true);
			for (int i = 0; i < Specials::Special_Max; i++)
			{
				if (i != selectSpecial) character[characternumber]->ChangeSpecialSelected(i, false);
			}
		}

		if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
		{
			if (character[characternumber]->GetSpecialMove(selectSpecial)->GetCost() <= character[characternumber]->GetStatus(CharacterStatus::SpecialGauge)) character[characternumber]->ChangeToActivation_Special(selectSpecial);
		}
	}
}

void BW_Fight::BallEffectProces(int characternumber)
{
	powers.attack = character[characternumber]->AttackPowerUp(character[characternumber]->GetPuzzle()->GetPowerUp(BallType::Attack_Ball));
	powers.stan = character[characternumber]->StanPowerUp(character[characternumber]->GetPuzzle()->GetPowerUp(BallType::Stan_Ball));
	powers.defense = character[characternumber]->DefensePowerUp(character[characternumber]->GetPuzzle()->GetPowerUp(BallType::Defense_Ball));
	powers.heal = character[characternumber]->HealPowerUp(character[characternumber]->GetPuzzle()->GetPowerUp(BallType::Heal_Ball));
	powers.special = character[characternumber]->SpecialPowerUp(character[characternumber]->GetPuzzle()->GetPowerUp(BallType::Special_Ball));

	character[characternumber]->GetPuzzle()->ResetPowerUp();
}

void BW_Fight::StatusEffectProces(int characternumber)
{
	if (character[characternumber]->GetAbnormal(AbnormalType::IfStanIgnoresDefense) && character[character[characternumber]->GetNowEnemyID()]->GetAbnormal(AbnormalType::isStan))
	{
		if (character[characternumber]->GetAbnormal(AbnormalType::RedBallTrap)) character[characternumber]->TakeDamage(powers.attack);
		else character[character[characternumber]->GetNowEnemyID()]->DecreaseHP(powers.attack);
	}
	else
	{
		if (character[characternumber]->GetAbnormal(AbnormalType::RedBallTrap)) character[characternumber]->TakeDamage(powers.attack);
		else character[character[characternumber]->GetNowEnemyID()]->TakeDamage(powers.attack);
	}

	if (character[characternumber]->GetAbnormal(AbnormalType::AddAttackToStan)) character[character[characternumber]->GetNowEnemyID()]->TakeStan(powers.stan + powers.attack);
	else character[character[characternumber]->GetNowEnemyID()]->TakeStan(powers.stan);

	character[characternumber]->AddDefenseArmor(powers.defense);
	character[characternumber]->HealHP(powers.heal);
	character[characternumber]->AddSpecialGauge(powers.special);

	PowersReset();
}

void BW_Fight::PowersReset()
{
	powers.attack = 0;
	powers.defense = 0;
	powers.heal = 0;
	powers.special = 0;
	powers.stan = 0;
}

void BW_Fight::PlayEffect(int characternumber)
{
	BallEffectProces(characternumber);

	character[characternumber]->GetPuzzle()->ChangeisPlayed(false);

	StatusEffectProces(characternumber);
}

void BW_Fight::TurnEndProces(int characternumber)
{

	if (character[characternumber]->GetAbnormal(AbnormalType::UltimatePowerUp))
	{
		character[characternumber]->HealHP(character[characternumber]->GetStatus(CharacterStatus::MaxHP) * 0.05f);
	}

	if (character[characternumber]->GetAbnormal(AbnormalType::Poison))
	{
		character[characternumber]->TakeDamage(character[characternumber]->GetStatus(CharacterStatus::HP) * 0.05f);
	}

	character[characternumber]->CountAbnormal();

	/*tarnendFlag = false;*/

	isPlayertarun = !isPlayertarun;

	character[character[characternumber]->GetNowEnemyID()]->GetPuzzle()->ResetCursor();
	character[character[characternumber]->GetNowEnemyID()]->ChangeisPuzzlePlaying(true);
}


void BW_Fight::EnemyTurnProces(int characternumber)
{
	if (character[characternumber]->GetPlayingSpecial() != nullptr)
	{
		if (character[characternumber]->GetPlayingSpecial()->GetisPlaying())
		{
			character[characternumber]->GetPlayingSpecial()->Update();

			if (character[characternumber]->GetPlayingSpecial()->GetPlzEffect() == PlzEffect::My_Plz) PlayEffect(characternumber);
			else if (character[characternumber]->GetPlayingSpecial()->GetPlzEffect() == PlzEffect::Enemy_Plz) PlayEffect(character[characternumber]->GetNowEnemyID());
			else if (!character[characternumber]->GetPlayingSpecial()->GetisPlaying())
			{
				TurnEndProces(characternumber);

				character[characternumber]->ChangeToinactivation_Special();
			}
		}
		else
		{
			character[characternumber]->ChangeToinactivation_Special();
		}

		return;
	}

	if (character[characternumber]->GetAbnormal(AbnormalType::StatusZero)) character[characternumber]->DecreaseSpecialGauge(character[characternumber]->GetStatus(CharacterStatus::SpecialGauge));

	character[characternumber]->HealHP(character[characternumber]->GetDecreasedHp() / 2);
	character[characternumber]->ResetDecreasedHp();

	if (character[characternumber]->GetAbnormal(AbnormalType::isStan))
	{
		TurnEndProces(characternumber);

		return;
	}

	//if (character[characternumber]->GetisStan())
	//{
	//	if (character[characternumber]->GetStanTurn() == 0)
	//	{
	//		character[characternumber]->ChangeisStan(false, 0);
	//	}
	//	else
	//	{
	//		character[characternumber]->StanTurnCount();

	//		/*tarnendFlag = true;*/

	//		TurnEndProces(characternumber);

	//		return;
	//	}	
	//}

	if (character[characternumber]->GetPuzzle()->GetBordBusy())
	{
		character[characternumber]->GetPuzzle()->Update();

		return;
	}
	else if (character[characternumber]->GetPuzzle()->GetisPlayed())
	{
		/*BallEffectProces(characternumber);

		character[characternumber]->GetPuzzle()->ChangeisPlayed(false);
		tarnendFlag = true;*/

		PlayEffect(characternumber);

		TurnEndProces(characternumber);

		return;
	}

	for (int i = 0; i < static_cast<int>(Specials::Special_Max); i++)
	{
		if (character[characternumber]->GetSpecialMove(i)->GetCost() <= character[characternumber]->GetStatus(CharacterStatus::SpecialGauge) &&
			GetRand(1) == 1)
		{
			character[characternumber]->ChangeToActivation_Special(i);

			return;
		}
	}

	character[characternumber]->GetPuzzle()->EnemyPlay();

	//if (previousInput[KeyInput::Change] == false && nowInput[KeyInput::Change] == true)
	//{
	//	character[characternumber]->ChangeisPuzzlePlaying(!character[characternumber]->GetisPuzzlePlaying());

	//	if (character[characternumber]->GetisPuzzlePlaying())
	//	{
	//		character[characternumber]->GetPuzzle()->ResetCursor();
	//	}
	//	else
	//	{
	//		selectSpecial = 0;
	//		// 番号変更後の選ばれてるボタンのisSelectedをtrueにし、ほかのボタンのisSelectedをfalseにする
	//		character[characternumber]->ChangeSpecialSelected(selectSpecial, true);
	//		for (int i = 0; i < Specials::Special_Max; i++)
	//		{
	//			if (i != selectSpecial) character[characternumber]->ChangeSpecialSelected(i, false);
	//		}

	//		character[characternumber]->GetPuzzle()->CancelSelect();
	//	}
	//}

	//if (character[characternumber]->GetisPuzzlePlaying()) character[characternumber]->GetPuzzle()->Update();
	//else
	//{
	//	// 上が、前フレームに押されていなくて、現在フレームに押されていたら
	//	if (previousInput[KeyInput::Up] == false && nowInput[KeyInput::Up] == true)
	//	{
	//		// 選ばれてるボタンの番号を1減らす
	//		selectSpecial--;
	//		// 番号がマイナスになったら、最大値にする
	//		if (selectSpecial < 0) selectSpecial = Specials::Special_Max - 1;

	//		// 番号変更後の選ばれてるボタンのisSelectedをtrueにし、ほかのボタンのisSelectedをfalseにする
	//		character[characternumber]->ChangeSpecialSelected(selectSpecial, true);
	//		for (int i = 0; i < Specials::Special_Max; i++)
	//		{
	//			if (i != selectSpecial) character[characternumber]->ChangeSpecialSelected(i, false);
	//		}
	//	}

	//	// 下が、前フレームに押されていなくて、現在フレームに押されていたら
	//	if (previousInput[KeyInput::Down] == false && nowInput[KeyInput::Down] == true)
	//	{
	//		// 選ばれてるボタンの番号を1増やす
	//		selectSpecial++;
	//		// 番号がマイナスになったら、最大値にする
	//		if (selectSpecial == Specials::Special_Max) selectSpecial = 0;

	//		// 番号変更後の選ばれてるボタンのisSelectedをtrueにし、ほかのボタンのisSelectedをfalseにする
	//		character[characternumber]->ChangeSpecialSelected(selectSpecial, true);
	//		for (int i = 0; i < Specials::Special_Max; i++)
	//		{
	//			if (i != selectSpecial) character[characternumber]->ChangeSpecialSelected(i, false);
	//		}
	//	}

	//	if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
	//	{
	//		character[characternumber]->ChangeToActivation_Special(selectSpecial);
	//	}
	//}
}