#include "Windows.h"
#include "./bhop.h"
#include "Esp.h"
#include "../cs2_dumper/offsets.hpp"
#include "../cs2_dumper/client_dll.hpp"
#include "../GUI/GUI.h"
#include "../utils/CUsrCMD.h"


void bhop(CUserCMD* pcmd)
{
    if (!Cheat::Features::bhop)
        return;

    const auto client = reinterpret_cast<uintptr_t>(GetModuleHandle(L"client.dll"));
    auto local_ctrl = *reinterpret_cast<uintptr_t*>(client + cs2_dumper::offsets::client_dll::dwLocalPlayerController);
    if (!local_ctrl)
        return;

    auto local_hpawn = *reinterpret_cast<uint32_t*>(local_ctrl + cs2_dumper::schemas::client_dll::CBasePlayerController::m_hPawn);
    if (local_hpawn == 0xFFFFFFFF)
        return;

    auto localpawn = GetBaseEntityFromHandle(local_hpawn, client);
    if (!localpawn)
        return;

    short m_fFlags = *reinterpret_cast<short*>(localpawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_fFlags);

    if (GetAsyncKeyState(VK_SPACE) & 0x8000)
    {
        if (m_fFlags & (1 << 0)) 
            pcmd->nButtons.nValue |= IN_JUMP; 
        else 
            pcmd->nButtons.nValue &= ~IN_JUMP; 
    }
    else
    {
        pcmd->nButtons.nValue &= ~IN_JUMP;
    }
}