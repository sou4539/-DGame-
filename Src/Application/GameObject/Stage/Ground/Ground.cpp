#include "Ground.h"

void Ground::Init()
{
	m_spModel = std::make_shared<KdModelData>();
	m_spModel->Load("Asset/Models/Stage/Ground/Ground.gltf");
	Math::Matrix scaleMat = Math::Matrix::CreateScale(100);
	m_mWorld = scaleMat;
}

void Ground::Update()
{}

void Ground::PostUpdate()
{}

void Ground::DrawLit()
{
	if (m_spModel)
	{
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spModel, m_mWorld);
	}
}
