#pragma once

class IClientEntity;

class IMoveHelper
{
public:
	virtual	void _vpad() = 0;
	virtual void SetHost(IClientEntity* host) = 0;
	virtual	void _vpad1() = 0;
	virtual	void _vpad2() = 0;
	virtual void ProcessImpacts() = 0;
};
