#include "BW_Title.h"

/******************************************************************************
* @fn BW_Title::BW_Title
* @brief タイトルのコンストラクタ
* @return なし
* @detail タイトルロゴの画像を読み込んでサイズを取得する
******************************************************************************/
BW_Title::BW_Title()
{
	movieHandle = LoadGraph(ASSETS"OpeningMovie.mp4");

	// ロゴ画像の読み込み
	titlelogoHandle = LoadGraph(ASSETS"TitleLogo.png");
	// サイズ取得
	GetGraphSize(titlelogoHandle, &titlelogoWidth, &titlelogoHeight);

	titleButtons.push_back(new Button(TITLEBUTTONBOX_X + 10, TITLEBUTTONBOX_Y + 20, "スタート", Scene::SelectCharacter, SEs::TitleSelectSE));
	titleButtons.push_back(new Button(TITLEBUTTONBOX_X + 10, TITLEBUTTONBOX_Y + BUTTONHEIGHT + 40, "終了", Scene::End, SEs::TitleSelectSE));
	/*titleButtons[TitleButtons::TitleButton_Start] = new Button(TITLEBUTTONBOX_X + 10, TITLEBUTTONBOX_Y + 20, "スタート", Scene::SelectCharacter);
	titleButtons[TitleButtons::TitleButton_End] = new Button(TITLEBUTTONBOX_X + 10, TITLEBUTTONBOX_Y + BUTTONHEIGHT + 40, "終了", Scene::End);*/

	/*selectButtonNumber = 0;*/
	selectNumber = 0;
	titleButtons[selectNumber]->ChangeSelected(true);

	PlayMovieToGraph(movieHandle);
	moviePlaying = true;
}

/******************************************************************************
* @fn BW_Title::~BW_Title
* @brief タイトルのデストラクタ
* @return なし
* @detail タイトルロゴの画像を破棄する
******************************************************************************/
BW_Title::~BW_Title()
{
	DeleteGraph(titlelogoHandle);
	DeleteGraph(movieHandle);
}

/******************************************************************************
* @fn BW_Title::Update
* @brief タイトルの毎フレーム実行する処理
* @return なし
* @detail ボタンの選択とクリックを取得する
******************************************************************************/
Scene BW_Title::Update()
{
	if (moviePlaying)
	{
		if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
		{
			PauseMovieToGraph(movieHandle);
			moviePlaying = false;
			BGM_Play(BGMs::CharacterSelectBGM);
		}

		if (GetMovieStateToGraph(movieHandle) == 0)
		{
			moviePlaying = false;
			BGM_Play(BGMs::CharacterSelectBGM);
		}
	}
	else
	{
		return ButtonUpdate(titleButtons);
	}

	// 何もなければ現在のシーンを返す
	return NowScene;
}

/******************************************************************************
* @fn BW_Title::Draw
* @brief タイトルの描画処理
* @return なし
* @detail タイトルロゴ、ボタンの枠、ボタンを描画
******************************************************************************/
void BW_Title::Draw()
{
	if (moviePlaying)
	{
		DrawExtendGraph(0, 0, SCREENSIZE_X, SCREENSIZE_Y, movieHandle, FALSE);
	}
	else
	{
		// 画面真ん中上部にタイトルロゴを描画
		DrawGraph((SCREENSIZE_X / 2) - (titlelogoWidth / 2), 0, titlelogoHandle, TRUE);

		// ボタンが配置される枠線を描画
		DrawFlame(TITLEBUTTONBOX_X, TITLEBUTTONBOX_Y, TITLEBUTTONBOX_X + TITLEBUTTONBOX_WIDTH, TITLEBUTTONBOX_Y + TITLEBUTTONBOX_HEIGHT, 3.0f, GetColor(255, 255, 0));

		ButtonDraw(titleButtons);
	}
}