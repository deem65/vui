#include "vui.h"

int main() {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    VSettings vs{};
    vs.defualt();

    VWindow vw{};
    if (!vw.init())
        return 1;

    VUI ui{ vw.get_handle(), &vs};
    if (!ui.init())
        return 1;

    cter << vs.system_prefix << "SUCCESS: UI" << std::endl;
    vw.show();
    cter << vs.system_prefix << "SUCCESS: Window" << std::endl;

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
