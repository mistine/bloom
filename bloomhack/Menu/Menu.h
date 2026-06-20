/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once

#include "../Core/SDK.h"
#include "../Core/platform_utils/singleton.h"
#include "GUI.h"

class Menu : public Singleton<Menu>
{
public:
	void GetTheme();
	void Kill();

	void Init();

	void PaintTraverse();
	void Click();
	void HandleInput(WPARAM vk);

	void Hide();

	void Show();

	void Toggle();
};