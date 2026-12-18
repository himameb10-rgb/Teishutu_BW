#pragma once
#include "Publics.h"
#include <string>

enum Pair
{
	KUTIMOMO,
	HALIGAMA,
	DOMIMAGO,
	Pair_Max
};

class BW_RivalTalk : public  SceneBase
{
public:
	BW_RivalTalk();
	~BW_RivalTalk();
	Scene Update();
	void Draw();
private:
	int messagewindowGraph;
	std::string message[6];

	Pair pair;

	int TalkCount;
};