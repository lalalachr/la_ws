#pragma once
#include <linux/can.h>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <ros/ros.h>

/**
 * @brief 港口堆高机（Forklift）CAN通讯协议封装类
 * 波特率 250k, Intel小端
 */
namespace forklift {

struct ForkliftStatus {
    // ---------------- ID10 ----------------
    float battery_soc = 0.0f;               // byte0，协议未给分辨率/偏移 → 直接取原值
    float battery_voltage_internal = 0.0f;  // byte4-5，小端，无缩放
    float battery_voltage_out = 0.0f;       // byte6-7，小端，无缩放
    // ---------------- ID11 ----------------
    // ---------------- ID12 ----------------
    // ---------------- ID13 ----------------
    // ---------------- ID14 ----------------
    // ---------------- ID15 ----------------
    // ---------------- ID16 ----------------
    // ---------------- ID17 ----------------
    // ---------------- ID18 ----------------
    // ---------------- ID19 ----------------
    // ---------------- ID20 ----------------
    // ---------------- ID21 ----------------
    // ---------------- ID22 ----------------
    // ---------------- ID23 ----------------
    // ---------------- ID24 ----------------
    // ---------------- ID25 ----------------
    // ---------------- ID26 ----------------
    // ---------------- ID27 ----------------
    // ---------------- ID28 ----------------
    // ---------------- ID29 ----------------
    // ---------------- ID30 ----------------
    // ---------------- ID31 ----------------
    // ---------------- ID32 ----------------
    // ---------------- ID33 ----------------
    // ---------------- ID34 ----------------
    bool remote_control_mode = false;  // ID34 byte1 bit3 (0x08) 0:本地模式 1:远控允许
    bool remote_heartbeat    = false;  // ID34 byte1 bit4 (0x10) 整车心跳位(0/1跳变)
    // ---------------- ID35 ----------------
    // ---------------- ID36 ----------------
    float spreader_left_extend_mm  = 0.0f;  // byte0-1 [0.1mm/bit]
    float spreader_right_extend_mm = 0.0f;  // byte2-3 [0.1mm/bit]
    float spreader_side_shift_mm   = 0.0f;  // byte4-5 [0.1mm/bit]
    float mast_tilt_angle_deg      = 0.0f;  // byte6-7 [0.1°/bit, -2°偏移]

    // ---------------- ID37 ----------------
    float wheel_angle_deg   = 0.0f;         // byte0-1 [0.1°/bit, -100°偏移]
    float mast_height_mm    = 0.0f;         // byte2-3 [1mm/bit]


    // ---------------- 状态字节标志 ----------------
    uint32_t active_id = 0;            // 最近接收ID
};


struct ID1Command {
    int16_t steering_angle = 0;  // 方向盘角度值
    uint8_t accel_percent = 0;   // 油门百分比
    uint8_t brake_percent = 0;   // 刹车百分比
    uint8_t remote_heartbeat = 0;// 远控系统心跳信号
};
struct ID2Command {
    uint16_t handle_forward = 0;  // 吊具上升
    uint16_t handle_backward = 0; // 吊具下降
    uint16_t handle_right = 0;    // 门架后倾
    uint16_t handle_left = 0;     // 门架前倾
};
struct ID3Command {
    // byte0
    bool lamp_outline = false;     // 示廓灯
    bool lamp_head = false;        // 前大灯
    bool lamp_high_beam = false;   // 远光灯
    bool lamp_spreader = false;    // 吊具灯
    bool lamp_mast = false;        // 门架灯
    bool lamp_cabin = false;       // 驾驶室灯
    bool turn_left = false;        // 左转
    bool turn_right = false;       // 右转

    // byte1
    bool remote_mode = false;      // 远控模式信号
    bool parking = false;          // 驻车
    bool lamp_onekey = false;      // 一键开灯
    bool lamp_double_flash = false;// 双闪
    bool lamp_rear = false;        // 后照灯

    // byte2
    bool hv_enable = false;        // 远控上高压
    bool bypass = false;           // 旁通
    bool horn = false;             // 喇叭
    bool gear_neutral = false;     // 空挡
    bool gear_reverse = false;     // 后退
    bool gear_forward = false;     // 前进

    // byte3
    bool auto_lock_enable = false; // 自动旋锁使能

    // byte4
    bool emergency_stop = false;   // 急停
    bool spread_extend = false;    // 吊具伸出
    bool spread_retract = false;   // 吊具缩回
    bool spread_left = false;      // 吊具左移
    bool spread_right = false;     // 吊具右移
    bool spread_lock = false;      // 吊具旋锁
    bool spread_unlock = false;    // 吊具解锁
    bool handle_enable = false;    // 手柄使能
};

/**
 * @brief Forklift CAN协议封装
 */
class ForkliftProtocol {
public:
    // ---------- CAN ID 定义 ----------
    static constexpr uint32_t ID1_EXT = 0x0CFDD601;
    static constexpr uint32_t ID2_EXT = 0x0CFDD602;
    static constexpr uint32_t ID3_EXT = 0x0CFDD603;

    // ---------- 标准帧 CAN ID 定义 (十进制编号对应十六进制表示) ----------
    static constexpr uint32_t ID10_STD = 0x0A;  // dec 10
    static constexpr uint32_t ID11_STD = 0x0B;  // dec 11
    static constexpr uint32_t ID12_STD = 0x0C;  // dec 12
    static constexpr uint32_t ID13_STD = 0x0D;  // dec 13
    static constexpr uint32_t ID14_STD = 0x0E;  // dec 14
    static constexpr uint32_t ID15_STD = 0x0F;  // dec 15
    static constexpr uint32_t ID16_STD = 0x10;  // dec 16
    static constexpr uint32_t ID17_STD = 0x11;  // dec 17
    static constexpr uint32_t ID18_STD = 0x12;  // dec 18
    static constexpr uint32_t ID19_STD = 0x13;  // dec 19
    static constexpr uint32_t ID20_STD = 0x14;  // dec 20
    static constexpr uint32_t ID21_STD = 0x15;  // dec 21
    static constexpr uint32_t ID22_STD = 0x16;  // dec 22
    static constexpr uint32_t ID23_STD = 0x17;  // dec 23
    static constexpr uint32_t ID24_STD = 0x18;  // dec 24
    static constexpr uint32_t ID25_STD = 0x19;  // dec 25
    static constexpr uint32_t ID26_STD = 0x1A;  // dec 26
    static constexpr uint32_t ID27_STD = 0x1B;  // dec 27
    static constexpr uint32_t ID28_STD = 0x1C;  // dec 28
    static constexpr uint32_t ID29_STD = 0x1D;  // dec 29
    static constexpr uint32_t ID30_STD = 0x1E;  // dec 30
    static constexpr uint32_t ID31_STD = 0x1F;  // dec 31
    static constexpr uint32_t ID32_STD = 0x20;  // dec 32
    static constexpr uint32_t ID33_STD = 0x21;  // dec 33
    static constexpr uint32_t ID34_STD = 0x22;  // dec 34
    static constexpr uint32_t ID35_STD = 0x23;  // dec 35
    static constexpr uint32_t ID36_STD = 0x24;  // dec 36
    static constexpr uint32_t ID37_STD = 0x25;  // dec 37


    std::map<uint32_t, bool> rx_enable;

    ForkliftProtocol() {
        rx_enable = {
            {ID10_STD, true}, {ID11_STD, false}, {ID12_STD, false}, {ID13_STD, false},
            {ID14_STD, false}, {ID15_STD, false}, {ID16_STD, false}, {ID17_STD, false},
            {ID18_STD, false}, {ID19_STD, false}, {ID20_STD, false}, {ID21_STD, false},
            {ID22_STD, false}, {ID23_STD, false}, {ID24_STD, false}, {ID25_STD, false},
            {ID26_STD, false}, {ID27_STD, false}, {ID28_STD, false}, {ID29_STD, false},
            {ID30_STD, false}, {ID31_STD, false}, {ID32_STD, true}, {ID33_STD, true},
            {ID34_STD, true}, {ID35_STD, true}, {ID36_STD, true}, {ID37_STD, true}
        };
    }

    // ===================== 接收解析 =====================
    bool parseFrame(const can_frame& f, ForkliftStatus& s) {
        uint32_t id = f.can_id & ((f.can_id & CAN_EFF_FLAG) ? CAN_EFF_MASK : CAN_SFF_MASK);
        if (!rx_enable[id]) return false;
        s.active_id = id;

        switch (id) {
        case ID10_STD: // 电池状态帧
            if (f.can_dlc >= 8) {
                s.battery_soc            = static_cast<float>(f.data[0]);         // 1字节
                s.battery_voltage_internal = static_cast<float>(toLE16(&f.data[4])); // 2字节，小端
                s.battery_voltage_out      = static_cast<float>(toLE16(&f.data[6])); // 2字节，小端
            }
            break;

        case ID11_STD: // 绝缘电压/电池扩展帧
            if (f.can_dlc >= 2) {
            }
            break;

        case ID12_STD: // 预留或未使用
            break;

        case ID13_STD: // 行驶电机状态帧
            if (f.can_dlc >= 8) {
            }
            break;

        case ID14_STD: // 预留或未使用
            break;

        case ID15_STD: // 预留或未使用
            break;

        case ID16_STD: // 预留或未使用
            break;

        case ID17_STD: // 预留或未使用
            break;

        case ID18_STD: // 举升电机状态帧
            if (f.can_dlc >= 8) {
            }
            break;

        case ID19_STD: // 预留或未使用
            break;

        case ID20_STD: // 预留或未使用
            break;

        case ID21_STD: // 举升压力帧
            if (f.can_dlc >= 2) {

            }
            break;

        case ID22_STD: // 蓄能器/转向压力帧
            if (f.can_dlc >= 6) {

            }
            break;

        case ID23_STD: // 预留或未使用
            break;

        case ID24_STD: // 负载/高度帧
            if (f.can_dlc >= 4) {
            }
            break;

        case ID25_STD:
        case ID26_STD:
        case ID27_STD:
        case ID28_STD:
        case ID29_STD:
        case ID30_STD:
        case ID31_STD:
            break;

        case ID32_STD: // 输入信号帧
            if (f.can_dlc >= 8) {
            }
            break;

        case ID33_STD: // 输出信号帧
            if (f.can_dlc >= 8) {
            }
            break;

        case ID34_STD: // 系统状态/模式帧
            if (f.can_dlc >= 8) {
                s.remote_control_mode = (f.data[1] & 0x08) != 0;
                s.remote_heartbeat    = (f.data[1] & 0x10) != 0;
            }
            break;

        case ID35_STD: // 远控/VCU请求帧
            if (f.can_dlc >= 8) {
            }
            break;

        case ID36_STD: // 吊具伸出与门架倾角
            if (f.can_dlc >= 8) {
                s.spreader_left_extend_mm  = toLE16(&f.data[0]);
                s.spreader_right_extend_mm = toLE16(&f.data[2]);
                s.spreader_side_shift_mm   = toLE16(&f.data[4]);
                s.mast_tilt_angle_deg      = toLE16(&f.data[6]) * 0.1f - 2.0f;
            }
            break;

        case ID37_STD: // 轮胎转向角百分比 + 门架高度
            if (f.can_dlc >= 4) {
                s.wheel_angle_deg = toLE16(&f.data[0]) - 100.0f;
                s.mast_height_mm  = static_cast<float>(toLE16(&f.data[2]));
            }
            break;

        default:
            return false;  // 未定义的 ID
        }

        return true;
    }


    // ===================== 发送打包 =====================
    static can_frame packID1(const ID1Command& cmd) {
        can_frame f{};
        f.can_id = ID1_EXT | CAN_EFF_FLAG;
        f.can_dlc = 8;
        std::memset(f.data, 0, 8);

        toBytesLE(cmd.steering_angle, &f.data[0]); // byte0-1
        f.data[2] = cmd.accel_percent;             // byte2
        f.data[3] = cmd.brake_percent;             // byte3
        f.data[7] |= (cmd.remote_heartbeat & 0x01);

        return f;
    }

    static can_frame packID2(const ID2Command& cmd) {
        can_frame f{};
        f.can_id = ID2_EXT | CAN_EFF_FLAG;
        f.can_dlc = 8;
        std::memset(f.data, 0, 8);

        toBytesLE(cmd.handle_forward,  &f.data[0]); // byte0-1
        toBytesLE(cmd.handle_backward, &f.data[2]); // byte2-3
        toBytesLE(cmd.handle_right,    &f.data[4]); // byte4-5
        toBytesLE(cmd.handle_left,     &f.data[6]); // byte6-7

        return f;
    }

    static can_frame packID3(const ID3Command& cmd) {
        can_frame f{};
        f.can_id = ID3_EXT | CAN_EFF_FLAG;
        f.can_dlc = 8;
        std::memset(f.data, 0, 8);

        // byte0
        f.data[0] |= (cmd.lamp_outline     ? (1 << 0) : 0);
        f.data[0] |= (cmd.lamp_head        ? (1 << 1) : 0);
        f.data[0] |= (cmd.lamp_high_beam   ? (1 << 2) : 0);
        f.data[0] |= (cmd.lamp_spreader    ? (1 << 3) : 0);
        f.data[0] |= (cmd.lamp_mast        ? (1 << 4) : 0);
        f.data[0] |= (cmd.lamp_cabin       ? (1 << 5) : 0);
        f.data[0] |= (cmd.turn_left        ? (1 << 6) : 0);
        f.data[0] |= (cmd.turn_right       ? (1 << 7) : 0);

        // byte1
        f.data[1] |= (cmd.remote_mode      ? (1 << 0) : 0);
        f.data[1] |= (cmd.parking          ? (1 << 1) : 0);
        f.data[1] |= (cmd.lamp_onekey      ? (1 << 2) : 0);
        f.data[1] |= (cmd.lamp_double_flash? (1 << 3) : 0);
        f.data[1] |= (cmd.lamp_rear        ? (1 << 4) : 0);

        // byte2
        f.data[2] |= (cmd.hv_enable        ? (1 << 0) : 0);
        f.data[2] |= (cmd.bypass           ? (1 << 1) : 0);
        f.data[2] |= (cmd.horn             ? (1 << 3) : 0);
        f.data[2] |= (cmd.gear_neutral     ? (1 << 4) : 0);
        f.data[2] |= (cmd.gear_reverse     ? (1 << 5) : 0);
        f.data[2] |= (cmd.gear_forward     ? (1 << 6) : 0);

        // byte3
        f.data[3] |= (cmd.auto_lock_enable ? (1 << 0) : 0);

        // byte4
        f.data[4] |= (cmd.emergency_stop   ? (1 << 0) : 0);
        f.data[4] |= (cmd.spread_extend    ? (1 << 1) : 0);
        f.data[4] |= (cmd.spread_retract   ? (1 << 2) : 0);
        f.data[4] |= (cmd.spread_left      ? (1 << 3) : 0);
        f.data[4] |= (cmd.spread_right     ? (1 << 4) : 0);
        f.data[4] |= (cmd.spread_lock      ? (1 << 5) : 0);
        f.data[4] |= (cmd.spread_unlock    ? (1 << 6) : 0);
        f.data[4] |= (cmd.handle_enable    ? (1 << 7) : 0);

        return f;
    }

private:
    static inline uint16_t toLE16(const uint8_t* d) {
        return (uint16_t)d[0] | ((uint16_t)d[1] << 8);
    }
    static inline void toBytesLE(int16_t v, uint8_t* out) {
        out[0] = (uint8_t)(v & 0xFF);
        out[1] = (uint8_t)((v >> 8) & 0xFF);
    }
    static inline bool getBit(uint8_t val, uint8_t bit) {
        return (val >> bit) & 0x01;
    }
};

}  // namespace forklift
