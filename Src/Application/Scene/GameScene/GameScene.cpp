#include "GameScene.h"
#include"../SceneManager.h"

#include "../../GameObject/Stage/Ground/Ground.h"
#include "../../GameObject/Charcter/Player/Player.h"
#include "../../GameObject/Camera/TPSCamera/TPSCamera.h"

void GameScene::Event()
{
	if (GetAsyncKeyState('T') & 0x8000)
	{
		SceneManager::Instance().SetNextScene
		(
			SceneManager::SceneType::Game
		);
	}
}

void GameScene::Init()
{
	// 地面の生成
	std::shared_ptr<Ground> ground;
	ground = std::make_shared<Ground>();
	m_objList.push_back(ground);

	// プレイヤーの生成
	std::shared_ptr<Player> player;
	player = std::make_shared<Player>();
	m_objList.push_back(player);

	// カメラの生成
	std::shared_ptr<TPSCamera> Tcamera;
	Tcamera = std::make_shared<TPSCamera>();
	Tcamera->Init();
	m_objList.push_back(Tcamera);



	// 参照
	Tcamera->SetTarget(player);
	player->SetCamera(Tcamera);

}