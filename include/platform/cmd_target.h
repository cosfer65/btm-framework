#pragma once

#include <map>

// these are the same as the Windows message IDs for keyboard and mouse events, 
// but we define them here to avoid including windows.h in other files
#define BTM_KEYDOWN                      0x0100
#define BTM_KEYUP                        0x0101
#define BTM_COMMAND                      0x0111
#define BTM_VK_ESCAPE                    0x1B

#define BTM_MOUSEFIRST                   0x0200
#define BTM_MOUSEMOVE                    0x0200
#define BTM_LBUTTONDOWN                  0x0201
#define BTM_LBUTTONUP                    0x0202
#define BTM_LBUTTONDBLCLK                0x0203
#define BTM_RBUTTONDOWN                  0x0204
#define BTM_RBUTTONUP                    0x0205
#define BTM_RBUTTONDBLCLK                0x0206
#define BTM_MBUTTONDOWN                  0x0207
#define BTM_MBUTTONUP                    0x0208
#define BTM_MBUTTONDBLCLK                0x0209
#define BTM_MOUSEWHEEL                   0x020A
#define BTM_XBUTTONDOWN                  0x020B
#define BTM_XBUTTONUP                    0x020C
#define BTM_XBUTTONDBLCLK                0x020D
#define BTM_MOUSEHWHEEL                  0x020E
#define BTM_MOUSELAST                    0x020E

typedef int (*mouse_callback)(int x, int y, unsigned __int64 extra);
typedef int (*kbd_callback)(int msg_id, int keycode);
typedef int (*cmd_callback)(int cmd);
typedef std::pair<int, int> callback_id_t; // (message_id, command_id)

#define ON_COMMAND(obj, cmd_id, func) \
    btm::command_target::register_command_func(obj, cmd_id, static_cast<int (btm::command_target::*)(int)>(&func))

#define REGISTER_CMD_CALLBACK(cmd_id, func) \
    btm::platform::register_callback(callback_id_t(BTM_COMMAND,cmd_id), { .type = btm::platform::callback_reg::callback_type::menu_cmd, .callback_func = { .cmd_cb = func } })
#define REGISTER_MOUSE_CALLBACK(msg_id, func) \
    btm::platform::register_callback(callback_id_t(msg_id,0), { .type = btm::platform::callback_reg::callback_type::mouse_msg, .callback_func = { .mouse_cb = func } })
#define REGISTER_KBD_CALLBACK(msg_id, func) \
    btm::platform::register_callback(callback_id_t(msg_id,0), { .type = btm::platform::callback_reg::callback_type::kbd_msg, .callback_func = { .key_cb = func } })

namespace btm::platform {
    // automatically handle menu commands and messages by registering member functions of command_target-derived classes,
    // which allows for better organization of command handling logic within the relevant classes,
    // while still providing the flexibility to use standalone callbacks when needed
    class command_target;
    struct command_reg {
        int (command_target::* command_func)(int);
        command_target* obj;
    };
    typedef std::map<int, command_reg> command_map_t;

    class command_target {
        static command_map_t command_map;
    public:
        command_target();
        virtual ~command_target();

        static int register_command_func(command_target* obj, int cmd_id, int (command_target::* func)(int));
        static int onCommand(int cmd);
    };

    struct callback_reg {
        enum callback_type {
            menu_cmd,
            mouse_msg,
            kbd_msg
        } type;
        union {
            cmd_callback cmd_cb;
            mouse_callback mouse_cb;
            kbd_callback key_cb;
        } callback_func;
    };
    typedef std::map<callback_id_t, callback_reg> callback_map_t;

    void register_callback(callback_id_t id, callback_reg reg);
    callback_reg* get_callback(callback_id_t id);
    int invoke_cmd_callback(int id, int cmd);
    int invoke_mouse_callback(int id, int x, int y, unsigned __int64 extra);
    int invoke_kbd_callback(int id, int keycode);
}
