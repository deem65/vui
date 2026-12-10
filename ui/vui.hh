#pragma once
#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_IO
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT
#define COMPTR Microsoft::WRL::ComPtr;

#include "nuklear.h"

extern "C" {
#include "nuklear_d3d11.h"
}

#include <iostream>
#include <ostream>
#include <sstream>
#include <cstring>
#include <vector>
#include <string>
#include <span>
#include <array>

#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>
#include <dwmapi.h>

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "d3d11.lib")

using COMPTR

inline std::ostream cter{ nullptr };
inline bool exec = true;
inline constexpr float scale = 1.5f;


static LRESULT __stdcall window_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);


struct VPrompt {
    int argc{};
    std::vector<std::string> args{};
    std::string cmd{};
};


struct VSettings {
    int audio{};
    int video{};
    int fps{};
    int duration{};
    int bitrate{};

    std::string user_prefix{ "> " };
    std::string system_prefix{ "< " };

    void defualt();
};


class VWindow {
public:
    bool init();

    HWND get_handle() const noexcept;

    void show() const;

    bool valid() const noexcept;

private:
    HINSTANCE instance{ GetModuleHandleW(nullptr) };
    WNDCLASSW wc{};
    HWND h{};

    bool init_window();

    bool init_class();
};

struct lua_State;

class VTerminal : public std::stringbuf {
public:
    VTerminal() = delete;

    VTerminal(std::span<char> buffer) : buffer(buffer) {}

    VTerminal(const VTerminal&) = delete;

    VTerminal& operator=(const VTerminal&) = delete;

    VTerminal(VTerminal&&) = delete;

    VTerminal& operator=(VTerminal&&) = delete;

    ~VTerminal();

    int sync() override;

    bool connect_lua();

    bool forward(const VPrompt& tokens);

    VPrompt parse(std::string input);

private:
    std::string path{ "assets/scripts/terminal.lua" };
    std::span<char> buffer{};
    lua_State* L{};
};


class VUI {
public:
    VUI(HWND window, VSettings* settings) : window(window), settings(settings) {
        cter.rdbuf(&terminal);

        strcpy_s(tinput, sizeof(tinput), (settings->user_prefix).c_str());
        init_swapchain_desc();
    };

    ~VUI() {
        cter.flush();
        cter.rdbuf(nullptr);

        if (init_success)
            nk_d3d11_shutdown();
    }

    VUI() = delete;

    VUI(const VUI&) = delete;

    VUI& operator=(const VUI&) = delete;

    VUI(VUI&&) = delete;

    VUI& operator=(VUI&&) = delete;

    void apply_theme();

    bool init();

    void input_start() const;

    void input_end() const;

    void bind() const;

    void render() const;

    void layout();

    bool present() const;

    VTerminal* get_terminal();

private:
    char toutput[4096]{};
    char tinput[4096]{};

    nk_context* ctx{};

    ComPtr<ID3D11Device> device{};
    ComPtr<ID3D11DeviceContext> immediate{};
    ComPtr<ID3D11RenderTargetView> rtv{};
    ComPtr<ID3D11Texture2D> back_buffer{};
    ComPtr<IDXGISwapChain> swap_chain{};

    DXGI_SWAP_CHAIN_DESC sd{};

    HWND window{};

    UINT buffer_count{ 2 };

    VSettings* settings{};
    VTerminal terminal{ toutput };


    bool first_enter{ true };
    bool init_success{ false };
    bool tinput_focus{ true };
    int res_selected = 2;

    nk_font* normal_font;
    nk_font* title_font;
    nk_font* terminal_font;

    const char* resolutions[4] = { "1280x720", "1920x1080", "2560x1440", "3840x2160" };
    const int ctx_flags{ NK_WINDOW_NO_SCROLLBAR };
    const float bg[4]{ 0.1f, 0.2f, 0.3f, 1.0f };

    void init_swapchain_desc() {
        sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        sd.SampleDesc.Count = 1;
        sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sd.BufferCount = this->buffer_count;
        sd.OutputWindow = this->window;
        sd.Windowed = TRUE;
        sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    }
};