#pragma once

#include <iostream>
#include <unitree/dds_wrapper/common/unitree_joystick.hpp>
#include "joystick/joystick.h"
#include <memory>
#include <unordered_map>
#include <mutex>
#include <GLFW/glfw3.h>

// Shared keyboard state between GLFW key callback and KeyboardJoystick
namespace keyboard_state {
    inline std::unordered_map<int, bool> keys;
    inline std::mutex mtx;

    inline void set(int key, bool pressed) {
        std::lock_guard<std::mutex> lock(mtx);
        keys[key] = pressed;
    }

    inline bool get(int key) {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = keys.find(key);
        return it != keys.end() && it->second;
    }
}


class XBoxJoystick : public unitree::common::UnitreeJoystick
{
public:
    XBoxJoystick(std::string device, int bits = 15)
	: unitree::common::UnitreeJoystick()
	{
		js_ = std::make_unique<Joystick>(device);
		if(!js_->isFound()) {
			std::cout << "Error: Joystick open failed." << std::endl;
			exit(1);
		}
        max_value_ = 1 << (bits - 1);
	}

    void update() override
    {
        js_->getState();
        back(js_->button_[6]);
        start(js_->button_[7]);
        LB(js_->button_[4]);
        RB(js_->button_[5]);
        A(js_->button_[0]);
        B(js_->button_[1]); 
        X(js_->button_[2]);
        Y(js_->button_[3]);
        up(js_->axis_[7] < 0);
        down(js_->axis_[7] > 0);
        left(js_->axis_[6] < 0);
        right(js_->axis_[6] > 0);
        LT(js_->axis_[2] > 0);
        RT(js_->axis_[5] > 0);
        lx(double(js_->axis_[0]) / max_value_);
        ly(-double(js_->axis_[1]) / max_value_);
        rx(double(js_->axis_[3]) / max_value_);
        ry(-double(js_->axis_[4]) / max_value_);
    }
private:
	std::unique_ptr<Joystick> js_;
	int max_value_;
};


// Keyboard-based joystick: reads key state set by GLFW callback
// Keys: W/A/S/D = left stick, Left/Right arrows = rotate, Enter = start,
//       Tab = back, Q/E = LB/RB, 1/2/3/4 = A/B/X/Y, Z/C = LT/RT
class KeyboardJoystick : public unitree::common::UnitreeJoystick
{
public:
    KeyboardJoystick() : unitree::common::UnitreeJoystick() {}

    void update() override
    {
        double lx_val = 0.0, ly_val = 0.0, rx_val = 0.0;
        if (keyboard_state::get(GLFW_KEY_W)) ly_val += 1.0;
        if (keyboard_state::get(GLFW_KEY_S)) ly_val -= 1.0;
        if (keyboard_state::get(GLFW_KEY_A)) lx_val -= 1.0;
        if (keyboard_state::get(GLFW_KEY_D)) lx_val += 1.0;
        if (keyboard_state::get(GLFW_KEY_LEFT))  rx_val -= 1.0;
        if (keyboard_state::get(GLFW_KEY_RIGHT)) rx_val += 1.0;

        lx(lx_val);
        ly(ly_val);
        rx(rx_val);
        ry(0.0);

        // D-pad: arrow keys
        up(keyboard_state::get(GLFW_KEY_UP));
        down(keyboard_state::get(GLFW_KEY_DOWN));
        left(keyboard_state::get(GLFW_KEY_LEFT));
        right(keyboard_state::get(GLFW_KEY_RIGHT));

        start(keyboard_state::get(GLFW_KEY_ENTER));
        back(keyboard_state::get(GLFW_KEY_TAB));
        LB(keyboard_state::get(GLFW_KEY_Q));
        RB(keyboard_state::get(GLFW_KEY_E));
        A(keyboard_state::get(GLFW_KEY_1));
        B(keyboard_state::get(GLFW_KEY_2));
        X(keyboard_state::get(GLFW_KEY_3));
        Y(keyboard_state::get(GLFW_KEY_4));
        LT(keyboard_state::get(GLFW_KEY_Z));
        RT(keyboard_state::get(GLFW_KEY_C));
    }
};


class SwitchJoystick : public unitree::common::UnitreeJoystick
{
public:
    SwitchJoystick(std::string device, int bits = 15)
	: unitree::common::UnitreeJoystick()
	{
		js_ = std::make_unique<Joystick>(device);
		if(!js_->isFound()) {
			std::cout << "Error: Joystick open failed." << std::endl;
			exit(1);
		}
        max_value_ = 1 << (bits - 1);
	}

    void update() override
    {
        js_->getState();
        back(js_->button_[10]);
        start(js_->button_[11]);
        LB(js_->button_[6]);
        RB(js_->button_[7]);
        A(js_->button_[0]);
        B(js_->button_[1]); 
        X(js_->button_[3]);
        Y(js_->button_[4]);
        up(js_->axis_[7] < 0);
        down(js_->axis_[7] > 0);
        left(js_->axis_[6] < 0);
        right(js_->axis_[6] > 0);
        LT(js_->axis_[5] > 0);
        RT(js_->axis_[4] > 0);
        lx(double(js_->axis_[0]) / max_value_);
        ly(-double(js_->axis_[1]) / max_value_);
        rx(double(js_->axis_[2]) / max_value_);
        ry(-double(js_->axis_[3]) / max_value_);
    }
private:
	std::unique_ptr<Joystick> js_;
	int max_value_;
};