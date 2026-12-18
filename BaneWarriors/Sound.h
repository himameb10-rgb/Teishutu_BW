#pragma once
#include "Publics.h"

enum BGMs
{
	CharacterSelectBGM,
	WaitFightBGM,
	FightBGM,
	FinalPushBGM,
	WinBGM,
	CreditsBGM,
	BGM_Max
};

enum SEs
{
	DecisionSE,
	SelectSE,
	TitleSelectSE,
	CharacterSelectSE,
	KOSE,
	LoseSE,
	WOMEN_SpecialSE_1,
	WOMEN_SpecialSE_2,
	WOMEN_SpecialSE_3,
	KUTIGAMA_SpecialSE_1,
	KUTIGAMA_SpecialSE_2,
	KUTIGAMA_SpecialSE_3,
	MAGGOT_SpecialSE_1,
	MAGGOT_SpecialSE_2,
	MAGGOT_SpecialSE_3,
	HALI_SpecialSE_1,
	HALI_SpecialSE_2,
	HALI_SpecialSE_3,
	ULT_SpecialSE,
	SE_Max
};


extern int bgm[BGMs::BGM_Max];
extern int se[SEs::SE_Max];

void Sound_Init();

void BGM_Play(BGMs bgmNum);
void SE_Play(SEs seNum);
void BGM_Stop();
void SE_Stop();