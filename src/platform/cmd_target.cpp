#include "cmd_target.h"

namespace btm::platform {
    command_target::command_target() {}
    command_target::~command_target() {}

    int command_target::register_command_func(command_target* obj, int cmd_id, int (command_target::* func)(int)) {
        command_map[cmd_id] = { func, obj };
        return 0;
    }

    int command_target::onCommand(int cmd) {
        auto it = command_map.find(cmd);
        if (it != command_map.end()) {
            const command_reg& reg = it->second;
            return (reg.obj->*(reg.command_func))(cmd);
        }
        return 0; // command not found
    }
    command_map_t command_target::command_map;
    static callback_map_t callback_map;

    void register_callback(callback_id_t id, callback_reg reg) {
        callback_map[id] = reg;
    }
    callback_reg* get_callback(callback_id_t id) {
        auto it = callback_map.find(id);
        if (it != callback_map.end()) {
            return &it->second;
        }
        return nullptr; // not found
    }
    int invoke_cmd_callback(int id, int cmd) {
        auto reg = get_callback(callback_id_t(BTM_COMMAND, id));
        if (reg) {
            if (reg->callback_func.cmd_cb) {
                reg->callback_func.cmd_cb(cmd);
                return 1; // handled
            }
        }
        return 0; // not handled
    }
    int invoke_mouse_callback(int id, int x, int y, unsigned __int64 extra) {
        auto reg = get_callback(callback_id_t(id, 0));
        if (reg) {
            if (reg->callback_func.mouse_cb) {
                reg->callback_func.mouse_cb(x, y, extra);
                return 1; // handled
            }
        }
        return 0; // not handled
    }
    // id = WM_KEYDOWN or WM_KEYUP, keycode = wParam
    int invoke_kbd_callback(int id, int keycode) {
        auto reg = get_callback(callback_id_t(id, 0));
        if (reg) {
            if (reg->callback_func.key_cb) {
                reg->callback_func.key_cb(id, keycode);
                return 1; // handled
            }
        }
        return 0; // not handled
    }
}