#pragma once
#include <Windows.h>
#include "../utils/Vector.h"
#include "../imgui_d11/imgui.h"
#include <vector>
#include <unordered_map>
#include <map>
void Draw_Esp();
void Draw_Esp_All();
uintptr_t GetBaseEntity(int index, uintptr_t client);
uintptr_t GetBaseEntityFromHandle(uintptr_t handle, uintptr_t client);
inline std::vector<Vector3>BoneDrawList;
namespace Bone_Base {
    enum BoneIndex {
        pelvis = 0,                      // 骨盆/腰部（骨骼根节点）
        spine_0 = 1,                     // 下脊柱
        spine_1 = 2,                     // 中脊柱
        spine_2 = 3,                     // 上脊柱
        spine_3 = 4,                     // 脊柱上段（靠近胸部）
        neck_0 = 5,                      // 颈部
        head = 6,                      // 头部（爆头判定核心部位）
        clavicle_L = 7,                  // 左锁骨
        arm_upper_L = 8,                 // 左上臂
        arm_lower_L = 9,                 // 左前臂
        hand_L = 10,                     // 左手
        weapon_hand_L = 11,              // 左手（武器握持专用）
        clavicle_R = 12,                 // 右锁骨
        arm_upper_R = 13,                // 右上臂
        arm_lower_R = 14,                // 右前臂
        hand_R = 15,                     // 右手
        weapon_hand_R = 16,              // 右手（武器握持专用）
        jiggle_primary = 17,             // 主要物理抖动骨骼（衣物/装备）
        chesthier_offset = 18,           // 胸部层级偏移（骨骼层级校准）
        weaponhier_jnt = 19,             // 武器层级关节（武器与手部衔接）
        weaponhier_r_iktarget = 20,      // 右手武器IK目标点（反向运动学）
        weaponhier_l_iktarget = 21,      // 左手武器IK目标点（反向运动学）
        leg_upper_L = 22,                // 左大腿
        leg_lower_L = 23,                // 左小腿
        ankle_L = 24,                    // 左脚踝
        leg_upper_R = 25,                // 右大腿
        leg_lower_R = 26,                // 右小腿
        ankle_R = 27,                    // 右脚踝
        root_motion = 28,                // 根运动骨骼（角色整体位移基准）
        leg_l_offset = 29,               // 左腿偏移（骨骼位置校准）
        leg_l_iktarget = 30,             // 左腿IK目标点（反向运动学）
        leg_r_offset = 31,               // 右腿偏移（骨骼位置校准）
        leg_r_iktarget = 32,             // 右腿IK目标点（反向运动学）
        eyeball_L = 33,                  // 左眼珠
        eyeball_R = 34,                  // 右眼珠
        eye_target = 35,                 // 眼球注视目标点（视角瞄准）
        head_0_twist = 36                // 头部扭转骨骼（头部细微转动）
    };
    
}
Vector3 BonePos(uintptr_t addr, int32_t index);
void DrawLine(std::vector<Vector3> list, ImColor Color, float* Matrix, float thickness);
void Bone_Start(uintptr_t pawn, ImColor BoneColor, float* Matrix);
void Bone_Test(uintptr_t pawn, ImColor BoneColor, float* Matrix);
void Draw_Dick(uintptr_t pawn, ImColor BoneColor, float* Matrix);
void DrawRadar(uintptr_t localpawn, uintptr_t client, const Vector3& local_eye_pos);
void RunRCS(uintptr_t localpawn, uintptr_t client, Vector3& finalAngles);
void DrawHealthBar(float x, float y, float width, float height, int health, ImColor color);
void DrawPlayerInfo(float x, float y, float width, float height, int health, float distance, const std::string& weapon_name);
namespace AimBot {
    void RunAimbot(uintptr_t localpawn, uintptr_t client, const Vector3& local_eye_pos, float* Matrix, Vector3& finalAngles);
    void DrawFOVCircle(float fov, ImColor color);
}
const std::map<uint16_t, std::string> weapon_index_to_name = {
    {1, "沙漠之鹰"}, {2, "Elite"}, {3, "FN-57"}, {4, "格洛克"}, {7, "AK-47"},
    {8, "AUG"}, {9, "AWP"}, {10, "法玛斯"}, {11, "G3SGL"}, {13, "加利尔"},
    {14, "M249"}, {16, "M4A4"}, {17, "MAC10"}, {19, "P90"}, {24, "UMP"},
    {25, "XM1014"}, {26, "PP野牛"}, {27, "MAG7"}, {28, "内格夫"}, {29, "SAWEDOFF"},
    {30, "TEC9"}, {31, "TASER"}, {32, "HKP2000"}, {33, "MP7"}, {34, "MP9"},
    {35, "NOVA"}, {36, "P250"}, {38, "SCAR20"}, {39, "SG-556"}, {40, "SSG-08"},
    {42, "KNIFE"}, {43, "闪光弹"}, {44, "手榴弹"}, {45, "烟雾弹"},
    {46, "燃烧弹"}, {47, "诱饵弹"}, {48, "INCGRENADE"}, {49, "C4"},
    {59, "KNIFE T"}, {60, "M4A1-消音版"}, {61, "Usp-消音版"}, {63, "CZ-75"},
    {64, "R8左轮"}, {500, "Bayonet"}, {505, "Knife Flip"}, {506, "Knife Gut"},
    {507, "Knife Karambit"}, {508, "Knife M9 Bayonet"}, {509, "Knife Tactical"},
    {512, "Knife Falchion"}, {514, "Knife Survival Bowie"}, {515, "Knife Butterfly"},
    {516, "Knife Push"}, {526, "Knife Kukri"}
};

