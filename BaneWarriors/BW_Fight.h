#pragma once
#include "Publics.h"
#include "Puzzle.h"
#include "Characters.h"
#include "Button.h"
#include <vector>
#include "Sound.h"

#define PLAYERPUZZLEPOS_X 430
#define PLAYERPUZZLEPOS_Y 230
#define ENEMYPUZZLEPOS_X 940
#define ENEMYPUZZLEPOS_Y 230

enum BW_FightGraphs
{
	PuzzleBord,
	GuageBord,
	SpecialBord,
	BW_FightGraphs_Max
};

typedef struct
{
	int attack;
	int defense;
	int heal;
	int stan;
	int special;
}Powers;

class BW_Fight : public  SceneBase
{
public:
	BW_Fight();
	~BW_Fight();
	Scene Update();
	void Draw();
private:
	void TurnProces(int characternumber);
	void BallEffectProces(int characternumber);
	void StatusEffectProces(int characternumber);
	void PowersReset();
	void PlayEffect(int characternumber);
	void TurnEndProces(int characternumber);
	void EnemyTurnProces(int characternumber);
	Puzzle* playerPuzzle;
	Puzzle* enemyPuzzle;

	int graphs[BW_FightGraphs_Max];

	bool isPause;
	std::vector<Button*> fightButtons;

	int selectSpecial;

	bool tarnendFlag;
	bool isPlayertarun;

	bool playerwinFlag;
	bool playerloseFlag;

	Powers powers;
};
