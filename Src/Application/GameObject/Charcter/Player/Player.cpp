#include "Player.h"
#include "../../Camera/TPSCamera/TPSCamera.h"

void Player::Init()
{
	m_pos = Math::Vector3(0, 0, 0);
	m_angle = 0;
	m_camera = std::weak_ptr<TPSCamera>();
}

void Player::Update()
{
	//カメラの回転行列を取得
	Math::Matrix camRotYMat;
	if (m_camera.expired() == false)
	{
		camRotYMat = m_camera.lock()->GetRotationYMatrix();
	}

	//方向ベクトル = 長さ1
	Math::Vector3 dir;
	bool moveFlg = false;

	if (GetAsyncKeyState('W') & 0x8000)
	{
		//前
		dir += Math::Vector3::TransformNormal({ 0,0,1 }, camRotYMat);
		moveFlg = true;
	}
	if (GetAsyncKeyState('A') & 0x8000)
	{
		//左
		dir += Math::Vector3::TransformNormal({ -1,0,0 }, camRotYMat);
		moveFlg = true;
	}
	if (GetAsyncKeyState('S') & 0x8000)
	{
		//後ろ
		dir += Math::Vector3::TransformNormal({ 0,0,-1 }, camRotYMat);
		moveFlg = true;
	}
	if (GetAsyncKeyState('D') & 0x8000)
	{
		//右
		dir += Math::Vector3::TransformNormal({ 1,0,0 }, camRotYMat);
		moveFlg = true;
	}

	if (moveFlg == true)
	{
		//長さを１にする
		//正規化
		dir.Normalize();

		m_pos += dir * 0.3f;
		//今のキャラが向いている方向
		//①キャラの回転行列
		Math::Matrix nowRotMat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));
		//②ベクトルを変形
		Math::Vector3 nowDir = Math::Vector3::TransformNormal(Math::Vector3(0, 0, 1), nowRotMat);
		//							トランスフォームノーマル : ベクトルを回転行列を使い変形させる

		//簡単にオブジェクトの向きを取得する方法	
		//nowDir = m_mWorld.Backward();

		//向きたい方法
		Math::Vector3 toDir = dir;

		//内積とは＝ベクトルA*ベクトルB*cos（なす角）
		//		　＝	1　　*	1　　　*cos（なす角）
		//		　＝cos（なす角）
		//※cosをacosで計算すると角度

		//内積を求める ベクトルＡ・ベクトルＢ
		float dot = nowDir.Dot(toDir);
		float angle = DirectX::XMConvertToDegrees(acos(dot));

		//少しでも回転する必要があったら
		if (angle >= 0.1f)
		{
			//回転角度の上限を設定
			if (angle > 5)
			{
				angle = 5;
			}

			//外積を求める : ２本のベクトルに対して垂直なベクトル
			Math::Vector3 cross = nowDir.Cross(toDir);

			if (cross.y >= 0)
			{
				//右回転
				m_angle += angle;
				if (m_angle > 360)
				{
					m_angle -= 360;
				}
			}
			else
			{
				//左回転
				m_angle -= angle;
				if (m_angle < -360)
				{
					m_angle += 360;
				}
			}
		}

		KdDebugGUI::Instance().AddLog("%f\n", m_angle);

		Math::Matrix transMat = Math::Matrix::CreateTranslation(m_pos);
		Math::Matrix rotateMat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));
		m_mWorld = rotateMat * transMat;
	}
}


void Player::DrawLit()
{}
