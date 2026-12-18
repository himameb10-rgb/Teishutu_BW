#include "Balls.h"
#include "Publics.h"

int ballgraphs[BallType::Balls_Max];

void BallGraph_Init()
{
	ballgraphs[BallType::Attack_Ball] = LoadGraph(ASSETS BALLGRAPH"AttackBall.png");
	ballgraphs[BallType::Defense_Ball] = LoadGraph(ASSETS BALLGRAPH"DefenseBall.png");
	ballgraphs[BallType::Stan_Ball] = LoadGraph(ASSETS BALLGRAPH"StanBall.png");
	ballgraphs[BallType::Special_Ball] = LoadGraph(ASSETS BALLGRAPH"SpecialBall.png");
	ballgraphs[BallType::Heal_Ball] = LoadGraph(ASSETS BALLGRAPH"HealBall.png");
	ballgraphs[BallType::Almighty_Ball] = LoadGraph(ASSETS BALLGRAPH"AlmightyBall.png");
	ballgraphs[BallType::Annoying_Ball] = LoadGraph(ASSETS BALLGRAPH"AnnoyingBall.png");
}

void BallGraph_Delete()
{
	for (int i = 0; i < BallType::Balls_Max; i++)
	{
		DeleteGraph(ballgraphs[i]);
	}
}

BallBase* BallCreate(int whatball)
{
	BallBase* ret = nullptr;
	switch (whatball)
	{
	case Attack_Ball: ret =  new AttackBall();
		break;
	case Defense_Ball: ret = new DefenseBall();
		break;
	case Stan_Ball: ret = new StanBall();
		break;
	case Special_Ball: ret = new SpecialBall();
		break;
	case Heal_Ball: ret = new HealBall();
		break;
	case Almighty_Ball: ret = new AlmightyBall();
		break;
	case Annoying_Ball: ret = new AnnoyingBall();
		break;
	default:
		break;
	}
	return ret;
}


AttackBall::AttackBall()
{
	ballGraph = ballgraphs[BallType::Attack_Ball];
	type = BallType::Attack_Ball;
}

DefenseBall::DefenseBall()
{
	ballGraph = ballgraphs[BallType::Defense_Ball];
	type = BallType::Defense_Ball;
}

StanBall::StanBall()
{
	ballGraph = ballgraphs[BallType::Stan_Ball];
	type = BallType::Stan_Ball;
}

SpecialBall::SpecialBall()
{
	ballGraph = ballgraphs[BallType::Special_Ball];
	type = BallType::Special_Ball;
}

HealBall::HealBall()
{
	ballGraph = ballgraphs[BallType::Heal_Ball];
	type = BallType::Heal_Ball;
}

AlmightyBall::AlmightyBall()
{
	ballGraph = ballgraphs[BallType::Almighty_Ball];
	type = BallType::Almighty_Ball;
}

AnnoyingBall::AnnoyingBall()
{
	ballGraph = ballgraphs[BallType::Annoying_Ball];
	type = BallType::Annoying_Ball;
}