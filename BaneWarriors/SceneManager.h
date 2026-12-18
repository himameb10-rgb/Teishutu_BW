#pragma once
#include "Publics.h"
#include "Sound.h"

class SceneManager
{
public:
	// SceneManagerの実体がつくられたときに呼ばれる
	SceneManager();
	// SceneManagerの実体が破棄されたときに呼ばれる
	~SceneManager();

	void Init();
	// 現在のシーンの処理、描画をwinMainに伝える
	bool Run();
	// 現在シーンの取得
	Scene GetNowScene();

private:
	Scene currentID;	// 現在のenum class Sceneの状態を保存
	SceneBase* currentScene;	// シーンの実体を格納する変数

	// シーンの切り替え処理
	void ChangeScene(Scene next);
};

// シーンマネージャーオブジェクトの宣言
extern SceneManager sceneManager;