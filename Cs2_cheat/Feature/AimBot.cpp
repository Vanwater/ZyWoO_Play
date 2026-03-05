#pragma execution_character_set("utf-8")

#define _USE_MATH_DEFINES

#include <Windows.h>
#include <cstdint>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <vector>
#include "esp.h"
#include "../cs2_dumper/offsets.hpp"
#include "../cs2_dumper/client_dll.hpp"
#include "../utils/Vector.h"
#include "../imgui_d11/imgui.h"
#include "../gui/gui.h"

Vector3 CalcAngle(const Vector3& src, const Vector3& dst) {
    Vector3 delta = dst - src;
    float len = delta.Length2D();

    Vector3 angles;
    angles.x = -atan2f(delta.z, len) * (180.0f / M_PI);
    angles.y = atan2f(delta.y, delta.x) * (180.0f / M_PI);
    angles.z = 0.0f;

    return angles;
}

Vector3 ClampAngles(Vector3 angles) {
    angles.x = std::clamp(angles.x, -89.0f, 89.0f);

    while (angles.y > 180.0f) angles.y -= 360.0f;
    while (angles.y < -180.0f) angles.y += 360.0f;

    angles.z = 0.0f;
    return angles;
}

Vector3 SmoothAngle(Vector3 current, Vector3 target, float smooth) {
    if (smooth <= 0.1f) {
        return ClampAngles(target);
    }

    Vector3 delta = target - current;
    delta = ClampAngles(delta);

    float smoothFactor = 1.0f - (smooth / 20.0f);
    smoothFactor = std::clamp(smoothFactor, 0.5f, 0.99f);

    Vector3 smoothed;
    smoothed.x = current.x + delta.x * smoothFactor;
    smoothed.y = current.y + delta.y * smoothFactor;
    smoothed.z = 0;

    return ClampAngles(smoothed);
}

void AimBot::RunAimbot(uintptr_t localpawn, uintptr_t client, const Vector3& local_eye_pos, float* Matrix, Vector3& finalAngles) {
    static uintptr_t locked_pawn = 0;  

    if (!Cheat::aimbot::enabled) {
        locked_pawn = 0;
        return;
    }

    uintptr_t clientBase = reinterpret_cast<uintptr_t>(GetModuleHandle(L"client.dll"));
    if (!clientBase) return;

    uintptr_t viewAnglesPtr = clientBase + cs2_dumper::offsets::client_dll::dwViewAngles;
    if (!viewAnglesPtr) return;
    Vector3 current_angles = *reinterpret_cast<Vector3*>(viewAnglesPtr);

    float aim_fov = Cheat::aimbot::fov;
    float aim_smooth = Cheat::aimbot::smooth;

    struct TargetInfo {
        uintptr_t pawn;
        Vector3 angles;  
        float fov;        
        bool is_visible;  
    };
    std::vector<TargetInfo> potential_targets;
    for (int i = 0; i < 64; i++) {
        auto player = GetBaseEntity(i, client);
        if (!player) continue;

        auto pawnHandle = *reinterpret_cast<uint32_t*>(player + cs2_dumper::schemas::client_dll::CBasePlayerController::m_hPawn);
        if (pawnHandle == 0xFFFFFFFF) continue;
        auto pawn = GetBaseEntityFromHandle(pawnHandle, client);
        if (!pawn || pawn == localpawn) continue;

       
        auto team = *reinterpret_cast<int*>(pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
        auto localTeam = *reinterpret_cast<int*>(localpawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
        if (team == localTeam) continue;

        auto lifeState = *reinterpret_cast<uint8_t*>(pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_lifeState);
        auto player_health = *reinterpret_cast<int*>(pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
        if (lifeState > 0 || player_health <= 0) continue;

        Vector3 enemy_head_pos = BonePos(pawn, Bone_Base::head);
        if (enemy_head_pos.Length() < 0.1f) continue;

        bool is_visible = true;
        Vector3 local_head_pos = BonePos(localpawn, Bone_Base::head);
        Vector3 aim_angles = CalcAngle(local_eye_pos, enemy_head_pos);
        aim_angles = ClampAngles(aim_angles);

        float deltaX = aim_angles.x - current_angles.x;
        float deltaY = aim_angles.y - current_angles.y;
        float fov = sqrtf(deltaX * deltaX + deltaY * deltaY);
        if (fov < aim_fov && (is_visible )) {
            potential_targets.push_back({ pawn, aim_angles, fov, is_visible });
        }
    }

    TargetInfo best_target{};
    best_target.fov = aim_fov;  
    for (const auto& target : potential_targets) {
        if (target.fov < best_target.fov) {
            best_target = target;
        }
    }

    if (potential_targets.empty()) {
        locked_pawn = 0;  
    }
    else {
        if (locked_pawn == 0) {
            locked_pawn = best_target.pawn;
        }
        else {
            
            auto lifeState = *reinterpret_cast<uint8_t*>(locked_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_lifeState);
            auto health = *reinterpret_cast<int*>(locked_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
            if (lifeState > 0 || health <= 0) {
                locked_pawn = best_target.pawn; 
            }
        }
    }

    if (locked_pawn != 0) {
        Vector3 locked_head_pos = BonePos(locked_pawn, Bone_Base::head);
        Vector3 target_angles = CalcAngle(local_eye_pos, locked_head_pos);
        target_angles = ClampAngles(target_angles);
        finalAngles = SmoothAngle(current_angles, target_angles, aim_smooth);
        *reinterpret_cast<Vector3*>(viewAnglesPtr) = finalAngles;
    }
}