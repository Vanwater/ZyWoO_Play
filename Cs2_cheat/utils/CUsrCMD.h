#pragma once
#include <cstdint>

// CS2 按键枚举（64位位掩码，补充方向按键便于排查）
enum CmdButtons : uint64_t {
    IN_ATTACK = (1ULL << 0),   // 攻击
    IN_JUMP = (1ULL << 1),   // 跳跃
    IN_DUCK = (1ULL << 2),   // 蹲伏
    IN_FORWARD = (1ULL << 3),   // 前进 W
    IN_BACK = (1ULL << 4),   // 后退 S
    IN_LEFT = (1ULL << 5),   // 左移 A
    IN_RIGHT = (1ULL << 6),   // 右移 D
    IN_MOVELEFT = (1ULL << 7),   // 左平移
    IN_MOVERIGHT = (1ULL << 8),   // 右平移
    IN_SPEED = (1ULL << 9),   // 加速
    IN_WALK = (1ULL << 10),  // 静步
    IN_ATTACK2 = (1ULL << 11),  // 副攻击
    IN_RELOAD = (1ULL << 12),  // 换弹
};

// CS2 CInButtonState 正确布局（64位，无多余pad）
struct CInButtonState {
    uint64_t nValue;          // 0x00 按键状态（核心，仅这一个字段生效）
    uint64_t nValueChanged;   // 0x08 按键变化标记
    uint64_t nValueScroll;    // 0x10 滚轮值
};

// CS2 CUserCMD 正确内存布局（64位，精准偏移）
class CUserCMD {
public:
    uint32_t command_number;  // 0x00 指令序号
    uint32_t tick_count;      // 0x04 执行tick
    float viewangles[3];      // 0x08 视角角度（X/Y/Z）
    float forwardmove;        // 0x14 前向移动（W/S）
    float sidemove;           // 0x18 侧向移动（A/D）
    float upmove;             // 0x1C 向上移动（跳跃）
    uint64_t buttons;         // 0x20 原始按键值（备用）
    uint8_t impulse;          // 0x28 脉冲指令
    uint16_t weaponselect;    // 0x29 武器选择
    uint16_t weaponsubtype;   // 0x2B 武器子类型
    uint32_t random_seed;     // 0x2D 随机种子
    short mousedx;            // 0x31 鼠标X偏移
    short mousedy;            // 0x33 鼠标Y偏移
    bool hasbeenpredicted;    // 0x35 是否已预测
    char pad0[0x22];          // 0x36 填充到nButtons
    CInButtonState nButtons;  // 0x58 按键状态（和上面buttons字段联动）
    char pad1[0x20];          // 0x70 填充字段
};