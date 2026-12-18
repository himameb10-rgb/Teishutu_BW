#include "BW_Ending.h"
#include "Characters.h"

BW_Ending::BW_Ending()
{
	backgroundHandle = character[playercharacterID]->GetEndingGraph();
	messagewindowGraph = LoadGraph(ASSETS"MessageWindow.png");

	endingText = character[playercharacterID]->GetEndingText();

	textCount = 0;
}

BW_Ending::~BW_Ending()
{
	DeleteGraph(messagewindowGraph);
}

Scene BW_Ending::Update()
{
	if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
	{
		textCount++;

		if (textCount == endingText.size()) return Scene::Credits;
	}

	return NowScene;
}

void BW_Ending::Draw()
{
	DrawGraph(0, 0, backgroundHandle, FALSE);

	int message_x, message_y;
	int message_width, message_height;
	GetGraphSize(messagewindowGraph, &message_width, &message_height);
	message_x = (SCREENSIZE_X / 2) - (message_width / 2);
	message_y = SCREENSIZE_Y - message_height;
	DrawGraph(message_x, message_y, messagewindowGraph, TRUE);

	DrawString(message_x + 80, message_y + 50, endingText[textCount].c_str(), GetColor(255, 255, 255));
}