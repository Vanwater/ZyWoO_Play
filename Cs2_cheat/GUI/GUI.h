#pragma once
#include <Windows.h>
#include "../imgui_d11/imgui.h"
#include <unordered_map>
namespace Cheat {
	namespace Visuals {
		inline bool box = false;
		inline bool ColorChange = false;
		inline float BoxLineWidth = 0.4f;
		inline bool Bones = true;
		inline bool DrawDick = true;
		inline bool Sex = false;
		inline bool Distance = false;
		inline bool HealthNumber = false;
		inline bool Weapon = true;
		inline float DickThick = 5;
		inline float DickLong = 5;
		inline bool healthBar = true;
		inline int healthBarPosition = 0;
		inline float healthBarThickness = 3.5f;
		inline ImColor HealthColor = ImColor(0, 255, 0, 255);
		inline ImColor InfoColor = ImColor(0, 0, 0, 255);
	
	}
	namespace Aim {
		inline bool AutoShoot = false;
		inline float ShootingGate = 20.0f;
		inline float ShootingDelay = 10.0f;
	}
	namespace Features {
		inline bool emergency_stop_enabled = true;
		inline ImColor EspColor = ImColor(255, 0, 0, 255);
		inline ImColor DickColor = ImColor(209, 153, 115, 255);
		inline ImColor BoneColor = ImColor(255, 255, 255, 255);
		inline bool bhop = false;
		inline bool ThirdPerson = false;
		inline bool radar = false;
		inline float radarSize = 150.0f;
		inline float radarPosX = 0.0f;
		inline float radarPosY = 0.0f;
		inline float radarAlpha = 0.5f;
		inline float radarMaxDistance = 60.0f;
		 
	}
	namespace aimbot {
		inline bool enabled = false;
		inline bool master = false;
		inline bool fovCircleEnabled = true;
		inline float fov = 5.0f;
		inline float smooth = 2.0f;
		inline bool bone_head = false;
		inline bool bone_neck = false;
		inline bool bone_chest = false;
		inline bool bone_pelvis = false;
		inline bool bone_arms = false;
		inline bool bone_legs = false;
		inline bool bone_feet = false;
		inline ImColor fovCircleColor = ImColor(255, 255, 255, 255);
		inline int aimbot_hotkey = 0x02; 
		inline bool aimbot_hold_mode = true;
		inline int selectedWeapon = 0;
		inline std::unordered_map<uint16_t, std::tuple<float, float, float, float>> weapon_settings; 
		inline float minDamage = 50.0f;
		inline float minDamageOverride = 1.0f;
		inline bool minDamage_enabled = false;
		inline int minDamage_hotkey = 0x56; 
		inline bool minDamage_hold_mode = true;
	}
	namespace rcs {
		inline bool enabled = false;
		inline bool master = false;
		inline float vertical = 20.0f;
		inline float horizontal = 20.0f;
		inline float rcs_smooth = 20.0f;
		inline std::unordered_map<uint16_t, std::tuple<float, float, float>> weapon_rcs;
	}
}

void Draw_Menu();