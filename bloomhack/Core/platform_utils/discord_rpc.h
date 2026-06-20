#pragma once
#include "../../discord_rpc/include/discord_rpc.h"
#include "../../discord_rpc/include/discord_register.h"
#include "../globals.h"

//inline void discord_update_io()
//{
//	Discord_UpdateConnection();
//	Discord_RunCallbacks();
//}

inline void on_discord_user_ready(const DiscordUser* user)
{
#ifndef STEALTH

#endif
}

inline void on_discord_disconnected(int err_code, const char* msg)
{
#ifndef STEALTH

#endif
}

inline void on_discord_error(int err_code, const char* msg)
{
#ifndef STEALTH

#endif
}

inline void on_discord_spectate_request(const char* secret)
{
#ifndef STEALTH

#endif
}

inline void on_discord_join_game(const char* secret)
{
#ifndef STEALTH

#endif
}

inline void on_discord_join_request(const DiscordUser* user)
{
#ifndef STEALTH

#endif
}

class discord_rpc_impl
{
public:
	discord_rpc_impl()
	{
		init();
	}
	discord_rpc_impl(std::string _appid)
		: rpc_app_id(_appid)
	{
		init();
	}
	~discord_rpc_impl()
	{
		Discord_Shutdown();
	}

	void init()
	{
		DiscordEventHandlers handlers;
		memset(&handlers, 0, sizeof(DiscordEventHandlers));
		//handlers.ready        = on_discord_user_ready;
		//handlers.disconnected = on_discord_disconnected;
		//handlers.errored      = on_discord_error;
		//handlers.joinGame     = on_discord_join_game;
		//handlers.joinRequest  = on_discord_join_request;
		//handlers.spectateGame = on_discord_spectate_request;
		Discord_Initialize(this->rpc_app_id.c_str(), &handlers, 1, 0, 0);
	}

	void update_presence()
	{
		if (active)
		{
			DiscordRichPresence presence;
			memset(&presence, 0, sizeof(DiscordRichPresence));
			presence.details        = this->details.c_str();
			presence.state          = this->state.c_str();
			presence.startTimestamp = this->starting_time;
			presence.smallImageKey  = this->small_image_key.c_str();
			presence.smallImageText = this->small_image_text.c_str();
			presence.largeImageKey  = this->large_image_key.c_str();
			presence.largeImageText = this->large_image_text.c_str();
			presence.instance       = 0;
			Discord_UpdatePresence(&presence);
		}
		else
		{
			Discord_ClearPresence();
		}
	}

	void set_active_state(bool is_active)       { this->active = is_active; }
	void set_starting_time(uint64_t time)       { this->starting_time = time; }
	void set_details(std::string details)       { this->details = details; }
	void set_state(std::string state)           { this->state = state; }
	void set_small_image_key(std::string key)   { this->small_image_key = key; }
	void set_small_image_text(std::string text) { this->small_image_text = text; }
	void set_large_image_key(std::string key)   { this->small_image_text = key; }
	void set_large_image_text(std::string text) { this->small_image_text = text; }

	// Handlers for game-related stuff, we won't be using these
	void on_disconnected(int error_code, const char* message)
	{}

	void on_ready(const DiscordUser* user)
	{}

	void on_error(int error_code, const char* message)
	{}

	void on_join_game(const char* secret)
	{}

	void on_join_request(const DiscordUser* user)
	{}

	void on_specate_request(const char* secret)
	{}

private:
	bool active = true;
	uint64_t starting_time = 0;
	std::string 
		rpc_app_id         = "529310001173626891"/*"527125692060532736"*/,
		state              = "Playing shit",
		details            = "doing stuff",
		small_image_key    = "",
		small_image_text   = "",
		large_image_key    = "icon",
		large_image_text   = "";
};