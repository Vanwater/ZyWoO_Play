#include "Windows.h"
#include "Esp.h"
#include "../cs2_dumper/offsets.hpp"
#include "../cs2_dumper/client_dll.hpp"
#include <cstdint>
#include "../GUI/GUI.h"
#include <corecrt_math.h>
#include "../utils/Vector.h"
#include "../cs2_dumper/buttons.hpp"
#include <thread>
class PreciseTimer {
private:
	LARGE_INTEGER frequency;
	LARGE_INTEGER start;

public:
	PreciseTimer() {
		QueryPerformanceFrequency(&frequency);
		Reset();
	}

	void Reset() {
		QueryPerformanceCounter(&start);
	}

	double GetElapsedMs() {
		LARGE_INTEGER current;
		QueryPerformanceCounter(&current);
		return (double)(current.QuadPart - start.QuadPart) * 1000.0 / frequency.QuadPart;
	}

	void Wait(double milliseconds) {
		if (milliseconds <= 0) return;
		Reset();
		while (GetElapsedMs() < milliseconds) {
			Sleep(0);
		}
	}
};
static bool last_third_person_state = false;
bool IsValidPtr(void* ptr) {
	MEMORY_BASIC_INFORMATION mbi;
	if (!ptr) return false;
	if (VirtualQuery(ptr, &mbi, sizeof(mbi)) == 0) return false;
	return (mbi.State == MEM_COMMIT) && ((mbi.Protect & PAGE_NOACCESS) == 0);
}
void ToggleThirdPerson(bool enabled) {
	const auto client = reinterpret_cast<uintptr_t>(GetModuleHandle(L"client.dll"));
	if (!client) return;
	uintptr_t third_person_addr = client + cs2_dumper::offsets::client_dll::dwCSGOInput + 0x251;
	DWORD oldProtect;
	*reinterpret_cast<uint8_t*>(third_person_addr) = enabled ? 1 : 0;
	if (VirtualProtect(reinterpret_cast<LPVOID>(third_person_addr), sizeof(uint8_t), PAGE_EXECUTE_READWRITE, &oldProtect)) {
		
		VirtualProtect(reinterpret_cast<LPVOID>(third_person_addr), sizeof(uint8_t), oldProtect, &oldProtect);
	}
}
bool IsOnGround(uintptr_t client) {
	uintptr_t localPawn = *reinterpret_cast<std::uintptr_t*>(client + cs2_dumper::offsets::client_dll::dwLocalPlayerPawn);
	if (!localPawn)
		return false;

	int flags = *reinterpret_cast<int*>(localPawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_fFlags);
	return (flags & 1); 
}
DWORD AutoShoot(void*) {
	const auto client = reinterpret_cast<uintptr_t>(GetModuleHandle(L"client.dll"));
	PreciseTimer timer;
	while (true)
	{
		
		auto local_CONTROLLER = *reinterpret_cast<uintptr_t*>(client + cs2_dumper::offsets::client_dll::dwLocalPlayerController);
		if (!local_CONTROLLER) {
			continue;
		}
		auto local_hpawn = *reinterpret_cast<uint32_t*>(local_CONTROLLER + cs2_dumper::schemas::client_dll::CBasePlayerController::m_hPawn);
		if (local_hpawn == 0xFFFFFFFF) {
			continue;
		}
		auto local_pawn = GetBaseEntityFromHandle(local_hpawn, client);
		if (!local_pawn) {
			continue;
		}
		auto LocalTeam = *reinterpret_cast<int*>(local_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);

		auto LocalHealth = *reinterpret_cast<int*>(local_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
		if (LocalHealth <= 0) {
			continue;
		}
		if (Cheat::Features::bhop) {
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
			if (GetAsyncKeyState(VK_SPACE) & 0x8000)
			{
				if (IsOnGround(client)) {
					*reinterpret_cast<std::uintptr_t*>(client + cs2_dumper::buttons::jump) = 65537;
					std::this_thread::sleep_for(std::chrono::milliseconds(1));
					*reinterpret_cast<std::uintptr_t*>(client + cs2_dumper::buttons::jump) = 256;
				}
			}
			
		}

		if (Cheat::Features::ThirdPerson != last_third_person_state) {
			//std::cout << "toggling third person: " << Cheat::Features::ThirdPerson << std::endl;
			//ToggleThirdPerson(true);
			last_third_person_state = Cheat::Features::ThirdPerson;
		}
		auto entity_handle = *reinterpret_cast<uint32_t*>(local_pawn + cs2_dumper::schemas::client_dll::C_CSPlayerPawn::m_iIDEntIndex);
		if (entity_handle == 0 || entity_handle == 0xFFFFFFFF) {
			continue;
		}
		auto playerpawn = GetBaseEntityFromHandle(entity_handle, client);
		if (!playerpawn || playerpawn == local_pawn) {
			continue;
		}
		auto player_team = *reinterpret_cast<int*>(playerpawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
		if (player_team == LocalTeam) {
			continue;
		}
		auto player_health = *reinterpret_cast<int*>(playerpawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
		if (player_health <= 0) {
			continue;
		}
		
		if (Cheat::Aim::AutoShoot) {
				bool should_fire = true;
				if (Cheat::Features::emergency_stop_enabled) {
					auto velocity = *reinterpret_cast<Vector3*>(local_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_vecVelocity);
					float speed = sqrt(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);

					if (speed >= 60.0f) {

						keybd_event(VK_SHIFT, 0, 0, 0);

						bool forward_pressed = GetAsyncKeyState('W') & 0x8000;
						bool back_pressed = GetAsyncKeyState('S') & 0x8000;
						bool left_pressed = GetAsyncKeyState('A') & 0x8000;
						bool right_pressed = GetAsyncKeyState('D') & 0x8000;

						if (forward_pressed) {
							keybd_event('S', 0, 0, 0);
							keybd_event('W', 0, KEYEVENTF_KEYUP, 0);
						}
						if (back_pressed) {
							keybd_event('W', 0, 0, 0);
							keybd_event('S', 0, KEYEVENTF_KEYUP, 0);
						}
						if (left_pressed) {
							keybd_event('D', 0, 0, 0);
							keybd_event('A', 0, KEYEVENTF_KEYUP, 0);
						}
						if (right_pressed) {
							keybd_event('A', 0, 0, 0);
							keybd_event('D', 0, KEYEVENTF_KEYUP, 0);
						}

						while (true) {
							velocity = *reinterpret_cast<Vector3*>(local_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_vecVelocity);
							speed = sqrt(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
							bool has_enemy = false;
							entity_handle = *reinterpret_cast<uint32_t*>(local_pawn + cs2_dumper::schemas::client_dll::C_CSPlayerPawn::m_iIDEntIndex);
							if (entity_handle != 0 && entity_handle != 0xFFFFFFFF) {
								playerpawn = GetBaseEntityFromHandle(entity_handle, client);
								if (playerpawn && playerpawn != local_pawn) {
									player_team = *reinterpret_cast<int*>(playerpawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
									if (player_team != LocalTeam) {
										player_health = *reinterpret_cast<int*>(playerpawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
										if (player_health > 0) {
											has_enemy = true;
										}
									}
								}
							}

							if (!has_enemy || speed < 60.0f) {
								if (!has_enemy) should_fire = false;
								break;
							}
							Sleep(0);
						}

						keybd_event(VK_SHIFT, 0, KEYEVENTF_KEYUP, 0);
						if (forward_pressed) keybd_event('S', 0, KEYEVENTF_KEYUP, 0);
						if (back_pressed) keybd_event('W', 0, KEYEVENTF_KEYUP, 0);
						if (left_pressed) keybd_event('D', 0, KEYEVENTF_KEYUP, 0);
						if (right_pressed) keybd_event('A', 0, KEYEVENTF_KEYUP, 0);

						velocity = *reinterpret_cast<Vector3*>(local_pawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_vecVelocity);
						speed = sqrt(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
						if (speed >= 60.0f) {
							should_fire = false;
						}
					}
				}

				if (!should_fire) {
					timer.Wait(1.0);
					continue;
				}
				timer.Wait(Cheat::Aim::ShootingDelay);
				mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
				timer.Wait(Cheat::Aim::ShootingGate);
				mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
			
		}
	}
		
	return 0;
}