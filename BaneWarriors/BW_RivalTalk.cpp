#include "BW_RivalTalk.h"
#include "Characters.h"

BW_RivalTalk::BW_RivalTalk()
{
	messagewindowGraph = LoadGraph(ASSETS"MessageWindow.png");

	pair = Pair::Pair_Max;

	switch (playercharacterID)
	{
	case CharactersID::Kutinawa_Hube: pair = Pair::KUTIMOMO;
		break;
	case CharactersID::Momotari_Maturi: pair = Pair::KUTIMOMO;
		break;
	case CharactersID::Hali: pair = Pair::HALIGAMA;
		break;
	case CharactersID::Gama: pair = Pair::HALIGAMA;
		break;
	case CharactersID::Dominica: pair = Pair::DOMIMAGO;
		break;
	case CharactersID::Maggot: pair = Pair::DOMIMAGO;
		break;
	default:
		break;
	}

	if (pair == Pair::KUTIMOMO)
	{
		message[0] = "【蛇風兵衛】\nゲッ！　マツリじゃねえか！？\nなんでオマエがこんなとこにいるんだ！？";
		message[1] = "【百足マツリ】\n『ゲッ！』ってなによ！？ \nこのうすらとんかち！！";
		message[2] = "【百足マツリ】\n百足次期党首として、\nここにいるに決まってるでしょ！";
		message[3] = "【蛇風兵衛】\n家のためかよ、くだらねぇ\nそんなもん捨てちまえよ";
		message[4] = "【百足マツリ】\n誰もがアンタみたいなバカになれると思わないで！\nこのバカ風兵衛！！";
		message[5] = "【蛇風兵衛】\n・・・妹と同じ年ごろのガキが来る場所じゃねえぞ\n悪いが、力づくでも国に帰ってもらうぜ";
	}

	if (pair == Pair::HALIGAMA)
	{
		message[0] = "【ＧＡＭＡ】\nウフフフ・・・\nやっと見つけましたよ";
		message[1] = "【ハリ】\nはて・・・？\nガマガエルに知り合いはいないのだが";
		message[2] = "【ＧＡＭＡ】\n腹の立つ人ですね\nこの左目を見ても同じことがいえるかしら？";
		message[3] = "【ハリ】\n殺しそこなったか\n儂ももう年かのう？";
		message[4] = "【ＧＡＭＡ】\nそろそろ棺桶に入る時間よ、おじいちゃん";
		message[5] = "【ハリ】\n死に急ぐか、愚かな\nインド四千年の殺人術、その身に刻むとよい";
	}

	if (pair == Pair::DOMIMAGO)
	{
		message[0] = "【ドミニカ】\nお久しぶりね、Dr.マーゴット\n悪趣味はお変わりないようで";
		message[1] = "【マーゴット】\n私の実験を『悪趣味』の一言で評するとは\nこれだから凡愚は度し難いですね";
		message[2] = "【ドミニカ】\n祖国はあなたの発明を高く評価しています\nよろしければ研究成果だけ、渡していただけないかしら？";
		message[3] = "【マーゴット】\nふむ。パトロンの国籍は選ばない主義でね\nよろしい連れて行きたまえ";
		message[4] = "【ドミニカ】\nごめんなさい\n欲しいのはあなたの研究だけなの\n害虫博士には興味ないわ";
		message[5] = "【マーゴット】\nやれやれ・・・\n降りかかる火の粉は払わねばなりませんか";
	}


	TalkCount = 0;
}

BW_RivalTalk::~BW_RivalTalk()
{

}

Scene BW_RivalTalk::Update()
{
	if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
	{
		TalkCount++;

		if (TalkCount > 5)
		{
			return Scene::Fight;
		}
	}

	return NowScene;
}

void BW_RivalTalk::Draw()
{
	PublicBackGround_Draw();

	character[playercharacterID]->DrawCharacter(0, 0);
	int width, height;
	character[opponents[stageCount]]->GetBigCharacterGraphSize(width, height);
	character[opponents[stageCount]]->DrawCharacter(SCREENSIZE_X - width, 0);

	int message_x, message_y;
	int message_width, message_height;
	GetGraphSize(messagewindowGraph, &message_width, &message_height);
	message_x = (SCREENSIZE_X / 2) - (message_width / 2);
	message_y = SCREENSIZE_Y - message_height;
	DrawGraph(message_x, message_y, messagewindowGraph, TRUE);

	DrawString(message_x + 80, message_y + 50, message[TalkCount].c_str(), GetColor(255, 255, 255));
}