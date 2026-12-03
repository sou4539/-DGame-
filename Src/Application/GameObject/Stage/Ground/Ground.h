#pragma once

#include "../StageBase.h"

class Ground : public StageBase
{
public:
	Ground() { Init(); }
	~Ground() {}

	void Init() override;
	void Update() override;
	void PostUpdate() override;
	void DrawLit() override;

private:
	std::shared_ptr<KdModelData>			m_spModel = nullptr;

};