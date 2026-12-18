#include"BW_Credits.h"

BW_Credits::BW_Credits() 
{
	creditsText = "『ベインウォーリアーズ』スタッフ\n"
				  "\n"
				  "\n"
				  "企画\n"
				  "Ｈａｓｈｉｙａ＿Ｓｅｎｓｅｉ\n"
				  "\n"
				  "テキスト\n"
				  "Ｈａｓｈｉｙａ＿Ｓｅｎｓｅｉ\n"
				  "（＊＊＊＊＊）\n"
				  "\n"
				  "プログラム\n"
				  "（自分の名前）\n"
				  "\n"
				  "グラフィック\n"
				  "使用Ａｉ\n"
				  "Ｎａｎｏｂａｎａｎａ２\n"
				  "（＊＊＊＊）\n"
				  "\n"
				  "生成\n"
				  "（＊＊＊＊）\n"
				  "\n"
				  "素材\n"
				  "（素材サイト）\n"
				  "\n"
				  "ＢＧＭ・ＳＥ\n"
				  "（素材サイト）\n"
				  "\n"
				  "調整\n"
				  "（＊＊＊＊）\n"
				  "\n"
				  "デバッグ\n"
				  "（＊＊＊＊）"
				  "\n"
				  "スペシャルサンクス\n"
				  "（unityとか）\n"
				  "\n"
				  "\n"
				  "\n"
				  "制作\n"
				  "\n"
				  "千葉情報ＩＴクリエイター専門学校\n"
				  "２年２１組\n"
				  "２年２２組\n"; 

	drawPos_x = SCREENSIZE_X / 4;
	drawPos_y = SCREENSIZE_Y;

	skipText = "「決定」でタイトルへ";
}

BW_Credits::~BW_Credits()
{

}


Scene BW_Credits::Update()
{
	if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
	{
		return Scene::Title;
	}

	return NowScene;
}

void BW_Credits::Draw()
{
	DrawString(drawPos_x, drawPos_y, creditsText.c_str(), GetColor(255, 255, 255));
	drawPos_y -= 2;

	SetFontSize(36);
	int skipdrawpos_x = SCREENSIZE_X - (skipText.size() / 2) * GetFontSize();
	DrawString(skipdrawpos_x, SCREENSIZE_Y - GetFontSize(), skipText.c_str(), GetColor(255, 255, 255));
	SetFontSize(DEFAULTFONTSIZE);
}