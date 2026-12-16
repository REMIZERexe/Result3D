#pragma once
#include "core/Application.h"

class ChiselApplication : public Application
{
  public:
	ChiselApplication()
		: Application("CHISEL")
	{
	}

	virtual void onStart() override;
	virtual void onUpdate(float dt) override;
};