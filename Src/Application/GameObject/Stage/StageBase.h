#pragma once

class StageBase : public KdGameObject
{
public:
	StageBase() { Init(); }
	~StageBase() override {}
	
	virtual void Update() override;
	void PostUpdate() override;
	void DrawLit() override;

protected:
	std::shared_ptr<KdSquarePolygon>			m_spPoly = nullptr;
	std::shared_ptr<KdModelWork>				m_spModel = nullptr;
	std::vector<std::weak_ptr<KdGameObject>>	m_wpHitObjects{};

	Math::Vector3 m_pos;
	Math::Vector3 m_dir;

private:
	void Init() override;
};