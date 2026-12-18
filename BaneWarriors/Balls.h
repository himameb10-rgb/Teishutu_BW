#pragma once
#include "BallBase.h"

#define BALLGRAPH "BallGraph/"	// ボールの画像の入ってるファイル

enum BallType
{
	Attack_Ball,
	Defense_Ball,
	Stan_Ball,
	Special_Ball,
	Heal_Ball,
	Almighty_Ball,
	Annoying_Ball,
	Balls_Max
};

extern int ballgraphs[BallType::Balls_Max];

void BallGraph_Init();
void BallGraph_Delete();

BallBase* BallCreate(int whatball);

class AttackBall : public BallBase
{
public:
	AttackBall();
};

class DefenseBall : public BallBase
{
public:
	DefenseBall();
};

class StanBall : public BallBase
{
public:
	StanBall();
};

class SpecialBall : public BallBase
{
public:
	SpecialBall();
};

class HealBall : public BallBase
{
public:
	HealBall();
};

class AlmightyBall : public BallBase
{
public:
	AlmightyBall();
};

class AnnoyingBall : public BallBase
{
public:
	AnnoyingBall();
};

