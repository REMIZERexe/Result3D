#pragma once
#include "core/Application.h"

class SandboxApplication : public Application
{
  public:
	SandboxApplication()
		: Application("Demo")
	{
	}

	virtual void onStart() override;
	virtual void onUpdate(float dt) override;
};