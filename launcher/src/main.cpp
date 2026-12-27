#include <algorithm>
#include "launcher.h"
#include "ui.h"
#include <imgui.h>
#include <raylib.h>
#include <rlImGui.h>

#include <cstdlib>
#include <filesystem>
#include <initializer_list>

// The first of these system fonts that exists, or `fallback`.
static ImFont *loadFont(std::initializer_list<const char *> candidates, ImFont *fallback)
{
    for (const char *c : candidates)
        if (std::filesystem::exists(c))
            if (ImFont *f = ImGui::GetIO().Fonts->AddFontFromFileTTF(c)) return f;
    return fallback;
}

extern float rlImGuiUiScale;

int main()
{
    // LAUNCHER_SIZE=WxH and LAUNCHER_SHOT=<file.png>: a hidden window of that size, captured after a second (or
    // LAUNCHER_FRAMES frames), then closed: layout checks without touching the screen.
    const char *shot = std::getenv("LAUNCHER_SHOT");
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | (shot ? FLAG_WINDOW_HIDDEN : 0));
    InitWindow(1180, 760, "Silent Hill Origins — Launcher");
    // The layout is designed for 1180x760; a smaller window shows the same layout scaled down (rlImGuiUiScale).
    // The first window fits the screen it opens on (notebooks at 1366x768, or with the system scale at 125-150%).
    {
        const int monitor = GetCurrentMonitor();
        const int mw = GetMonitorWidth(monitor), mh = GetMonitorHeight(monitor);
        if (mw > 0 && mh > 0 && (mw < 1180 + 40 || mh < 760 + 80))
        {
            const float fit = std::min((mw - 40) / 1180.0f, (mh - 80) / 760.0f);
            const int w = int(1180 * fit), h = int(760 * fit);
            SetWindowSize(w, h);
            SetWindowPosition((mw - w) / 2, (mh - h) / 2);
        }
    }
    SetWindowMinSize(640, 412);
    if (const char *size = std::getenv("LAUNCHER_SIZE"))
    {
        int w = 0, h = 0;
        if (std::sscanf(size, "%dx%d", &w, &h) == 2 && w > 0 && h > 0)
        {
            SetWindowMinSize(1, 1);
            SetWindowSize(w, h);
        }
    }
    int frame = 0;
    const char *frames = std::getenv("LAUNCHER_FRAMES");
    const int shotFrame = frames ? std::max(1, std::atoi(frames)) : 60;
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    rlImGuiBeginInitImGui();
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr;
    // Sizes are chosen where text is drawn; rlImGui passes the pixel density, so they are the same at any system scale.
    ImFont *body = loadFont({"/System/Library/Fonts/SFNS.ttf", "/System/Library/Fonts/Helvetica.ttc",
                             "C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf",
                             "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf", "/usr/share/fonts/noto/NotoSans-Regular.ttf",
                             "/usr/share/fonts/TTF/DejaVuSans.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"}, nullptr);
    if (!body) body = io.Fonts->AddFontDefault();
    ImFont *strong = loadFont({"C:/Windows/Fonts/seguisb.ttf", "C:/Windows/Fonts/arialbd.ttf",
                               "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
                               "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf", "/usr/share/fonts/noto/NotoSans-Bold.ttf",
                               "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"}, body);
    ImFont *display = loadFont({"C:/Windows/Fonts/georgia.ttf", "/System/Library/Fonts/Supplemental/Georgia.ttf",
                                "/usr/share/fonts/truetype/noto/NotoSerif-Regular.ttf", "/usr/share/fonts/noto/NotoSerif-Regular.ttf",
                                "/usr/share/fonts/TTF/DejaVuSerif.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf"}, body);
    io.FontDefault = body;
    rlImGuiEndInitImGui();
    ui::applyTheme(strong, display);

    launcher::App app;
    ui::loadIcons(app.root);
    ui::State st;
    if (const char *pg = std::getenv("LAUNCHER_PAGE")) st.page = std::atoi(pg);
    double lastDrawn = 0.0;
    while (!WindowShouldClose())
    {
        if (IsFileDropped())
        {
            FilePathList f = LoadDroppedFiles();
            if (f.count > 0) ui::onFileDropped(app, st, f.paths[0]);
            UnloadDroppedFiles(f);
        }
        const bool playing = app.running();  // refreshes the status when the game exits
        // The graphics card belongs to the game: with it open, or with this window behind another, the picture is drawn a
        // few times a second instead of sixty, unless the mouse is on it.
        const bool resting = !shot && (playing || !IsWindowFocused() || IsWindowMinimized());
        const bool touched = IsWindowResized() || (IsCursorOnScreen() && (GetMouseDelta().x != 0.0f || GetMouseDelta().y != 0.0f || GetMouseWheelMove() != 0.0f)) ||
                             IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
        if (resting && (IsWindowMinimized() || !touched) && GetTime() - lastDrawn < 0.5)
        {
            WaitTime(0.03);
            PollInputEvents();
            continue;
        }
        lastDrawn = GetTime();
        BeginDrawing();
        ClearBackground({13, 14, 16, 255});
        rlImGuiUiScale = std::clamp(std::min(GetScreenWidth() / 1180.0f, GetScreenHeight() / 760.0f), 0.5f, 1.0f);
        rlImGuiBegin();
        ui::draw(app, st, GetScreenWidth() / rlImGuiUiScale, GetScreenHeight() / rlImGuiUiScale);
        rlImGuiEnd();
        EndDrawing();
        if (shot && ++frame == shotFrame)
        {
            TakeScreenshot(shot);
            break;
        }
    }
    app.save();
    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
