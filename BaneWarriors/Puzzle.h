#pragma once
#include "Balls.h"
#include <vector>

#define PUZZLEBORDWIDTH 6	// パズルの横のマスの数
#define PUZZLEBORDHEIGHT 10	// パズルの縦のマスの数

#define NOSELECT -1	// ボールが選択されてない時にselectedBallに入る値

#define NOTYET 0	// 未探索
#define ALREADY 1	// 探索済み

struct DeletePoint
{
	int x;
	int y;
};

struct PowerUp
{
	int attack;
	int defense;
	int stan;
	int heal;
	int special;
};

struct PossibilityDelete
{
	std::vector<DeletePoint> vector;
	int type;
};

class Puzzle 
{
public:
	Puzzle();
	~Puzzle();
	void Reset();
	void Update();
	void EnemyPlay();
	void Draw(int Pos_x, int Pos_y, bool drawcursor);
	bool GetBordBusy();
	void CancelSelect();
	int GetPowerUp(int type);
	void ResetPowerUp();
	void ChangeisPlayed(bool change);
	bool GetisPlayed();
	void SearchATypeAndAddDisappearArray(BallType type);
	void BlinkAndDelete(bool powerup);
	void JustDelete(bool powerup);
	void FillTheEmpty(BallType type);
	void ChackMatches();
	void ResetCursor();
private:
	void LookForLump(int x, int y, int type, std::vector<DeletePoint> &tempvector);
	int alreadyLook[PUZZLEBORDHEIGHT][PUZZLEBORDWIDTH];
	std::vector<PossibilityDelete> disappearArray;

	void LookForBallAndChangeDraping(int x, int y);

	void AddPowerUps(int type, int amount);

	void SwapBall(int x_1, int y_1, int x_2, int y_2);

	BallBase* puzzlebord[PUZZLEBORDHEIGHT][PUZZLEBORDWIDTH];
	int cursor_x;
	int cursor_y;
	int selectedBall_x;
	int selectedBall_y;

	bool isDroping;

	bool isPlayed;

	PowerUp powerups;
};