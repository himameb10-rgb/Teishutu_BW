#pragma once
#include "Publics.h"
#include <string>
#include "Button.h"

class BW_Result : public  SceneBase
{
public:
	BW_Result();
	~BW_Result();
	Scene Update();
	void Draw();
private:
	int messagewindowGraph;
	std::string message;

	bool isbuttondrowing;

	std::vector<Button*> resultButtons;
};