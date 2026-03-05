#pragma execution_character_set("utf-8")
#include <cstdint>
#include "../cs2_dumper/offsets.hpp"
#include "../cs2_dumper/client_dll.hpp"
#include "../utils/Vector.h"
#include "Windows.h"
#include <optional>
#include <cmath>
#include "../imgui_d11/imgui.h"
#include "../GUI/GUI.h"
#include <vector>
#include "Esp.h"
#include <chrono>
const float INFO_FONT_SIZE = 16.0f;
static uintptr_t C4Player;
int color = 0;
float times = 2.0f;
uintptr_t GetBaseEntity(int index,uintptr_t client) {
	auto ListBase = *reinterpret_cast<uintptr_t*>(client + cs2_dumper::offsets::client_dll::dwEntityList);
	if (ListBase == 0) {
		return 0;
	}
	auto entity = *reinterpret_cast<uintptr_t*>(ListBase + 0x8 * (index >> 9) +16);
	if(entity == 0) {
		return 0;
	}
	return *reinterpret_cast<uintptr_t*>(entity + 0x70 * (index & 0x1FF));
} 
uintptr_t GetBaseEntityFromHandle(uintptr_t handle,uintptr_t client) {
	auto ListBase = *reinterpret_cast<uintptr_t*>(client + cs2_dumper::offsets::client_dll::dwEntityList);
	if (ListBase == 0) {
		return 0;
	}
	const int nIndex = handle & 0x7FFF;
	auto entity = *reinterpret_cast<uintptr_t*>(ListBase + 8 * (nIndex >> 9) +16);
	if(entity == 0) {
		return 0;
	}
	return *reinterpret_cast<uintptr_t*>(entity + 0x70 * (nIndex & 0x1FF));
}
std::optional<Vector3>GetEyePos(uintptr_t addr) noexcept {
	auto* Origin = reinterpret_cast<Vector3*>(addr + cs2_dumper::schemas::client_dll::C_BasePlayerPawn::m_vOldOrigin);
	auto* ViewOffest = reinterpret_cast<Vector3*>(addr + cs2_dumper::schemas::client_dll::C_BaseModelEntity::m_vecViewOffset);
	Vector3 LocalEye = *Origin + *ViewOffest;
	if (!std::isfinite(LocalEye.x) || !std::isfinite(LocalEye.y) || !std::isfinite(LocalEye.z)) {
		return std::nullopt;
	}
	if (LocalEye.Length() < 0.1f) {
		return std::nullopt;
	}
	return LocalEye;
}
bool WorldToScreen(Vector3 pWorldPos, Vector3& pScreenPos, float* pMatrixPtr, const FLOAT pWinWidth, const FLOAT pWinHeight)
{
	float matrix2[4][4];
	memcpy(matrix2, pMatrixPtr, 16 * sizeof(float));

	const float mX{ pWinWidth / 2 };
	const float mY{ pWinHeight / 2 };

	const float w{
		matrix2[3][0] * pWorldPos.x +
		matrix2[3][1] * pWorldPos.y +
		matrix2[3][2] * pWorldPos.z +
		matrix2[3][3]
	};

	if (w < 0.65f) return false;

	const float x{
		matrix2[0][0] * pWorldPos.x +
		matrix2[0][1] * pWorldPos.y +
		matrix2[0][2] * pWorldPos.z +
		matrix2[0][3]
	};

	const float y{
		matrix2[1][0] * pWorldPos.x +
		matrix2[1][1] * pWorldPos.y +
		matrix2[1][2] * pWorldPos.z +
		matrix2[1][3]
	};

	pScreenPos.x = (mX + mX * x / w);
	pScreenPos.y = (mY - mY * y / w);
	pScreenPos.z = 0;

	return true;
}
void AimBot::DrawFOVCircle(float fov, ImColor color) {
	float screen_width = ImGui::GetIO().DisplaySize.x;
	float screen_height = ImGui::GetIO().DisplaySize.y;
	ImVec2 center(screen_width / 2, screen_height / 2);
	float fov_rad = fov * M_PI / 180.0f;
	float radius = tanf(fov_rad / 2.0f) / tanf(90.0f * M_PI / 360.0f) * screen_width / 2.0f;
	ImGui::GetBackgroundDrawList()->AddCircle(
		center, radius, color, 64, 1.5f);
}
Vector3 BonePos(uintptr_t addr, int32_t index) {
	if (!addr) return Vector3();
	uintptr_t gameSceneNode = *reinterpret_cast<uintptr_t*>(addr + cs2_dumper::schemas::client_dll::C_BaseEntity::m_pGameSceneNode);
	if (!gameSceneNode) return Vector3();
	uintptr_t boneArray = *reinterpret_cast<uintptr_t*>(gameSceneNode + cs2_dumper::schemas::client_dll::CSkeletonInstance::m_modelState + 0x80);
	if (!boneArray) return Vector3();
	Vector3 bone = *reinterpret_cast<Vector3*>(boneArray + 32 * index);
	if (!std::isfinite(bone.x) || !std::isfinite(bone.y) || !std::isfinite(bone.z)) return Vector3();
	return bone;
}
void DrawLine(std::vector<Vector3> list, ImColor Color, float* Matrix, float thickness) {
	Vector3 drawpos;
	std::vector<Vector3> Drawlist{};
	for (int i = 0; i < list.size(); ++i) {
		if (!WorldToScreen(list[i], drawpos, Matrix, ImGui::GetIO().DisplaySize.x, ImGui::GetIO().DisplaySize.y))
			continue;
		Drawlist.push_back(drawpos);
	}
	for (int i = 1; i < Drawlist.size(); ++i) {
		ImGui::GetBackgroundDrawList()->AddLine(ImVec2(Drawlist[i].x, Drawlist[i].y), ImVec2(Drawlist[i - 1].x, Drawlist[i - 1].y), Color, thickness);
	}
}
void Bone_Test(uintptr_t pawn, ImColor BoneColor, float* Matrix) {
	if (!pawn || !Matrix) return;
	BoneDrawList.clear();
	BoneDrawList.push_back(BonePos(pawn, 1));
	BoneDrawList.push_back(BonePos(pawn, 2));
	DrawLine(BoneDrawList, BoneColor, Matrix, Cheat::Visuals::BoxLineWidth * 5);
}
void Bone_Start(uintptr_t pawn, ImColor BoneColor, float* Matrix) {
	if (!pawn || !Matrix) return;
	//Head
	BoneDrawList.clear();
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::head));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::neck_0));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::spine_2));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::pelvis));
	if (BoneDrawList[0].Length() > 0.1f && BoneDrawList[1].Length() > 0.1f)
		DrawLine(BoneDrawList, BoneColor, Matrix, Cheat::Visuals::BoxLineWidth * 5);

	//Left arm
	BoneDrawList.clear();
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::neck_0));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::arm_upper_L));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::arm_lower_L));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::hand_L));
	if (BoneDrawList[0].Length() > 0.1f && BoneDrawList[1].Length() > 0.1f)
		DrawLine(BoneDrawList, BoneColor, Matrix, Cheat::Visuals::BoxLineWidth * 5);

	//Right arm
	BoneDrawList.clear();
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::neck_0));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::arm_upper_R));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::arm_lower_R));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::hand_R));
	if (BoneDrawList[0].Length() > 0.1f && BoneDrawList[1].Length() > 0.1f)
		DrawLine(BoneDrawList, BoneColor, Matrix, Cheat::Visuals::BoxLineWidth * 5);

	//Left leg
	BoneDrawList.clear();
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::pelvis));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::leg_upper_L));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::leg_lower_L));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::ankle_L));
	
	if (BoneDrawList[0].Length() > 0.1f && BoneDrawList[1].Length() > 0.1f)
		DrawLine(BoneDrawList, BoneColor, Matrix, Cheat::Visuals::BoxLineWidth * 5);

	//Right leg
	BoneDrawList.clear();
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::pelvis));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::leg_upper_R));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::leg_lower_R));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::ankle_R));
	if (BoneDrawList[0].Length() > 0.1f && BoneDrawList[1].Length() > 0.1f)
		DrawLine(BoneDrawList, BoneColor, Matrix, Cheat::Visuals::BoxLineWidth * 5);

	BoneDrawList.clear();
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::head));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::eyeball_L));
	//if (BoneDrawList[0].Length() > 0.1f && BoneDrawList[1].Length() > 0.1f)
		//DrawLine(BoneDrawList, BoneColor, Matrix, Cheat::Visuals::BoxLineWidth * 5);

	BoneDrawList.clear();
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::head));
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::eyeball_R));
	//if (BoneDrawList[0].Length() > 0.1f && BoneDrawList[1].Length() > 0.1f)
		//DrawLine(BoneDrawList, BoneColor, Matrix, Cheat::Visuals::BoxLineWidth * 5);

}
void Draw_Dick(uintptr_t pawn, ImColor BoneColor, float* Matrix) {
	if (!pawn || !Matrix) return;
	Vector3 Rotation = ((BonePos(pawn, Bone_Base::BoneIndex::eyeball_L) + BonePos(pawn, Bone_Base::BoneIndex::eyeball_R)) * 0.5f) - BonePos(pawn, Bone_Base::BoneIndex::head);
	Vector3 Dick = BonePos(pawn, Bone_Base::BoneIndex::pelvis) + Rotation * Cheat::Visuals::DickLong;
	BoneDrawList.clear();
	BoneDrawList.push_back(BonePos(pawn, Bone_Base::BoneIndex::pelvis));
	BoneDrawList.push_back(Dick);
	if (BoneDrawList[0].Length() > 0.1f && BoneDrawList[1].Length() > 0.1f)
		DrawLine(BoneDrawList, BoneColor, Matrix, Cheat::Visuals::BoxLineWidth * Cheat::Visuals::DickThick);
}
void DrawRadar(uintptr_t localpawn, uintptr_t client, const Vector3& local_eye_pos) {
	if (!Cheat::Features::radar) return;

	ImGui::SetNextWindowPos(ImVec2(Cheat::Features::radarPosX, Cheat::Features::radarPosY));
	ImGui::SetNextWindowSize(ImVec2(Cheat::Features::radarSize, Cheat::Features::radarSize));
	ImGui::SetNextWindowBgAlpha(Cheat::Features::radarAlpha);

	ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoInputs;
	ImGui::Begin("Radar", nullptr, window_flags);

	ImDrawList* draw_list = ImGui::GetWindowDrawList();
	ImVec2 radar_center = ImGui::GetWindowPos();
	radar_center.x += Cheat::Features::radarSize / 2.0f;
	radar_center.y += Cheat::Features::radarSize / 2.0f;

	draw_list->AddRectFilled(
		ImGui::GetWindowPos(),
		ImVec2(ImGui::GetWindowPos().x + Cheat::Features::radarSize, ImGui::GetWindowPos().y + Cheat::Features::radarSize),
		ImColor(0, 0, 0, static_cast<int>(Cheat::Features::radarAlpha * 255))
	);

	draw_list->AddRect(
		ImGui::GetWindowPos(),
		ImVec2(ImGui::GetWindowPos().x + Cheat::Features::radarSize, ImGui::GetWindowPos().y + Cheat::Features::radarSize),
		ImColor(255, 255, 255, 255),
		0.0f,
		0,
		1.0f
	);

	draw_list->AddCircleFilled(radar_center, 5.0f, ImColor(0, 0, 255, 255), 12);

	Vector3 view_angles = *reinterpret_cast<Vector3*>(localpawn + cs2_dumper::schemas::client_dll::C_CSPlayerPawn::m_angEyeAngles);
	float local_yaw = view_angles.y * (M_PI / 180.0f); 

	auto local_team = *reinterpret_cast<int*>(localpawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
	if (!local_team) {
		ImGui::End();
		return;
	}

	for (int i = 0; i < 64; i++) {
		auto player_co = GetBaseEntity(i, client);
		if (!player_co) continue;

		auto player_hpawn = *reinterpret_cast<uint32_t*>(player_co + cs2_dumper::schemas::client_dll::CBasePlayerController::m_hPawn);
		if (player_hpawn == 0xFFFFFFFF) continue;

		auto player_pawn = GetBaseEntityFromHandle(player_hpawn, client);
		if (!player_pawn || player_pawn == localpawn) continue;

		auto player_health = *reinterpret_cast<int*>(player_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
		if (player_health <= 0) continue;

		auto player_team = *reinterpret_cast<int*>(player_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
		if ( player_team == local_team) continue;

		auto player_pos = *reinterpret_cast<Vector3*>(player_pawn + cs2_dumper::schemas::client_dll::C_BasePlayerPawn::m_vOldOrigin);
		if (!std::isfinite(player_pos.x) || !std::isfinite(player_pos.y) || !std::isfinite(player_pos.z)) continue;

		Vector3 delta = player_pos - local_eye_pos;
		float distance = delta.Length2D() / 100.0f; 
		if (distance > Cheat::Features::radarMaxDistance) continue;

		float abs_angle = atan2f(delta.y, delta.x); 
		float relative_angle = abs_angle - local_yaw; 

		while (relative_angle > M_PI) relative_angle -= 2.0f * M_PI;
		while (relative_angle < -M_PI) relative_angle += 2.0f * M_PI;

		float radar_distance = (distance / Cheat::Features::radarMaxDistance) * (Cheat::Features::radarSize / 2.0f - 10.0f);

		float radar_x = radar_center.x + radar_distance * sinf(relative_angle);
		float radar_y = radar_center.y - radar_distance * cosf(relative_angle);

		ImColor dot_color = (player_team == local_team) ? ImColor(0, 255, 0, 255) : ImColor(255, 0, 0, 255);

		draw_list->AddCircleFilled(ImVec2(radar_x, radar_y), 4.0f, dot_color, 12);
	}

	ImGui::End();
}
void DrawHealthBar(float x, float y, float width, float height, int health, ImColor color) {
	const float max_health = 100.0f;
	float health_ratio = std::clamp(static_cast<float>(health) / max_health, 0.0f, 1.0f);

	if (true) { 
		const float bar_width = Cheat::Visuals::healthBarThickness;
		float bar_height = height * health_ratio;
		float bar_x = x - bar_width; 
		float bar_y = y;

		
		ImGui::GetBackgroundDrawList()->AddRectFilled(
			ImVec2(bar_x - 1.0f, bar_y - 1.0f),
			ImVec2(bar_x + bar_width + 1.0f, bar_y + height + 1.0f),
			ImColor(0, 0, 0, 255)
		);

		
		ImGui::GetBackgroundDrawList()->AddRectFilled(
			ImVec2(bar_x, bar_y),
			ImVec2(bar_x + bar_width, bar_y + height),
			ImColor(0, 0, 0, 200)
		);

		ImGui::GetBackgroundDrawList()->AddRectFilled(
			ImVec2(bar_x, bar_y + height - bar_height),
			ImVec2(bar_x + bar_width, bar_y + height),
			color
		);
	}
	else { 
		const float bar_height = Cheat::Visuals::healthBarThickness;
		float bar_width = width * health_ratio; 
		float bar_x = x;
		float bar_y = y + height; 

		ImGui::GetBackgroundDrawList()->AddRectFilled(
			ImVec2(bar_x - 1.0f, bar_y - 1.0f),
			ImVec2(bar_x + width + 1.0f, bar_y + bar_height + 1.0f),
			ImColor(0, 0, 0, 255)
		);

		ImGui::GetBackgroundDrawList()->AddRectFilled(
			ImVec2(bar_x, bar_y),
			ImVec2(bar_x + width, bar_y + bar_height),
			ImColor(0, 0, 0, 200)
		);

		ImGui::GetBackgroundDrawList()->AddRectFilled(
			ImVec2(bar_x, bar_y),
			ImVec2(bar_x + bar_width, bar_y + bar_height),
			color
		);
	}
}
void DrawPlayerInfo(float x, float y, float width, float height, int health, float distance, const std::string& weapon_name) {
	ImFont* font = ImGui::GetFont();
	float current_y = y ; 
	current_y += 2.0f;

	if (Cheat::Visuals::HealthNumber) {
		std::string health_text =  std::to_string(health) + "HP";
		ImVec2 textSize = font->CalcTextSizeA(INFO_FONT_SIZE, FLT_MAX, 0.0f, health_text.c_str());
		float text_x = x + (width - textSize.x) / 2.0f;
		ImGui::GetBackgroundDrawList()->AddText(font, INFO_FONT_SIZE, ImVec2(text_x, current_y), Cheat::Visuals::InfoColor , health_text.c_str());
		current_y += textSize.y - 2.0f;
	}

	if (Cheat::Visuals::Distance) {
		std::string distance_text =  std::to_string(static_cast<int>(distance)) + "m";
		ImVec2 textSize = font->CalcTextSizeA(INFO_FONT_SIZE, FLT_MAX, 0.0f, distance_text.c_str());
		float text_x = x + (width - textSize.x) / 2.0f;
		ImGui::GetBackgroundDrawList()->AddText(font, INFO_FONT_SIZE, ImVec2(text_x, current_y), Cheat::Visuals::InfoColor, distance_text.c_str());
		current_y += textSize.y - 2.0f;
	}

	if (Cheat::Visuals::Weapon && !weapon_name.empty()) {
		std::string weapon_text = weapon_name;
		ImVec2 textSize = font->CalcTextSizeA(INFO_FONT_SIZE, FLT_MAX, 0.0f, weapon_text.c_str());
		float text_x = x + (width - textSize.x) / 2.0f;
		ImGui::GetBackgroundDrawList()->AddText(font, INFO_FONT_SIZE, ImVec2(text_x, current_y), Cheat::Visuals::InfoColor, weapon_text.c_str());
	}
}
void Draw_Esp() {
	if (Cheat::Visuals::ColorChange) {
		color++;
		color %= 256;
		if (color < 45) {
			color = 45;
		}
		else if (color > 200) {
			color = 45;
		}
	}
	if (Cheat::Visuals::Sex) {
		times += 0.5f;
		if (times >= 12.0f)
			times = 2.0f;
		Cheat::Visuals::DickLong = times;
	}
	const auto client = reinterpret_cast<uintptr_t>(GetModuleHandle(L"client.dll"));
	auto local_CONTROLLER = *reinterpret_cast<uintptr_t*>(client + cs2_dumper::offsets::client_dll::dwLocalPlayerController);
	if (!local_CONTROLLER) {
		return;
	}
	auto local_hpawn = *reinterpret_cast<uint32_t*>(local_CONTROLLER + cs2_dumper::schemas::client_dll::CBasePlayerController::m_hPawn);
	if (local_hpawn == 0xFFFFFFFF) {
		return;
	}
	auto local_pawn = GetBaseEntityFromHandle(local_hpawn, client);
	if (!local_pawn) {
		return;
	}
	auto LocalTeam = *reinterpret_cast<int*>(local_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
	auto Matrix = reinterpret_cast<float*>(client + cs2_dumper::offsets::client_dll::dwViewMatrix);

	uintptr_t viewAnglesPtr = client + cs2_dumper::offsets::client_dll::dwViewAngles;
	if (!viewAnglesPtr) return;

	Vector3 originalAngles = *reinterpret_cast<Vector3*>(viewAnglesPtr);
	Vector3 finalAngles = originalAngles;

	auto local_eye_pos = GetEyePos(local_pawn);
	if (!local_eye_pos.has_value()) return;

	if (Cheat::aimbot::enabled && Cheat::aimbot::fovCircleEnabled && Cheat::aimbot::fov > 0.01f) {
		AimBot::DrawFOVCircle(Cheat::aimbot::fov, Cheat::aimbot::fovCircleColor);
	}
	

	if (Cheat::aimbot::enabled ) {
		if (GetAsyncKeyState(VK_XBUTTON2) & 0x8000)
		{	
			AimBot::RunAimbot(local_pawn, client, local_eye_pos.value(), Matrix, finalAngles);
		}
	}
	if (Cheat::rcs::enabled) {
		RunRCS(local_pawn, client, finalAngles);
	}
	if(Cheat::rcs::enabled || Cheat::aimbot::enabled) {
		*reinterpret_cast<Vector3*>(viewAnglesPtr) = finalAngles;
		*reinterpret_cast<Vector3*>(local_pawn + cs2_dumper::schemas::client_dll::C_CSPlayerPawn::m_angEyeAngles) = finalAngles;
	}
	
	if (Cheat::Features::radar) {
		DrawRadar(local_pawn, client, local_eye_pos.value());
	}
	for (int i = 0; i < 64; i++) {
		auto player = GetBaseEntity(i, client);
		if (!player) {
			continue;
		}
		auto player_hpawn = *reinterpret_cast<uint32_t*>(player + cs2_dumper::schemas::client_dll::CBasePlayerController::m_hPawn);
		if (player_hpawn == 0xFFFFFFFF) {
			continue;
		}
		auto player_pawn = GetBaseEntityFromHandle(player_hpawn, client);
		if (!player_pawn) {
			continue;
		}
		auto playerTeam = *reinterpret_cast<int*>(player_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
		if (playerTeam == LocalTeam) {
			continue;
		}
		auto player_health = *reinterpret_cast<int*>(player_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
		if (player_health <= 0) {
			continue;
		}
		auto playerOrigin = *reinterpret_cast<Vector3*>(player_pawn + cs2_dumper::schemas::client_dll::C_BasePlayerPawn::m_vOldOrigin);
		auto playerEyepos_op_vec = GetEyePos(player_pawn);
		if (!playerEyepos_op_vec.has_value()) {
			continue;
		}
		auto playerEyepos = playerEyepos_op_vec.value();
		static const float w = ImGui::GetIO().DisplaySize.x;
		static const float h = ImGui::GetIO().DisplaySize.y;
		float distance = (playerOrigin - local_eye_pos.value()).Length() / 100.0f;
		Vector3 head_pos_2d{};
		Vector3 abs_pos_2d{};
		if (!WorldToScreen(playerOrigin, abs_pos_2d, Matrix, w, h)) {
			continue;
		}
		if (!WorldToScreen(playerEyepos, head_pos_2d, Matrix, w, h)) {
			continue;
		}
		const float height{ ::abs(head_pos_2d.y - abs_pos_2d.y) * 1.3f };
		const float width{ height / 2.0f };
		const float x = head_pos_2d.x - (width / 2.0f);
		const float y = head_pos_2d.y - (width / 4.0f);
		bool isC4 = false;
		std::string weapon_name;
		auto player_weapon_services = *reinterpret_cast<uintptr_t*>(player_pawn + cs2_dumper::schemas::client_dll::C_BasePlayerPawn::m_pWeaponServices);
		if (player_weapon_services) {
			uint32_t weapon_handle = *reinterpret_cast<uint32_t*>(player_weapon_services + cs2_dumper::schemas::client_dll::CPlayer_WeaponServices::m_hActiveWeapon);
			uint32_t Contain = *reinterpret_cast<uint32_t*>(player_weapon_services + cs2_dumper::schemas::client_dll::CPlayer_WeaponServices::m_hMyWeapons);
			uint32_t ContainManager = *reinterpret_cast<uint32_t*>(Contain + cs2_dumper::schemas::client_dll::C_EconEntity::m_AttributeManager);
			uint32_t ContainManagerItem = *reinterpret_cast<uint32_t*>(ContainManager + cs2_dumper::schemas::client_dll::C_AttributeContainer::m_Item+ cs2_dumper::schemas::client_dll::C_EconItemView::m_iItemDefinitionIndex);
			
			if (weapon_handle != 0xFFFFFFFF) {
				auto weapon_entity = GetBaseEntityFromHandle(weapon_handle, client);
				if (weapon_entity) {
					uint16_t weapon_id = *reinterpret_cast<uint16_t*>(weapon_entity + cs2_dumper::schemas::client_dll::C_EconEntity::m_AttributeManager + cs2_dumper::schemas::client_dll::C_AttributeContainer::m_Item + cs2_dumper::schemas::client_dll::C_EconItemView::m_iItemDefinitionIndex);
					if(weapon_id==49){
						C4Player = player_pawn;
					}
					auto map_it = weapon_index_to_name.find(weapon_id);
					if (map_it != weapon_index_to_name.end()) {
						weapon_name = map_it->second;
					}
				}
			}
		}
		if (C4Player == player_pawn) {
			ImGui::GetBackgroundDrawList()->AddRect(ImVec2(x, y), ImVec2(x + width, y + height), Cheat::Features::EspColor, 0.0f, 0, Cheat::Visuals::BoxLineWidth * 5);

		}
		DrawPlayerInfo(x, y, width, height, player_health, distance, weapon_name);
		if (Cheat::Visuals::box) {
			if (Cheat::Visuals::ColorChange) {
				ImGui::GetBackgroundDrawList()->AddRect(ImVec2(x, y), ImVec2(x + width, y + height), ImColor(255, color + 65, color * 2, 255), 0.0f, 0, Cheat::Visuals::BoxLineWidth * 5);
			}
			else {
				ImGui::GetBackgroundDrawList()->AddRect(ImVec2(x, y), ImVec2(x + width, y + height), Cheat::Features::EspColor, 0.0f, 0, Cheat::Visuals::BoxLineWidth * 5);
			}
			//ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(x + width/2.0f, y + height/2.0f),(width+height)/2.0f, ImColor(255, color+65, color*2, 255), 0.0f, 5.5f);
		}
		if (Cheat::Visuals::Bones) {
			Bone_Start(player_pawn, Cheat::Features::BoneColor,Matrix);
			if (Cheat::Visuals::DrawDick) {
				Draw_Dick(player_pawn, Cheat::Features::DickColor, Matrix);
			}
			//Bone_Test(player_pawn, ImColor(255, 255, 255, 255), Matrix);
		}
		if (Cheat::Visuals::healthBar) {
			DrawHealthBar(x, y, width, height, player_health, Cheat::Visuals::HealthColor);
		}
		
	}
	
}
void Draw_Esp_All() 
{
	const auto client = reinterpret_cast<uintptr_t>(GetModuleHandle(L"client.dll"));
	auto local_CONTROLLER = *reinterpret_cast<uintptr_t*>(client + cs2_dumper::offsets::client_dll::dwLocalPlayerController);
	if (!local_CONTROLLER) {
		return;
	}
	auto local_hpawn = *reinterpret_cast<uint32_t*>(local_CONTROLLER + cs2_dumper::schemas::client_dll::CBasePlayerController::m_hPawn);
	if (local_hpawn == 0xFFFFFFFF) {
		return;
	}
	auto local_pawn = GetBaseEntityFromHandle(local_hpawn, client);
	if (!local_pawn) {
		return;
	}
	auto LocalTeam = *reinterpret_cast<int*>(local_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
	auto Matrix = reinterpret_cast<float*>(client + cs2_dumper::offsets::client_dll::dwViewMatrix);
	for (int i = 0; i < 64; i++) {
		auto player = GetBaseEntity(i, client);
		if (!player) {
			continue;
		}
		auto player_hpawn = *reinterpret_cast<uint32_t*>(player + cs2_dumper::schemas::client_dll::CBasePlayerController::m_hPawn);
		if (player_hpawn == 0xFFFFFFFF) {
			continue;
		}
		auto player_pawn = GetBaseEntityFromHandle(player_hpawn, client);
		if (!player_pawn) {
			continue;
		}
		auto playerTeam = *reinterpret_cast<int*>(player_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
		if (playerTeam == LocalTeam) {
			continue;
		}
		auto player_health = *reinterpret_cast<int*>(player_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
		if (player_health <= 0) {
			continue;
		}
		auto playerOrigin = *reinterpret_cast<Vector3*>(player_pawn + cs2_dumper::schemas::client_dll::C_BasePlayerPawn::m_vOldOrigin);
		auto playerEyepos_op_vec = GetEyePos(player_pawn);
		if (!playerEyepos_op_vec.has_value()) {
			continue;
		}
		auto playerEyepos = playerEyepos_op_vec.value();
		static const float w = ImGui::GetIO().DisplaySize.x;
		static const float h = ImGui::GetIO().DisplaySize.y;

		Vector3 head_pos_2d{};
		Vector3 abs_pos_2d{};
		if (!WorldToScreen(playerOrigin, abs_pos_2d, Matrix, w, h)) {
			continue;
		}
		if (!WorldToScreen(playerEyepos, head_pos_2d, Matrix, w, h)) {
			continue;
		}
		const float height{ ::abs(head_pos_2d.y - abs_pos_2d.y) * 1.1f };
		const float width{ height / 2.0f };
		const float x = head_pos_2d.x - (width / 2.0f);
		const float y = head_pos_2d.y - (width / 2.5f);
		if (Cheat::Visuals::box) {
			//ImGui::GetBackgroundDrawList()->AddRect(ImVec2(x, y),ImVec2(x + width,y + height),ImColor(255,0,0,255),0.0f,1.5f);
			ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(x + width / 2.0f, y + height / 2.0f), (width + height) / 2.0f, ImColor(255, 0, 0, 255), 0.0f, 5.5f);
		}
	}
}