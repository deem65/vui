#pragma once

#include "vui.h"

void VUI::apply_theme() {
    auto& style = ctx->style;

    const nk_color panel = nk_rgb(19, 18, 27);

    style.window.rounding = 0.0f;
    style.window.background = panel;
    style.window.fixed_background = nk_style_item_color(panel);
    style.window.border_color = nk_rgb(80, 73, 100);
    style.window.border = 1.0f;
    style.window.spacing = nk_vec2(8, 8);
    style.window.padding = nk_vec2(14 * scale, 14 * scale);
    style.window.group_padding = nk_vec2(10 * scale, 10 * scale);
    style.window.spacing = nk_vec2(8 * scale, 8 * scale);


    auto& header = style.window.header;
    const nk_color header_bg = nk_rgb(30, 27, 43);

    header.normal = nk_style_item_color(header_bg);
    header.hover = nk_style_item_color(header_bg);
    header.active = nk_style_item_color(header_bg);
    header.label_normal = nk_rgb(227, 221, 235);

    auto& button = style.button;

    button.normal = nk_style_item_color(nk_rgb(41, 38, 52));
    button.hover = nk_style_item_color(nk_rgb(64, 56, 79));
    button.active = nk_style_item_color(nk_rgb(96, 81, 116));

    button.text_normal = nk_rgb(227, 221, 235);
    button.text_hover = nk_rgb(227, 221, 235);
    button.text_active = nk_rgb(255, 255, 255);

    button.border = 1.0f;
    button.border_color = nk_rgb(100, 85, 125);
    button.rounding = 5.0f;

    style.text.color = nk_rgb(205, 198, 219);

    style.button.padding = nk_vec2(10 * scale, 6 * scale);
    style.button.rounding = 5 * scale;
    style.button.border = 1 * scale;

    style.checkbox.padding = nk_vec2(4 * scale, 4 * scale);
    style.checkbox.spacing = 5 * scale;

    style.slider.cursor_size = nk_vec2(16 * scale, 16 * scale);
    style.slider.bar_height = 6 * scale;

    const nk_color black = nk_rgb(0, 0, 0);
    const nk_style_item black_style = nk_style_item_color(black);
    style.edit.rounding = 10 * scale;
    style.edit.normal = black_style;
    style.edit.hover = black_style;
    style.edit.active = black_style;
    style.edit.border_color = black;
}

bool VUI::init() {
    if (D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0,
        D3D11_SDK_VERSION, &sd, &swap_chain, &device, nullptr, &immediate) < 0)
        return false;

    if (swap_chain->GetBuffer(0, IID_PPV_ARGS(&back_buffer)) < 0)
        return false;

    if (device->CreateRenderTargetView(back_buffer.Get(), nullptr, &rtv) < 0)
        return false;

    RECT rect{};
    GetClientRect(window, &rect);

    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    ctx = nk_d3d11_init(device.Get(), width, height, 512 * 1024, 128 * 1024);

    if (!ctx)
        return false;

    nk_font_atlas* atlas{};

    nk_d3d11_font_stash_begin(&atlas);

    normal_font = nk_font_atlas_add_from_file(atlas, "assets/fonts/gara.ttf", 20.0f * scale, nullptr);
    title_font = nk_font_atlas_add_from_file(atlas, "assets/fonts/evanescent.ttf", 120.0f * scale, nullptr);
    terminal_font = nk_font_atlas_add_from_file(atlas, "assets/fonts/jettbrains-mono.ttf", 20.0f * scale, nullptr);

    if (!normal_font || !terminal_font || !title_font)
        return false;

    nk_d3d11_font_stash_end();

    nk_style_set_font(ctx, &normal_font->handle);

    apply_theme();

    init_success = true;
    return true;
}

void VUI::input_start() const {
    nk_input_begin(ctx);
}

void VUI::input_end() const {
    nk_input_end(ctx);
}

void VUI::bind() const {
    immediate->OMSetRenderTargets(1, rtv.GetAddressOf(), nullptr);
    immediate->ClearRenderTargetView(rtv.Get(), bg);
}

void VUI::render() const {
    nk_d3d11_render(immediate.Get(), NK_ANTI_ALIASING_ON);
}

void VUI::layout() {
    RECT rect{};
    GetClientRect(window, &rect);

    float width = static_cast<float>(rect.right - rect.left);
    float height = static_cast<float>(rect.bottom - rect.top);

    if (nk_begin(ctx, "Vimure", nk_rect(0, 0, width, height), ctx_flags)) {
        nk_layout_row_dynamic(ctx, height, 2);

        if (nk_group_begin(ctx, "Vimure", ctx_flags)) {
            nk_style_push_font(ctx, &title_font->handle);

            nk_layout_row_dynamic(ctx, title_font->handle.height + 12 * scale, 1);
            nk_label(ctx, "Vimure", NK_TEXT_CENTERED);

            nk_style_pop_font(ctx);

            nk_layout_row_dynamic(ctx, 30 * scale, 1);

            nk_checkbox_label(ctx, "Capture Video", &(settings->video));
            nk_checkbox_label(ctx, "Capture Audio", &(settings->audio));

            nk_labelf(ctx, NK_TEXT_LEFT, "Frame Rate (%d FPS)", settings->fps);
            nk_slider_int(ctx, 30, &(settings->fps), 144, 1);

            nk_labelf(ctx, NK_TEXT_LEFT, "Duration (%ds)", settings->duration);
            nk_slider_int(ctx, 10, &(settings->duration), 600, 1);

            nk_label(ctx, "Resolution", NK_TEXT_LEFT);
            res_selected = nk_combo(ctx, resolutions, 4, res_selected, 25 * scale, nk_vec2(200, 150));

            nk_label(ctx, "Start/Stop", NK_TEXT_LEFT);
            
            if (nk_button_label(ctx, "Start")) {
                cter << "< start triggered\n";
                cter.flush();
            }

            nk_style_button stop = ctx->style.button;

            stop.normal = nk_style_item_color(nk_rgb(95, 35, 45));
            stop.hover = nk_style_item_color(nk_rgb(130, 45, 60));
            stop.active = nk_style_item_color(nk_rgb(165, 55, 70));

            if (nk_button_label_styled(ctx, &stop, "Stop")) {
                cter << "< stop triggered\n";
                cter.flush();
            }

            nk_group_end(ctx);
        }
        if (nk_group_begin(ctx, "Terminal", ctx_flags)) {
            char prev_tinput[sizeof(tinput)];
            strcpy_s(prev_tinput, sizeof(prev_tinput), tinput);

            nk_style_push_font(ctx, &title_font->handle);

            nk_layout_row_dynamic(ctx, title_font->handle.height + 12 * scale, 1);
            nk_label(ctx, "Terminal", NK_TEXT_CENTERED);

            nk_style_pop_font(ctx);

            nk_style_push_font(ctx, &terminal_font->handle);
            nk_layout_row_dynamic(ctx, 350 * scale, 1);
            nk_edit_string_zero_terminated(ctx, NK_EDIT_BOX | NK_EDIT_READ_ONLY, toutput, sizeof(toutput), nk_filter_default);

            nk_layout_row_dynamic(ctx, 30 * scale, 1);

            if (tinput_focus)
                nk_edit_focus(ctx, NK_EDIT_ALWAYS_INSERT_MODE);

            nk_flags tinput_events = nk_edit_string_zero_terminated(ctx, NK_EDIT_FIELD | NK_EDIT_SIG_ENTER, tinput, sizeof(tinput), nk_filter_default);

            if (tinput_events & NK_EDIT_ACTIVE) {
                auto& edit = ctx->current->edit;

                if (tinput[0] != '>' || tinput[1] != ' ') {
                    strcpy_s(tinput, sizeof(tinput), prev_tinput);
                }

                if (edit.cursor < 2)
                    edit.cursor = 2;

                if (edit.sel_start < 2)
                    edit.sel_start = 2;

                if (edit.sel_end < 2)
                    edit.sel_end = 2;

                if (tinput_events & NK_EDIT_COMMITTED) {
                    cter << tinput << '\n';
                    cter.flush();

                    terminal.forward(terminal.parse(tinput));

                    tinput[0] = NULL;
                    strcat_s(tinput, sizeof(tinput), "> ");
                    edit.cursor = edit.sel_start = edit.sel_end = 2;
                }
            }
            nk_style_pop_font(ctx);
            nk_group_end(ctx);
        }
    }

    nk_end(ctx);
}

bool VUI::present() const {
    return !(swap_chain->Present(1, 0) < 0);
}

VTerminal* VUI::get_terminal() {
    return &terminal;
}
