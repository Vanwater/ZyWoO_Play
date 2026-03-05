#pragma execution_character_set("utf-8")
#include <Windows.h>
#include "Esp.h"
#include "../utils/Vector.h"
#include "../imgui_d11/imgui.h"
#include "../cs2_dumper/client_dll.hpp"
#include <libloaderapi.h>
#include "../cs2_dumper/offsets.hpp"

#include "../GUI/GUI.h"

void NormalizePitch(float& pPitch) {
    pPitch = std::clamp(pPitch, -89.0f, 89.0f);
}

void NormalizeYaw(float& pYaw) {
    while (pYaw > 180.0f) pYaw -= 360.0f;
    while (pYaw < -180.0f) pYaw += 360.0f;
}

void RunRCS(uintptr_t localpawn, uintptr_t client, Vector3& finalAngles) {
    if (!Cheat::rcs::enabled) return;
    static Vector3 old_aimpunch{ 0.0f, 0.0f, 0.0f };
    static bool back_first = false;

    auto health = *reinterpret_cast<int*>(localpawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
    if (health <= 0) {
        old_aimpunch = { 0.0f, 0.0f, 0.0f };
        back_first = false;
        return;
    }

    uintptr_t clientBase = reinterpret_cast<uintptr_t>(GetModuleHandle(L"client.dll"));
    if (!clientBase) return;
    uintptr_t viewAnglesPtr = clientBase + cs2_dumper::offsets::client_dll::dwViewAngles;
    if (!viewAnglesPtr) return;
    Vector3 current_angles = *reinterpret_cast<Vector3*>(viewAnglesPtr);

    auto local_aimpunch = *reinterpret_cast<Vector3*>(localpawn + cs2_dumper::schemas::client_dll::C_CSPlayerPawn::m_aimPunchAngle);
    auto shots_fired = *reinterpret_cast<int*>(localpawn + cs2_dumper::schemas::client_dll::C_CSPlayerPawn::m_iShotsFired);

    float smooth_factor = std::clamp(1.0f - (Cheat::rcs::rcs_smooth / 10.0f), 0.01f, 1.0f);

    if (shots_fired > 0) {
        if (!back_first) {
            back_first = true;
        }
        Vector3 new_viewAngles;
        new_viewAngles.x = current_angles.x + old_aimpunch.x - (local_aimpunch.x * Cheat::rcs::vertical);
        new_viewAngles.y = current_angles.y + old_aimpunch.y - (local_aimpunch.y * Cheat::rcs::horizontal);

        new_viewAngles.x = current_angles.x + (new_viewAngles.x - current_angles.x) * smooth_factor;
        new_viewAngles.y = current_angles.y + (new_viewAngles.y - current_angles.y) * smooth_factor;

        //NormalizePitch(new_viewAngles.x);
        //NormalizeYaw(new_viewAngles.y);
        new_viewAngles.z = 0.0f;

        finalAngles = new_viewAngles;
        old_aimpunch.x = local_aimpunch.x * Cheat::rcs::vertical;
        old_aimpunch.y = local_aimpunch.y * Cheat::rcs::horizontal;
    }
    else {
        if (back_first) {
            Vector3 back_firstAngle;
            back_firstAngle.x = current_angles.x + old_aimpunch.x;
            back_firstAngle.y = current_angles.y + old_aimpunch.y;
            back_firstAngle.z = 0.0f;

            back_firstAngle.x = current_angles.x + (back_firstAngle.x - current_angles.x) * smooth_factor;
            back_firstAngle.y = current_angles.y + (back_firstAngle.y - current_angles.y) * smooth_factor;

            NormalizePitch(back_firstAngle.x);
            NormalizeYaw(back_firstAngle.y);

            finalAngles = back_firstAngle;
            back_first = false;
        }
        old_aimpunch = { 0.0f, 0.0f, 0.0f };
    }
}

