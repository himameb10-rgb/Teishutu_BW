#include "Sound.h"

int bgm[BGMs::BGM_Max];
int se[SEs::SE_Max];

void Sound_Init()
{
	bgm[BGMs::CharacterSelectBGM] = LoadSoundMem(ASSETS"CharacterSelectBGM.mp3");
	ChangeVolumeSoundMem(128, bgm[BGMs::CharacterSelectBGM]);
	bgm[BGMs::WaitFightBGM] = LoadSoundMem(ASSETS"WaitFightBGM.mp3");
	ChangeVolumeSoundMem(128, bgm[BGMs::WaitFightBGM]);
	bgm[BGMs::FightBGM] = LoadSoundMem(ASSETS"FightBGM.mp3");
	ChangeVolumeSoundMem(128, bgm[BGMs::FightBGM]);
	bgm[BGMs::FinalPushBGM] = LoadSoundMem(ASSETS"FinalPush.mp3");
	ChangeVolumeSoundMem(128, bgm[BGMs::FinalPushBGM]);
	bgm[BGMs::WinBGM] = LoadSoundMem(ASSETS"WinBGM.mp3");
	ChangeVolumeSoundMem(128, bgm[BGMs::WinBGM]);
	bgm[BGMs::CreditsBGM] = LoadSoundMem(ASSETS"CreditsBGM.mp3");

	se[SEs::DecisionSE] = LoadSoundMem(ASSETS"DecisionSE.mp3");
	se[SEs::SelectSE] = LoadSoundMem(ASSETS"SelectSE.wav");
	se[SEs::TitleSelectSE] = LoadSoundMem(ASSETS"TitleSelectSE.mp3");
	se[SEs::CharacterSelectSE] = LoadSoundMem(ASSETS"CharacterSelectSE.wav");
	se[SEs::KOSE] = LoadSoundMem(ASSETS"KOSE.mp3");
	se[SEs::LoseSE] = LoadSoundMem(ASSETS"LoseSE.mp3");
	se[SEs::WOMEN_SpecialSE_1] = LoadSoundMem(ASSETS"WOMEN_SpecialSE_1.mp3");
	se[SEs::WOMEN_SpecialSE_2] = LoadSoundMem(ASSETS"WOMEN_SpecialSE_2.mp3");
	se[SEs::WOMEN_SpecialSE_3] = LoadSoundMem(ASSETS"WOMEN_SpecialSE_3.mp3");
	se[SEs::KUTIGAMA_SpecialSE_1] = LoadSoundMem(ASSETS"KUTIGAMA_SpecialSE_1.mp3");
	se[SEs::KUTIGAMA_SpecialSE_2] = LoadSoundMem(ASSETS"KUTIGAMA_SpecialSE_2.mp3");
	se[SEs::KUTIGAMA_SpecialSE_3] = LoadSoundMem(ASSETS"KUTIGAMA_SpecialSE_3.mp3");
	se[SEs::MAGGOT_SpecialSE_1] = LoadSoundMem(ASSETS"MAGGOT_SpecialSE_1.mp3");
	se[SEs::MAGGOT_SpecialSE_2] = LoadSoundMem(ASSETS"MAGGOT_SpecialSE_2.mp3");
	se[SEs::MAGGOT_SpecialSE_3] = LoadSoundMem(ASSETS"MAGGOT_SpecialSE_3.mp3");
	se[SEs::HALI_SpecialSE_1] = LoadSoundMem(ASSETS"HALI_SpecialSE_1.mp3");
	se[SEs::HALI_SpecialSE_2] = LoadSoundMem(ASSETS"HALI_SpecialSE_2.mp3");
	se[SEs::HALI_SpecialSE_3] = LoadSoundMem(ASSETS"HALI_SpecialSE_3.mp3");
	se[SEs::ULT_SpecialSE] = LoadSoundMem(ASSETS"ULT_SpecialSE.mp3");
}

void BGM_Play(BGMs bgmNum)
{
	PlaySoundMem(bgm[bgmNum], DX_PLAYTYPE_LOOP, TRUE);
}

void SE_Play(SEs seNum)
{
	PlaySoundMem(se[seNum], DX_PLAYTYPE_BACK, TRUE);
}

void BGM_Stop()
{
	for (int i = 0; i < BGMs::BGM_Max; i++)
	{
		StopSoundMem(bgm[i]);
	}
}

void SE_Stop()
{
	for (int i = 0; i < BGMs::BGM_Max; i++)
	{
		StopSoundMem(se[i]);
	}
}