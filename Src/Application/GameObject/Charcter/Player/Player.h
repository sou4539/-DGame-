#pragma once

#include "../CharacterBase.h"

class TPSCamera;

class Player : public CharacterBase
{
public:
	Player() { Init(); }
	~Player() {}
	void Init()override;
	void Update()override;
	void DrawLit()override;

	void SetCamera(std::shared_ptr<TPSCamera>& _camera)
	{
		m_camera = _camera;
	}

private:

	std::shared_ptr<KdModelData>m_model;

	float m_angle = 0;

	Math::Vector3 m_pos;

	std::weak_ptr<TPSCamera> m_camera;
};