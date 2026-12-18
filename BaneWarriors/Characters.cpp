#include "Characters.h"

int iconWidth;
int iconHeight;

CharacterBase* character[Characters_Max];

/******************************************************************************
* @fn Characters_Init
* @brief キャラクター実体の生成
* @return なし
* @detail
******************************************************************************/
void Characters_Init()
{
	character[Kutinawa_Hube] = new KUTINAWA_HUBE();
	character[Momotari_Maturi] = new MOMOTARI_MATSURI();
	character[Hali] = new HALI();
	character[Gama] = new GAMA();
	character[Dominica] = new DOMINICA();
	character[Maggot] = new MAGGOT();
}



/******************************************************************************
* @fn KUTINAWA_HUBE::KUTINAWA_HUBE
* @brief 蛇のコンストラクタ
* @return なし
* @detail ここでアイコンの幅と高さも取得する
******************************************************************************/
KUTINAWA_HUBE::KUTINAWA_HUBE()
{
	// ★newの引数に CharactersID::Kutinawa_Hube を直接指定
	specialmoves[Specials::Special_1] = new KUTINAWASpecial_1(CharactersID::Kutinawa_Hube);
	specialmoves[Specials::Special_2] = new KUTINAWASpecial_2(CharactersID::Kutinawa_Hube);
	specialmoves[Specials::Special_3] = new KUTINAWASpecial_3(CharactersID::Kutinawa_Hube);
	specialmoves[Specials::Special_4] = new KUTINAWASpecial_4(CharactersID::Kutinawa_Hube);

	graphs[CharacterGraphs::BigCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA.png");
	graphs[CharacterGraphs::SmallCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_InGame.png");
	graphs[CharacterGraphs::Icon] = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Icon.png");
	graphs[CharacterGraphs::NamePlate] = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_nameplate.png");
	graphs[CharacterGraphs::Explanation] = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_explanation.png");
	graphs[CharacterGraphs::Hp] = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_HP.png");
	graphs[CharacterGraphs::Special] = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_SpecialGraph.png");
	graphs[CharacterGraphs::Ending] = LoadGraph(ASSETS CHARACTERGRAPH"KUTINAWA_Ending.png");

	waitfightIconPos_x = 820;
	waitfightIconPos_y = 780;

	maxhp = 200;
	hp = maxhp;
	defaultattack = 20;
	defaultdefense = 5;
	defaultstanpower = 4;
	defensearmor = 20;

	rivalID = CharactersID::Momotari_Maturi;

	playermessage[0] = "中の下ってところかな？\n落ち込むなって、強くなったらまたやろうぜ";
	playermessage[1] = "けっこう修行してるからな\nその辺の差が出ただけのことだぜ";
	playermessage[2] = "アンタ、まあまあ強かったぜ\n次やるときはどうなるかわかんねえな";
	enemymessage = "スローな技だな\n思わず寝ちまうとこだったぜ";

	GetGraphSize(graphs[CharacterGraphs::Icon], &iconWidth, &iconHeight);

	endingText.push_back("大会優勝から数日後。\n風兵衛は大金の入った賞金袋を肩に担ぎ、\n故郷へ向かう山道を歩いていた。\n");
	endingText.push_back("【蛇風兵衛】\nいやー、疲れた疲れた」\nやっぱ自由に旅してる方が性に合ってるぜ」\n");
	endingText.push_back("賞金目当てで参加した大会。\n強敵ばかりだったが、\nなんとか優勝することができた。\n");
	endingText.push_back("これで妹の学費もしばらくは困らない。\nそう思っていた。\n故郷に戻ったその日。\n");
	endingText.push_back("妹に賞金袋を渡した瞬間――\n【妹】\n「はぁ？」\n");
	endingText.push_back("【蛇風兵衛】\n「いやだから学費だよ学費」\n「兄ちゃん頑張って稼いできたんだぜ」\n");
	endingText.push_back("【妹】\n「誰が頼んだのよ！」\n");
	endingText.push_back("【蛇風兵衛】\n「えっ」\n");
	endingText.push_back("【妹】\n「勝手に危ないことして！」\n\n「私はアンタが無事ならそれでいいの！」\n");
	endingText.push_back("風兵衛はぽかんとする。\n");
	endingText.push_back("【蛇風兵衛】\n「・・・怒られた」\n");
	endingText.push_back("【妹】\n「当たり前でしょ！」\n");
	endingText.push_back("数分後。\n正座。\n");
	endingText.push_back("【蛇風兵衛】\n「すみませんでした」\n");
	endingText.push_back("【妹】\n「反省してる？」\n");
	endingText.push_back("【蛇風兵衛】\n「してます・・・」\n");
	endingText.push_back("風来坊の大男は、\n大会の強豪たちよりも小さく見えた。\n");
	endingText.push_back("【妹】\n「まったく・・・」\n「帰ってきてくれたんだから今回は許してあげる」\n");
	endingText.push_back("【蛇風兵衛】\n「おう！」\n");
	endingText.push_back("その笑顔は、\n優勝した時よりもずっと嬉しそうだった。\n");
	endingText.push_back("翌朝。\n賞金の大半を置いて、\n風兵衛はまた旅に出る。\n");
	endingText.push_back("【蛇風兵衛】\n「さて・・・」\n「次はどこへ行くかな」\n");
	endingText.push_back("風が吹く。\n男は笑う。\n行き先なんて決まっていない。\n");
	endingText.push_back("それでいい。\n");
	endingText.push_back("【蛇風兵衛】\n「自由ってのは最高だぜ」\n");
	endingText.push_back("夕日に向かって歩き出す風兵衛。\nその背中を見送りながら、\n妹は大きなため息をついた。\n");
	endingText.push_back("【妹】\n「・・・今度はちゃんと連絡しなさいよ」\n");
	endingText.push_back("END\n");
	endingText.push_back("KUCHINAWA FU-BEI\nTHE WANDERING DRAGON");
}

/******************************************************************************
* @fn MOMOTARI_MATSURI::MOMOTARI_MATSURI
* @brief 百足のコンストラクタ
* @return なし
* @detail
******************************************************************************/
MOMOTARI_MATSURI::MOMOTARI_MATSURI()
{
	// ★newの引数に CharactersID::Momotari_Maturi を直接指定
	specialmoves[Specials::Special_1] = new MOMOTARISpecial_1(CharactersID::Momotari_Maturi);
	specialmoves[Specials::Special_2] = new MOMOTARISpecial_2(CharactersID::Momotari_Maturi);
	specialmoves[Specials::Special_3] = new MOMOTARISpecial_3(CharactersID::Momotari_Maturi);
	specialmoves[Specials::Special_4] = new MOMOTARISpecial_4(CharactersID::Momotari_Maturi);

	graphs[CharacterGraphs::BigCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI.png");
	graphs[CharacterGraphs::SmallCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_InGame.png");
	graphs[CharacterGraphs::Icon] = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Icon.png");
	graphs[CharacterGraphs::NamePlate] = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_nameplate.png");
	graphs[CharacterGraphs::Explanation] = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_explanation.png");
	graphs[CharacterGraphs::Hp] = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_HP.png");
	graphs[CharacterGraphs::Special] = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_SpecialGraph.png");
	graphs[CharacterGraphs::Ending] = LoadGraph(ASSETS CHARACTERGRAPH"MOMOTARI_Ending.png");

	waitfightIconPos_x = 1450;
	waitfightIconPos_y = 300;

	maxhp = 200;
	hp = maxhp;
	defaultattack = 16;
	defaultdefense = 4;
	defaultstanpower = 6;
	defensearmor = 20;

	rivalID = CharactersID::Kutinawa_Hube;

	playermessage[0] = "小娘が説教するのもなンだけど・・・\n真面目に仕事した方がいいんじゃないかな？";
	playermessage[1] = "鎧袖一触！\n百足の拳に勝るものなし";
	playermessage[2] = "戦いは好きじゃないの\n退場できる、あなたがうらやましいわ";
	enemymessage = "勝負とは始まる前に決着が着いてるもの\n五体無事なうちに故郷に戻りなさい";

	endingText.push_back("大会終了後。\n百足家の屋敷には久しぶりの活気が戻っていた。\n");
	endingText.push_back("党首である父の病状も回復へ向かい、\n家臣たちは安堵の表情を浮かべている。\n");
	endingText.push_back("その中心にいたのは、\n大会を制した若き後継者――百足マツリだった。\n");
	endingText.push_back("【家臣】\n「お見事でした、マツリ様！」\n");
	endingText.push_back("【家臣】\n「これで百足家の威光も安泰です！」\n");
	endingText.push_back("祝福の声が飛び交う。\nだがマツリは浮かない顔をしていた。\n");
	endingText.push_back("【百足マツリ】\n「・・・そう」\n");
	endingText.push_back("ようやく終わった。\n");
	endingText.push_back("家のために。\n父のために。\n百足の名のために。\n");
	endingText.push_back("戦い続けてきた。\nそれなのに――\n");
	endingText.push_back("【百足マツリ】\n「なんでかな・・・」\n");
	endingText.push_back("その日の夜。\n屋敷の縁側で一人空を眺めていると、\n塀の向こうから聞き慣れた声がした。\n");
	endingText.push_back("【蛇風兵衛】\n「よう」\n");
	endingText.push_back("【百足マツリ】\n「うわっ！？」\n「な、なんでいるのよ！？」\n");
	endingText.push_back("【蛇風兵衛】\n「近く通ったからな」\n");
	endingText.push_back("【百足マツリ】\n「嘘つき」\n");
	endingText.push_back("風兵衛は笑う。\nマツリも少しだけ笑った。\n");
	endingText.push_back("【蛇風兵衛】\n「で？」\n「優勝した感想は？」\n");
	endingText.push_back("しばらく沈黙。\nそしてマツリはぽつりと呟く。\n");
	endingText.push_back("【百足マツリ】\n「・・・疲れた」\n");
	endingText.push_back("【蛇風兵衛】\n「だろうな」\n");
	endingText.push_back("【百足マツリ】\n「みんな勝手なのよ」\n");
	endingText.push_back("「党首になれとか」\n「百足を背負えとか」\n「立派になれとか」\n");
	endingText.push_back("【蛇風兵衛】\n「ふーん」\n");
	endingText.push_back("百足マツリ】\n「少しぐらい・・・」\n「普通の女の子になりたいって思ったらダメなのかな」\n");
	endingText.push_back("風兵衛は頭を掻いた。\n");
	endingText.push_back("【蛇風兵衛】\n「別にいいんじゃねえの？」\n");
	endingText.push_back("【百足マツリ】\n「え？」\n");
	endingText.push_back("【蛇風兵衛】\n「百足の党首になるのもオマエ」\n「普通の女になるのもオマエだろ」\n");
	endingText.push_back("マツリは目を丸くする。\nそんなことを言う人間は、\n今まで一人もいなかった。\n");
	endingText.push_back("【蛇風兵衛】\n「好きに生きろよ」\n");
	endingText.push_back("夜風が吹いた。\n");
	endingText.push_back("【百足マツリ】\n「・・・本当に」\n「バカなんだから」\n");
	endingText.push_back("そう言いながら、\nマツリは少しだけ笑った。\n大会で初めて見せる、\n");
	endingText.push_back("肩の力の抜けた笑顔だった。\nその後。\n百足家は新たな党首を迎えることになる。\n");
	endingText.push_back("だが歴代の誰とも違う。\n時には厳しく。\n時にはわがままに。\n");
	endingText.push_back("そして少しだけ自由に。\n");
	endingText.push_back("【百足マツリ】\n「私は私のやり方でやるわ」\n");
	endingText.push_back("月明かりの下。\n少女は未来へと歩き始めた。\n");
	endingText.push_back("END\n");
	endingText.push_back("MOMOTARI MATSURI\nTHE HEIR OF A THOUSAND BLOOMS");
}

/******************************************************************************
* @fn HALI::HALI
* @brief ハリのコンストラクタ
* @return なし
* @detail
******************************************************************************/
HALI::HALI()
{
	// ★newの引数に CharactersID::Hari を直接指定
	specialmoves[Specials::Special_1] = new HALISpecial_1(CharactersID::Hali);
	specialmoves[Specials::Special_2] = new HALISpecial_2(CharactersID::Hali);
	specialmoves[Specials::Special_3] = new HALISpecial_3(CharactersID::Hali);
	specialmoves[Specials::Special_4] = new HALISpecial_4(CharactersID::Hali);

	graphs[CharacterGraphs::BigCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"HALI.png");
	graphs[CharacterGraphs::SmallCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"HALI_InGame.png");
	graphs[CharacterGraphs::Icon] = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Icon.png");
	graphs[CharacterGraphs::NamePlate] = LoadGraph(ASSETS CHARACTERGRAPH"HALI_nameplate.png");
	graphs[CharacterGraphs::Explanation] = LoadGraph(ASSETS CHARACTERGRAPH"HALI_explanation.png");
	graphs[CharacterGraphs::Hp] = LoadGraph(ASSETS CHARACTERGRAPH"HALI_HP.png");
	graphs[CharacterGraphs::Special] = LoadGraph(ASSETS CHARACTERGRAPH"HALI_SpecialGraph.png");
	graphs[CharacterGraphs::Ending] = LoadGraph(ASSETS CHARACTERGRAPH"HALI_Ending.png");

	waitfightIconPos_x = 300;
	waitfightIconPos_y = 500;

	maxhp = 200;
	hp = maxhp;
	defaultattack = 16;
	defaultdefense = 3;
	defaultstanpower = 6;
	defensearmor = 20;

	rivalID = CharactersID::Gama;

	playermessage[0] = "水に住んで、ワニと敵対するな";
	playermessage[1] = "一滴一滴で、海は満ちる\n・・・ただ精進あるのみ";
	playermessage[2] = "蒔いた種のように刈り取る";
	enemymessage = "死ぬならば散るように、生きるならば枯れることなく";

	endingText.push_back("大会終了後。\n優勝者として表彰されることもなく、\nハリは会場を静かに後にした。\n");
	endingText.push_back("賞金も。\n名誉も。\n老人には不要だった。\n");
	endingText.push_back("数日後。\nインドの山中。\n誰も知らぬ小さな寺院。\n");
	endingText.push_back("その門の前に、一人の若者が立っていた。\n");
	endingText.push_back("【若者】\n「お願いです！」\n「弟子にしてください！」\n");
	endingText.push_back("ハリは掃除の手を止めることなく答える。\n");
	endingText.push_back("【ハリ】\n「帰れ」\n");
	endingText.push_back("【若者】\n「ですが！」\n");
	endingText.push_back("【ハリ】\n「帰れ」\n");
	endingText.push_back("若者は肩を落とす。\nしかし去ろうとしたその時――\n");
	endingText.push_back("【ハリ】\n「明日の朝までそこに立っておれ」\n「まだおるなら話くらいは聞こう」\n");
	endingText.push_back("若者の顔が明るくなる。\n");
	endingText.push_back("【若者】\n「はい！」\n");
	endingText.push_back("夜が更ける。\n山には静かな風が吹いていた。\n");
	endingText.push_back("ハリは空を見上げる。\n");
	endingText.push_back("【ハリ】\n「弟子など取るつもりはなかったのだがのう・・・」\n");
	endingText.push_back("小さく笑う。\n");
	endingText.push_back("追っ手も。\n権力争いも。\n復讐も。\n");
	endingText.push_back("今は遠い昔の話だった。\n");
	endingText.push_back("【ハリ】\n「一滴一滴で、海は満ちる」\n");
	endingText.push_back("「さて・・・」\n「もう一人くらい育ててみるかの」\n");
	endingText.push_back("夜明けの鐘が鳴る。\n新たな伝説が始まろうとしていた。\n");
	endingText.push_back("END\n");
	endingText.push_back("HALI\nMASTER OF A THOUSAND DEATHS");
}

/******************************************************************************
* @fn GAMA::GAMA
* @brief ガマのコンストラクタ
* @return なし
* @detail
******************************************************************************/
GAMA::GAMA()
{
	// ★newの引数に CharactersID::Gama を直接指定
	specialmoves[Specials::Special_1] = new GAMASpecial_1(CharactersID::Gama);
	specialmoves[Specials::Special_2] = new GAMASpecial_2(CharactersID::Gama);
	specialmoves[Specials::Special_3] = new GAMASpecial_3(CharactersID::Gama);
	specialmoves[Specials::Special_4] = new GAMASpecial_4(CharactersID::Gama);

	graphs[CharacterGraphs::BigCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"GAMA.png");
	graphs[CharacterGraphs::SmallCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_InGame.png");
	graphs[CharacterGraphs::Icon] = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Icon.png");
	graphs[CharacterGraphs::NamePlate] = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_nameplate.png");
	graphs[CharacterGraphs::Explanation] = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_explanation.png");
	graphs[CharacterGraphs::Hp] = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_HP.png");
	graphs[CharacterGraphs::Special] = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_SpecialGraph.png");
	graphs[CharacterGraphs::Ending] = LoadGraph(ASSETS CHARACTERGRAPH"GAMA_Ending.png");

	waitfightIconPos_x = 1125;
	waitfightIconPos_y = 500;

	maxhp = 200;
	hp = maxhp;
	defaultattack = 8;
	defaultdefense = 4;
	defaultstanpower = 7;
	defensearmor = 25;

	rivalID = CharactersID::Hali;

	playermessage[0] = "敗北を恥じる必要はありませんよ\nアタシが強すぎるだけなンですからね";
	playermessage[1] = "無様な姿ね\nアタシの前に立てたことを光栄に思いなさいな";
	playermessage[2] = "イージーミッション！\nステイツの前には誰でもひれ伏すことになるのよ";
	enemymessage = "犬は好きよ\n特にアナタみたいな負け犬はね";

	endingText.push_back("大会決勝。\n最後の対戦相手を退けたGAMAは、\n優勝トロフィーを片手に静かに微笑んだ。\n");
	endingText.push_back("【ＧＡＭＡ】\n「ようやく見つけました」\n「そして・・・終わりましたわね」\n");
	endingText.push_back("長年追い続けた男。\n左目を奪い、\n自らの誇りを踏みにじった男。\n");
	endingText.push_back("ハリはもういない。\n復讐は果たされた。\nだが、その顔に達成感はなかった。\n");
	endingText.push_back("【ＧＡＭＡ】\n「フフ・・・」\n「こんなものだったのかしら？」\n");
	endingText.push_back("会場を後にしようとしたその時。\nスタッフが一枚の書類を差し出した。\nそれは世界各地で開催される\n");
	endingText.push_back("新たな大会の開催通知だった。\n");
	endingText.push_back("【ＧＡＭＡ】\n「まあ・・・」\n「まだこんなにいるのね」\n「アタシを楽しませてくれそうな方々が」\n");
	endingText.push_back("GAMAは通知書を握り潰す。\nそして不敵に笑った。\n");
	endingText.push_back("【ＧＡＭＡ】\n「いいでしょう」\n「次は世界ですわ」\n「全員まとめて跪かせて差し上げます」\n");
	endingText.push_back("復讐は終わった。\n");
	endingText.push_back("しかし『不敗の格闘教官』の戦いは終わらない。\n");
	endingText.push_back("END\n");
	endingText.push_back("GAMA\nTHE UNDEFEATED INSTRUCTOR");
}

/******************************************************************************
* @fn DOMINICA::DOMINICA
* @brief ドミニカのコンストラクタ
* @return なし
* @detail
******************************************************************************/
DOMINICA::DOMINICA()
{
	// ★newの引数に CharactersID::Dominika を直接指定
	specialmoves[Specials::Special_1] = new DOMINICASpecial_1(CharactersID::Dominica);
	specialmoves[Specials::Special_2] = new DOMINICASpecial_2(CharactersID::Dominica);
	specialmoves[Specials::Special_3] = new DOMINICASpecial_3(CharactersID::Dominica);
	specialmoves[Specials::Special_4] = new DOMINICASpecial_4(CharactersID::Dominica);

	graphs[CharacterGraphs::BigCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA.png");
	graphs[CharacterGraphs::SmallCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_InGame.png");
	graphs[CharacterGraphs::Icon] = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Icon.png");
	graphs[CharacterGraphs::NamePlate] = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_nameplate.png");
	graphs[CharacterGraphs::Explanation] = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_explanation.png");
	graphs[CharacterGraphs::Hp] = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_HP.png");
	graphs[CharacterGraphs::Special] = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_SpecialGraph.png");
	graphs[CharacterGraphs::Ending] = LoadGraph(ASSETS CHARACTERGRAPH"DOMINICA_Ending.png");


	waitfightIconPos_x = 600;
	waitfightIconPos_y = 200;

	maxhp = 200;
	hp = maxhp;
	defaultattack = 20;
	defaultdefense = 4;
	defaultstanpower = 6;
	defensearmor = 20;

	rivalID = CharactersID::Maggot;

	playermessage[0] = "少しは骨があると思ったのに\nここまで弱いと興が削がれるってものね";
	playermessage[1] = "ハラショー！\n自分の技ながら惚れ惚れするわ";
	playermessage[2] = "痛かった？\n骨の折れるいい音がしたわ";
	enemymessage = "生命までは奪わないわ\n二度と戦いの舞台に立たない事ね";

	endingText.push_back("マーゴットを倒したドミニカは、\n会場の地下深くに隠されていた研究施設へと足を踏み入れた。\n");
	endingText.push_back("既に人の気配はない。\n残されているのは、\n大量の研究資料と実験データのみ。\n");
	endingText.push_back("【ドミニカ】\n「まったく・・・」\n「最後まで趣味の悪い子ね」\n");
	endingText.push_back("彼女は端末に保存されたデータを確認する。\n");
	endingText.push_back("生物兵器。\n人体改造。\n遺伝子実験。\n");
	endingText.push_back("どれも公になれば世界を揺るがしかねない代物だった。\n");
	endingText.push_back("【ドミニカ】\n「これだけあれば十分かしら」\n");
	endingText.push_back("通信機を起動する。\n");
	endingText.push_back("【司令部】\n『こちら司令部』\n『任務状況を報告せよ』\n");
	endingText.push_back("【ドミニカ】\n「目標は排除」\n「研究データの回収に成功した」\n");
	endingText.push_back("【司令部】\n『ご苦労』\n『直ちに帰還せよ』\n");
	endingText.push_back("短い沈黙。\nドミニカは手元のデータを見つめる。\n");
	endingText.push_back("その価値を誰よりも理解していた。\n一国の軍事バランスさえ変え得る危険な知識。\n");
	endingText.push_back("【司令部】\n『何か問題でも？』\n");
	endingText.push_back("【ドミニカ】\n「いいえ」\n「ただ思っただけよ」\n");
	endingText.push_back("彼女は小さく微笑んだ。\n");
	endingText.push_back("【ドミニカ】\n「世界は平和にならないものね」\n「このデータを手に入れても」\n「誰かがまた、同じ過ちを繰り返す」\n");
	endingText.push_back("そう言いながらも、\n彼女はデータを消去しなかった。\nそれが諜報員としての仕事だからだ。\n");
	endingText.push_back("【ドミニカ】\n「感傷は嫌いなの」\n「私は命令に従うだけ」\n");
	endingText.push_back("輸送ヘリのローター音が近づく。\nドミニカは背を向け、\n闇の中へと歩き出した。\n");
	endingText.push_back("祖国のために。\nそして次の任務のために。\n");
	endingText.push_back("END\n");
	endingText.push_back("DOMINICA\nTHE RED SHADOW");
}

/******************************************************************************
* @fn MAGGOT::MAGGOT
* @brief マーゴットのコンストラクタ
* @return なし
* @detail
******************************************************************************/
MAGGOT::MAGGOT()
{
	// ★newの引数に CharactersID::Maggot を直接指定
	specialmoves[Specials::Special_1] = new MAGGOTSpecial_1(CharactersID::Maggot);
	specialmoves[Specials::Special_2] = new MAGGOTSpecial_2(CharactersID::Maggot);
	specialmoves[Specials::Special_3] = new MAGGOTSpecial_3(CharactersID::Maggot);
	specialmoves[Specials::Special_4] = new MAGGOTSpecial_4(CharactersID::Maggot);

	graphs[CharacterGraphs::BigCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT.png");
	graphs[CharacterGraphs::SmallCharacter] = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_InGame.png");
	graphs[CharacterGraphs::Icon] = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Icon.png");
	graphs[CharacterGraphs::NamePlate] = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_nameplate.png");
	graphs[CharacterGraphs::Explanation] = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_explanation.png");
	graphs[CharacterGraphs::Hp] = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_HP.png");
	graphs[CharacterGraphs::Special] = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_SpecialGraph.png");
	graphs[CharacterGraphs::Ending] = LoadGraph(ASSETS CHARACTERGRAPH"MAGGOT_Ending.png");

	waitfightIconPos_x = 1000;
	waitfightIconPos_y = 100;

	maxhp = 200;
	hp = maxhp;
	defaultattack = 10;
	defaultdefense = 5;
	defaultstanpower = 10;
	defensearmor = 20;

	rivalID = CharactersID::Dominica;

	playermessage[0] = "なるほど\n戦士としては三流ですが、実験材料としては一流ですね";
	playermessage[1] = "たいしたことないですね\n私はただの研究者のつもりなのですが";
	playermessage[2] = "力が欲しいですか？\n丁度、面白い実験を思いついたところなんですよ";
	enemymessage = "それなりに実験の役には立ちました\nもう死んでもいいですよ";

	endingText.push_back("大会終了後。\n優勝者専用ラウンジ。\n");
	endingText.push_back("スポンサー企業や軍関係者、富豪たちが集まる中、\nマーゴットは一人、ノートに何かを書き込んでいた。\n");
	endingText.push_back("【マーゴット】\n「ふむ・・・」\n「予想通りですね」\n");
	endingText.push_back("ページには大量の数値が並んでいる。\n");
	endingText.push_back("対戦相手の身体能力。\n負傷率。毒への耐性。再生能力。\n大会中に収集した膨大なデータだった。\n");
	endingText.push_back("【マーゴット】\n「やはり人体だけでは限界がありますか」\n「ならば融合率を上げればいい」\n");
	endingText.push_back("その時、一人の男が近づいてくる。\n");
	endingText.push_back("【男】\n「Dr.マーゴット」\n「あなたの研究に興味がある」\n");
	endingText.push_back("【マーゴット】\n「ほう？」\n");
	endingText.push_back("【男】\n「資金ならいくらでも出そう」\n「研究施設も提供する」\n");
	endingText.push_back("マーゴットは眼鏡を押し上げる。\n");
	endingText.push_back("【マーゴット】\n「素晴らしい」\n「やっと話の分かる方が現れましたか」\n");
	endingText.push_back("男は契約書を差し出す。\n");
	endingText.push_back("マーゴットは内容も見ずに署名した。\n研究さえ続けられるなら、\n他に興味はなかった。\n");
	endingText.push_back("数ヵ月後――\nとある孤島。\n巨大な地下研究施設。\n");
	endingText.push_back("無数の培養槽が並ぶ部屋で、\nマーゴットは満足そうに微笑んでいた。\n");
	endingText.push_back("【マーゴット】\n「失敗作が千体」\n「成功作が三体」\n");
	endingText.push_back("培養槽の中で何かが蠢く。\n人のようで、人ではない。\n虫のようで、虫でもない。\n");
	endingText.push_back("【マーゴット】\n「素晴らしい・・・」\n「実に素晴らしい」\n");
	endingText.push_back("彼はガラス越しに手を添える。\n");
	endingText.push_back("【マーゴット】\n「さあ」\n「次の実験を始めましょうか」\n");
	endingText.push_back("培養槽の中の怪物が、\nゆっくりと目を開いた。\n");
	endingText.push_back("END\n");
	endingText.push_back("MAGGOT\nTHE MAD EVOLUTIONIST");
}