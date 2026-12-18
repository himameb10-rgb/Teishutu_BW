#include "SceneManager.h"
#include "BW_Title.h"
#include "BW_CharacterSelect.h"
#include "BW_WaitFight.h"
#include "BW_Fight.h"
#include "BW_Result.h"
#include "BW_RivalTalk.h"
#include "BW_Ending.h"
#include "BW_Credits.h"

SceneManager sceneManager;

/******************************************************************************
* @fn SceneManager::SceneManager
* @brief SceneManagerの実体がつくられたときに呼ばれる
* @return なし
* @detail ゲーム開始時、SceneManagerの実体が作られたタイミングで Scene を Start にする
******************************************************************************/
SceneManager::SceneManager()
{
	currentID = Scene::Title;
	currentScene = nullptr;	// コンパイルエラー起こさないための nullptr
}

/******************************************************************************
* @fn SceneManager::~SceneManager
* @brief SceneManagerの実体が破棄されたときに呼ばれる
* @return なし
* @detail ゲーム終了時、SceneManagerの実体が破棄されるタイミングで確保していたメモリを開放する
******************************************************************************/
SceneManager::~SceneManager()
{
	delete currentScene;	// メモリ開放
	currentScene = nullptr;
}


void SceneManager::Init()
{
	ChangeScene(Scene::Title);
}

/******************************************************************************
* @fn SceneManager::Run
* @brief 現在のシーンの処理、描画をwinMainに伝える
* @return true or false  (trueの場合ゲームの実行が終了する)
* @detail 現在シーンの処理、描画とシーンの切り替えがまとめられてる。winMainのループ内にはこれだけ書いとけばすべての処理が実行される
******************************************************************************/
bool SceneManager::Run()
{
	// 現在シーンを取得する
	NowScene = GetNowScene();

	// マウスからの入力を取得
	KeyInput_Update();

	Scene next;

	// 1. Updateを呼んで戻り値を受け取る
	next = currentScene->Update();

	if (next == Scene::End) return false;
	// 2. シーンが変わっていたら切り替える
	if (next != currentID) ChangeScene(next);

	// 3. Drawを呼ぶ
	currentScene->Draw();

	return true;
}

/******************************************************************************
* @fn SceneManager::ChangeScene
* @brief シーンの切り替え処理
* @return なし
* @detail シーンの切り替えに必要な、メモリの開放、取得を行う
******************************************************************************/
void SceneManager::ChangeScene(Scene next)
{
	// 1. 古いシーンを解放する
	delete currentScene;
	character[playercharacterID]->DeletePuzzle();
	character[opponents[stageCount]]->DeletePuzzle();
	// 2. currentIDを更新する
	currentID = next;
	NowScene = GetNowScene();
	// 3. nextに応じて新しいシーンをnewで生成する（後で）
	switch (next)
	{
	case Scene::Title:
		BGM_Stop();
		currentScene = new BW_Title();
		break;
	case Scene::SelectCharacter:
		if (!CheckSoundMem(BGMs::CharacterSelectBGM))
		{
			BGM_Stop();
			BGM_Play(BGMs::CharacterSelectBGM);
		}
		stageCount = 0;
		currentScene = new BW_CharacerSelect();
		break;
	case Scene::WaitFight:
		BGM_Stop();
		BGM_Play(BGMs::WaitFightBGM);
		currentScene = new BW_WaitFight();
		break;
	case Scene::RivalTalk:
		currentScene = new BW_RivalTalk();
		break;
	case Scene::Fight:
		BGM_Stop();
		BGM_Play(BGMs::FightBGM);
		character[playercharacterID]->Reset(PLAYER);
		character[opponents[stageCount]]->Reset(ENEMY);
		character[playercharacterID]->CreatePuzzle();
		character[opponents[stageCount]]->CreatePuzzle();
		currentScene = new BW_Fight();
		break;
	case Scene::Result:
		currentScene = new BW_Result();
		break;
	case Scene::Ending:
		currentScene = new BW_Ending();
		break;
	case Scene::Credits:
		BGM_Stop();
		BGM_Play(BGMs::CreditsBGM);
		currentScene = new BW_Credits();
		break;
	case Scene::End:
		break;
	}
}

/******************************************************************************
* @fn SceneManager::GetNowScene
* @brief 現在シーンの取得
* @return 現在シーン
* @detail
******************************************************************************/
Scene SceneManager::GetNowScene()
{
	return currentID;
}