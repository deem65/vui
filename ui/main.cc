#include "vui.h"

int main() {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    VSettings settings{};
    settings.defualt();

    VWindow window{};
    if (!window.init())
        return 1;

    VUI ui{ window.get_handle(), &settings};
    if (!ui.init())
        return 1;

    cter << settings.system_prefix << "SUCCESS: UI" << std::endl;

    if (!ui.get_terminal()->connect_lua())
        return 1;
    

    cter << settings.system_prefix << "SUCCESS: Lua" << std::endl;
    window.show();
    cter << settings.system_prefix << "SUCCESS: Window" << std::endl;

    MSG msg{};

    while (exec) {
        ui.input_start();
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                exec = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        ui.input_end();

        if (!exec)
            break;

        ui.bind();
        ui.layout();
        ui.render();

        //cter << "> SUCCESS: RENDER" << std::endl;

        if (!ui.present())
            break;
    }
    return 0;
}
