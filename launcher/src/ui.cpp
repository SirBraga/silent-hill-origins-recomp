#include "ui.h"
#include "i18n.h"
#include <imgui.h>
#include <raylib.h>
#include <rlImGui.h>

#include <filesystem>
#include <map>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>

using namespace launcher;

namespace ui
{
    namespace
    {
        constexpr ImU32 kAccent = IM_COL32(196, 44, 38, 255);  // the main action and the current page, nothing else
        constexpr ImU32 kAccentHover = IM_COL32(214, 60, 52, 255);
        constexpr ImU32 kAccentPress = IM_COL32(164, 34, 30, 255);
        constexpr ImU32 kAccentDim = IM_COL32(196, 44, 38, 90);
        constexpr ImU32 kBack = IM_COL32(13, 14, 16, 255);
        constexpr ImU32 kRail = IM_COL32(9, 10, 11, 255);
        constexpr ImU32 kPanel = IM_COL32(21, 23, 26, 255);
        constexpr ImU32 kRaised = IM_COL32(33, 35, 39, 255);
        constexpr ImU32 kLine = IM_COL32(39, 41, 46, 255);
        constexpr ImU32 kEdge = IM_COL32(58, 61, 67, 255);
        constexpr ImU32 kSelected = IM_COL32(70, 74, 81, 255);
        constexpr ImU32 kDim = IM_COL32(150, 153, 160, 255);
        constexpr ImU32 kText = IM_COL32(233, 234, 236, 255);
        constexpr ImU32 kOk = IM_COL32(110, 190, 130, 255);
        constexpr ImU32 kWarn = IM_COL32(228, 168, 76, 255);
        constexpr float kBody = 19, kSmall = 17, kSliderW = 300;

        ImFont *g_strong = nullptr, *g_display = nullptr;
        Texture2D g_fog{};
        std::map<std::string, Texture2D> g_icons;  // keyed by action id (Kenney Input Prompts, CC0)

        ImVec4 C(ImU32 c) { return ImGui::ColorConvertU32ToFloat4(c); }

        // ---- animation helpers: values chase their target with an exponential ease (frame-rate independent)
        std::map<ImGuiID, float> g_anim;
        float anim(ImGuiID id, float target, float speed = 16.0f)
        {
            float &v = g_anim.try_emplace(id, target).first->second;
            v += (target - v) * (1.0f - std::exp(-speed * ImGui::GetIO().DeltaTime));
            if (std::fabs(target - v) < 0.002f) v = target;
            return v;
        }
        ImU32 mix(ImU32 a, ImU32 b, float t)
        {
            t = std::clamp(t, 0.0f, 1.0f);
            auto ch = [&](int s) { return (ImU32)(((a >> s) & 0xFF) + ((int)((b >> s) & 0xFF) - (int)((a >> s) & 0xFF)) * t); };
            return ch(IM_COL32_R_SHIFT) << IM_COL32_R_SHIFT | ch(IM_COL32_G_SHIFT) << IM_COL32_G_SHIFT |
                   ch(IM_COL32_B_SHIFT) << IM_COL32_B_SHIFT | ch(IM_COL32_A_SHIFT) << IM_COL32_A_SHIFT;
        }
        ImU32 F(ImU32 c) { return ImGui::GetColorU32(c); }  // applies the current style Alpha (page fade)
        bool g_launchAfterExtract = false; // JOGAR pressed before the disc was extracted: start once it is

        std::string pickFile()
        {
            std::string cmd;
#if defined(__APPLE__)
            cmd = std::string("osascript -e 'POSIX path of (choose file with prompt \"") + tr("Escolha a ISO do Silent Hill Origins") + "\")' 2>/dev/null";
#elif defined(_WIN32)
            cmd = std::string("powershell -NoProfile -Command \"Add-Type -AssemblyName System.Windows.Forms;"
                  "$d=New-Object System.Windows.Forms.OpenFileDialog;$d.Filter='ISO|*.iso;*.bin;*.img|") + tr("Todos") + "|*.*';"
                  "if($d.ShowDialog() -eq 'OK'){$d.FileName}\"";
#else
            cmd = std::string("zenity --file-selection --title='") + tr("Escolha a ISO do Silent Hill Origins") + "' 2>/dev/null || kdialog --getopenfilename 2>/dev/null";
#endif
#if defined(_WIN32)
            FILE *p = _popen(cmd.c_str(), "r");
#else
            FILE *p = popen(cmd.c_str(), "r");
#endif
            if (!p) return "";
            char buf[2048] = {0};
            std::string out;
            while (std::fgets(buf, sizeof buf, p)) out += buf;
#if defined(_WIN32)
            _pclose(p);
#else
            pclose(p);
#endif
            while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
            return out;
        }
        void textAt(ImDrawList *dl, ImFont *font, float size, ImVec2 p, ImU32 col, const char *text, float wrap = 0.0f)
        {
            dl->AddText(font ? font : ImGui::GetFont(), size, p, F(col), text, nullptr, wrap);
        }
        ImVec2 textSize(ImFont *font, float size, const char *text, float wrap = 0.0f)
        {
            return (font ? font : ImGui::GetFont())->CalcTextSizeA(size, FLT_MAX, wrap, text);
        }

        // Sections: a small heading above a panel of rows.
        void beginCard(const char *id, const char *title)
        {
            if (title && *title)
            {
                ImGui::PushFont(g_strong, kSmall);
                ImGui::PushStyleColor(ImGuiCol_Text, C(kDim));
                ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 2);
                ImGui::TextUnformatted(tr(title));
                ImGui::PopStyleColor();
                ImGui::PopFont();
            }
            ImGui::PushStyleColor(ImGuiCol_ChildBg, C(kPanel));
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {20, 6});
            ImGui::BeginChild(id, {0, 0}, ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor();
        }
        void endCard()
        {
            ImGui::Dummy({0, 0});  // counts the spacing after the last row, so the panel ends as far from it as it starts
            ImGui::EndChild();
            ImGui::Dummy({0, 14});
        }

        // One row: label (and hint below it) on the left; the cursor is left where a control of controlW x controlH
        // goes, right-aligned and centred. rowEnd() moves on to the next row.
        struct { float x, y, h; } g_row;
        void rowLabel(const char *label, const char *hint = nullptr, float controlW = 0, float controlH = 0)
        {
            const ImVec2 local = ImGui::GetCursorPos(), p = ImGui::GetCursorScreenPos();
            const float right = ImGui::GetContentRegionMax().x;
            g_row = {local.x, local.y, hint ? 62.0f : 48.0f};
            ImDrawList *dl = ImGui::GetWindowDrawList();
            if (hint)
            {
                textAt(dl, nullptr, kBody, {p.x, p.y + 11}, kText, tr(label));
                textAt(dl, nullptr, kSmall, {p.x, p.y + 33}, kDim, tr(hint));
            }
            else
                textAt(dl, nullptr, kBody, {p.x, p.y + (g_row.h - kBody) / 2}, kText, tr(label));
            ImGui::SetCursorPos({right - controlW, local.y + (g_row.h - controlH) / 2});
        }
        void rowEnd()
        {
            ImGui::SetCursorPos({g_row.x, g_row.y + g_row.h - ImGui::GetStyle().ItemSpacing.y});
            ImGui::Dummy({0, 0});
        }
        // A row whose control is only text.
        void rowValue(const char *value, ImU32 col = kDim)
        {
            const ImVec2 ts = ImGui::CalcTextSize(value);
            ImGui::SetCursorPos({ImGui::GetCursorPosX() - ts.x, ImGui::GetCursorPosY() - ts.y / 2});
            ImGui::PushStyleColor(ImGuiCol_Text, C(col));
            ImGui::TextUnformatted(value);
            ImGui::PopStyleColor();
            rowEnd();
        }
        void separator()
        {
            const ImVec2 p = ImGui::GetCursorScreenPos();
            ImGui::GetWindowDrawList()->AddLine(p, {p.x + ImGui::GetContentRegionAvail().x, p.y}, F(kLine));
        }

        bool toggle(const char *id, bool *v)
        {
            const float h = 24, w = 44;
            ImDrawList *dl = ImGui::GetWindowDrawList();
            const ImVec2 p = ImGui::GetCursorScreenPos();
            const bool hit = ImGui::InvisibleButton(id, {w, h});
            if (hit) *v = !*v;
            const bool hov = ImGui::IsItemHovered();
            const ImGuiID gid = ImGui::GetID(id);
            const float t = anim(gid, *v ? 1.0f : 0.0f, 18.0f);
            const float hv = anim(gid + 1, hov ? 1.0f : 0.0f, 20.0f);
            dl->AddRectFilled(p, {p.x + w, p.y + h}, F(mix(mix(kRaised, kLine, hv), kText, t)), h / 2);
            dl->AddRect(p, {p.x + w, p.y + h}, F(mix(kEdge, kText, t)), h / 2);
            const float kx = p.x + h / 2 + (w - h) * t;
            dl->AddCircleFilled({kx, p.y + h / 2}, h / 2 - 5, F(mix(kDim, kBack, t)));
            return hit;
        }

        bool toggleRow(const char *label, const char *hint, bool *v)
        {
            rowLabel(label, hint, 44, 24);
            ImGui::PushID(label);
            const bool r = toggle("t", v);
            ImGui::PopID();
            rowEnd();
            return r;
        }

        // Slider with the value written beside the track, never under the knob.
        void slider(const char *id, float *v, float lo, float hi, const char *format)
        {
            const float w = kSliderW, h = 32, valueW = 56, trackW = w - valueW;
            ImDrawList *dl = ImGui::GetWindowDrawList();
            const ImVec2 p = ImGui::GetCursorScreenPos();
            char value[32];
            ImGui::InvisibleButton(id, {trackW, h});
            const bool held = ImGui::IsItemActive(), hov = ImGui::IsItemHovered();
            const float r = 8, x0 = p.x + r, x1 = p.x + trackW - r, cy = p.y + h / 2;
            if (held)
            {
                const float at = std::clamp((ImGui::GetIO().MousePos.x - x0) / (x1 - x0), 0.0f, 1.0f);
                *v = std::round((lo + (hi - lo) * at) * 100.0f) / 100.0f;
            }
            const float t = std::clamp((*v - lo) / (hi - lo), 0.0f, 1.0f), kx = x0 + (x1 - x0) * t;
            const float hv = anim(ImGui::GetID(id), hov || held ? 1.0f : 0.0f, 20.0f);
            dl->AddRectFilled({x0, cy - 2}, {x1, cy + 2}, F(kEdge), 2);
            dl->AddRectFilled({x0, cy - 2}, {kx, cy + 2}, F(kText), 2);
            dl->AddCircleFilled({kx, cy}, r - 1 + hv, F(kText));
            std::snprintf(value, sizeof value, format, *v);
            const ImVec2 ts = ImGui::CalcTextSize(value);
            textAt(dl, nullptr, kBody, {p.x + w - ts.x, cy - ts.y / 2}, kText, value);
        }
        void sliderRow(const char *label, const char *hint, const char *id, float *v, float lo, float hi, const char *format)
        {
            rowLabel(label, hint, kSliderW, 32);
            slider(id, v, lo, hi, format);
            rowEnd();
        }

        bool segmented(const char *id, const char *const *items, int n, int *sel, float w)
        {
            bool changed = false;
            ImDrawList *dl = ImGui::GetWindowDrawList();
            const float segW = w / n, h = 34;
            const ImVec2 p = ImGui::GetCursorScreenPos();
            dl->AddRectFilled(p, {p.x + w, p.y + h}, F(kRaised), 7);
            ImGui::PushID(id);
            const float hx = anim(ImGui::GetID("hl"), segW * (float)*sel, 18.0f);  // slides to the selected segment
            dl->AddRectFilled({p.x + hx + 3, p.y + 3}, {p.x + hx + segW - 3, p.y + h - 3}, F(kSelected), 5);
            for (int i = 0; i < n; ++i)
            {
                ImGui::SetCursorScreenPos({p.x + segW * i, p.y});
                ImGui::PushID(i);
                if (ImGui::InvisibleButton("s", {segW, h})) { *sel = i; changed = true; }
                const float hv = anim(ImGui::GetID("h"), ImGui::IsItemHovered() || *sel == i ? 1.0f : 0.0f, 20.0f);
                ImGui::PopID();
                const ImVec2 ts = ImGui::CalcTextSize(tr(items[i]));
                textAt(dl, nullptr, kBody, {p.x + segW * i + (segW - ts.x) / 2, p.y + (h - ts.y) / 2}, mix(kDim, kText, hv), tr(items[i]));
            }
            ImGui::PopID();
            return changed;
        }

        // The one coloured button of the screen.
        bool primaryButton(const char *id, const char *label, ImVec2 size, float fontSize, bool quiet = false)
        {
            ImDrawList *dl = ImGui::GetWindowDrawList();
            const ImVec2 p = ImGui::GetCursorScreenPos();
            const bool hit = ImGui::InvisibleButton(id, size);
            const float hv = anim(ImGui::GetID(id), ImGui::IsItemHovered() ? 1.0f : 0.0f, 18.0f);
            const ImU32 rest = quiet ? kRaised : kAccent, over = quiet ? kSelected : kAccentHover;
            const ImU32 fill = ImGui::IsItemActive() ? (quiet ? kLine : kAccentPress) : mix(rest, over, hv);
            dl->AddRectFilled(p, {p.x + size.x, p.y + size.y}, F(fill), 8);
            const ImVec2 ts = textSize(g_strong, fontSize, label);
            textAt(dl, g_strong, fontSize, {p.x + (size.x - ts.x) / 2, p.y + (size.y - ts.y) / 2}, kText, label);
            return hit;
        }

        // The launcher's own language; the game's is on the advanced page. Each name is written in its language.
        void languageSelector(App &app, float w)
        {
            static const char *names[] = {"Português", "English"};
            int sel = language() == Language::English ? 1 : 0;
            if (segmented("uilang", names, 2, &sel, w))
                app.setUiLanguage(sel ? Language::English : Language::Portuguese);
        }

        void goTo(State &st, int page)
        {
            if (st.page == page) return;
            st.page = page;
            st.pageT = 0.0f;
            st.capAction = -1;
        }

        void browseIso(App &app, State &st)
        {
            const std::string p = pickFile();
            if (!p.empty()) onFileDropped(app, st, p);
        }

        // ------------------------------------------------------------------ pages

        // The cover behind the play page: a road going into the fog. All of it is drawn here (no game art).
        void drawCover(ImVec2 a, ImVec2 b)
        {
            ImDrawList *dl = ImGui::GetWindowDrawList();
            const float w = b.x - a.x, h = b.y - a.y, t = (float)GetTime();
            const float horizon = a.y + h * 0.46f, vx = a.x + w * 0.74f;
            const ImDrawListFlags flags = dl->Flags;
            dl->Flags &= ~ImDrawListFlags_AntiAliasedFill;  // strips side by side: no seams
            dl->PushClipRect(a, b, true);
            const ImU32 sky = IM_COL32(58, 63, 66, 255), low = IM_COL32(17, 18, 20, 255);
            dl->AddRectFilledMultiColor(a, {b.x, horizon}, kBack, sky, sky, IM_COL32(30, 33, 35, 255));
            dl->AddRectFilledMultiColor({a.x, horizon}, b, IM_COL32(30, 33, 35, 255), sky, low, low);
            const float left = a.x + w * 0.10f, right = a.x + w * 1.22f;
            for (int i = 0; i < 40; ++i)  // the asphalt, dissolving into the fog towards the horizon
            {
                const float k0 = i / 40.0f, k1 = (i + 1) / 40.0f, y0 = horizon + (b.y - horizon) * k0, y1 = horizon + (b.y - horizon) * k1;
                const auto edge = [&](float side, float k) { return vx + (side - vx) * k; };
                const int alpha = (int)(190.0f * std::clamp((k0 - 0.06f) / 0.75f, 0.0f, 1.0f));
                dl->AddQuadFilled({edge(left, k0), y0}, {edge(right, k0), y0}, {edge(right, k1), y1}, {edge(left, k1), y1}, IM_COL32(12, 13, 14, alpha));
            }
            for (int i = 0; i < 9; ++i)  // lane marks: evenly spaced on the ground, so 1/z on the screen
            {
                const float z0 = 1.0f + i * 0.85f, z1 = z0 + 0.38f;
                const auto at = [&](float z, float side) {
                    const float k = 1.0f / z, cx = vx + ((left + right) / 2 - vx) * k;
                    return ImVec2(cx + side * w * 0.011f * k, horizon + (b.y - horizon) * k);
                };
                const ImVec2 q[] = {at(z0, -1), at(z0, 1), at(z1, 1), at(z1, -1)};
                dl->AddConvexPolyFilled(q, 4, IM_COL32(196, 188, 160, (int)(120.0f / (1.0f + i * 0.9f))));
            }
            dl->Flags = flags;
            if (g_fog.id)
            {
                const ImTextureRef fog{ImTextureID(g_fog.id)};
                const auto layer = [&](float y0, float y1, float scale, float speed, float v, ImU32 col) {
                    const float u = t * speed, uw = w / (512.0f * scale), vh = (y1 - y0) / (512.0f * scale);
                    dl->AddImage(fog, {a.x, y0}, {b.x, y1}, {u, v}, {u + uw, v + vh}, col);
                };
                layer(a.y, b.y, 2.6f, 0.0060f, 0.10f, IM_COL32(170, 180, 184, 90));
                layer(a.y, b.y, 1.5f, -0.0095f, 0.55f, IM_COL32(190, 198, 200, 60));
            }
            // the texts stand on the darker left side
            const ImU32 dark = IM_COL32(13, 14, 16, 235), none = IM_COL32(13, 14, 16, 0);
            dl->AddRectFilledMultiColor(a, {a.x + w * 0.85f, b.y}, dark, none, none, dark);
            dl->AddRectFilledMultiColor({a.x, b.y - h * 0.30f}, b, none, none, IM_COL32(13, 14, 16, 200), IM_COL32(13, 14, 16, 200));
            dl->PopClipRect();
        }

        bool chip(const char *id, const std::string &text)
        {
            const float h = 32;
            const ImVec2 ts = ImGui::CalcTextSize(text.c_str()), p = ImGui::GetCursorScreenPos();
            const float w = ts.x + 26;
            const bool hit = ImGui::InvisibleButton(id, {w, h});
            const float hv = anim(ImGui::GetID(id), ImGui::IsItemHovered() ? 1.0f : 0.0f, 20.0f);
            ImDrawList *dl = ImGui::GetWindowDrawList();
            dl->AddRectFilled(p, {p.x + w, p.y + h}, F(IM_COL32(255, 255, 255, (int)(14 + 18 * hv))), 6);
            textAt(dl, nullptr, kBody, {p.x + 13, p.y + (h - ts.y) / 2}, mix(IM_COL32(190, 192, 196, 255), kText, hv), text.c_str());
            ImGui::SameLine(0, 8);
            return hit;
        }

        void pagePlay(App &app, State &st, float w, float h)
        {
            const ImVec2 origin = ImGui::GetCursorScreenPos();
            drawCover(origin, {origin.x + w, origin.y + h});
            const float x = 56, wrap = std::min(w - 2 * x, 620.0f);
            ImDrawList *dl = ImGui::GetWindowDrawList();

            ImGui::SetCursorPos({w - 28 - 220, 28});
            languageSelector(app, 220);

            const bool running = app.running();
            const bool ready = running || app.discReady();
            const float titleSize = 104;
            const float titleY = h - 392;
            textAt(dl, g_display, titleSize, {origin.x + x - 4, origin.y + titleY}, kText, "Silent Hill");
            textAt(dl, g_display, 52, {origin.x + x, origin.y + titleY + titleSize - 2}, IM_COL32(190, 192, 196, 255), "Origins");

            const float lineY = titleY + 186, buttonY = h - 160, noteY = h - 72;
            const auto line = [&](ImU32 dot, const std::string &text, bool pulse = false) {
                const ImVec2 c{origin.x + x + 5, origin.y + lineY + kBody / 2 + 1};
                dl->AddCircleFilled(c, 4, F(dot));
                if (pulse) dl->AddCircle(c, 5 + 3 * (0.5f + 0.5f * std::sin((float)GetTime() * 4)), F(IM_COL32(110, 190, 130, 110)), 0, 1.5f);
                textAt(dl, nullptr, kBody, {origin.x + x + 20, origin.y + lineY}, kText, text.c_str(), wrap - 20);
            };
            const auto note = [&](const char *text) {
                textAt(dl, nullptr, kBody, {origin.x + x, origin.y + noteY}, kDim, text, wrap);
            };
            const ImVec2 big{232, 60};

            if (app.extracting)
            {
                const float at = (float)app.extractProgress.load();
                char percent[16];
                std::snprintf(percent, sizeof percent, "%d%%", int(at * 100.0f));
                const ImVec2 ts = textSize(g_strong, kBody, percent);
                textAt(dl, nullptr, kBody, {origin.x + x, origin.y + lineY}, kText, tr("Extraindo os arquivos do disco"));
                textAt(dl, g_strong, kBody, {origin.x + x + 460 - ts.x, origin.y + lineY}, kText, percent);
                const float by = origin.y + lineY + 34;
                dl->AddRectFilled({origin.x + x, by}, {origin.x + x + 460, by + 6}, F(IM_COL32(255, 255, 255, 36)), 3);
                dl->AddRectFilled({origin.x + x, by}, {origin.x + x + std::max(6.0f, 460 * at), by + 6}, F(kAccent), 3);
                ImGui::SetCursorPos({x, buttonY + 18});
                toggle("autostart", &g_launchAfterExtract);
                textAt(dl, nullptr, kBody, {origin.x + x + 58, origin.y + buttonY + 20}, kText, tr("Abrir o jogo ao terminar"));
                note(tr("Só acontece na primeira vez. Depois a ISO não é mais necessária."));
                return;
            }

            if (!ready)
            {
                const IsoInfo info = app.inspectIso(app.s.iso);
                const std::string error = trMessage(app.extractError());
                if (!error.empty()) line(kWarn, error);
                else if (!app.s.iso.empty() && !info.recognised) line(kWarn, tr(info.note.c_str()));
                else textAt(dl, nullptr, kBody, {origin.x + x, origin.y + lineY}, kText, tr("Para começar, escolha a ISO do jogo (SLUS-21731)."), wrap);
                ImGui::SetCursorPos({x, buttonY});
                if (primaryButton("iso", tr("Escolher ISO…"), big, 26)) browseIso(app, st);
                if (info.exists && (info.recognised || error.empty()))
                {
                    // Not recognised but readable, or a failed attempt: extracting is still possible by hand.
                    ImGui::SetCursorPos({x + big.x + 12, buttonY});
                    if (primaryButton("extract", tr("Extrair esta ISO"), big, 22, true)) app.startExtract();
                }
                note(tr("Ou arraste o arquivo para esta janela."));
                return;
            }

            const bool engine = app.runnerExists();
            const bool closed = app.status.empty() || app.status == "O jogo foi encerrado";
            const bool problem = !running && (!engine || !closed);
            if (running) line(kOk, app.status.empty() ? tr("Jogo em execução") : trMessage(app.status), true);
            else if (problem) line(kWarn, closed ? tr("Motor do jogo não encontrado") : trMessage(app.status));
            else line(kOk, tr("Pronto para jogar"));

            ImGui::SetCursorPos({x, buttonY});
            if (primaryButton("play", tr(running ? "Encerrar" : "Jogar"), big, 28, running))
            {
                if (running) app.stop(); else app.launch();
            }
            if (problem)
            {
                ImGui::SetCursorPos({x + big.x + 12, buttonY});
                if (primaryButton("log", tr("Ver o log"), {150, big.y}, 22, true)) { st.logLoaded = false; goTo(st, 4); }
            }

            // what the game will open with; each item leads to where it is changed
            const Settings &s = app.s;
            const Resolution &r = kResolutions[s.resolution];
            char buf[64];
            ImGui::SetCursorPos({x, h - 74});
            std::snprintf(buf, sizeof buf, "%d × %d", r.w ? r.w : s.customW, r.h ? r.h : s.customH);
            int target = -1;
            if (chip("c0", s.fullscreen ? tr("Tela cheia") : buf)) target = 1;
            std::snprintf(buf, sizeof buf, "%d fps", app.framesPerSecond());
            if (chip("c1", buf)) target = 1;
            std::snprintf(buf, sizeof buf, tr("Gráficos %d×"), s.internalScale);
            if (chip("c2", buf)) target = 1;
            if (chip("c3", s.widescreen ? "16:9" : "4:3")) target = 1;
            const int active = (int)std::count_if(app.mods.begin(), app.mods.end(), [](const Mod &m) { return m.enabled; });
            if (active)
            {
                std::snprintf(buf, sizeof buf, active == 1 ? "%d mod" : "%d mods", active);
                if (chip("c4", buf)) target = 3;
            }
            ImGui::NewLine();
            if (target >= 0) goTo(st, target);
        }

        void pageVideo(App &app, State &)
        {
            Settings &s = app.s;
            const bool native = app.nativeRendererAvailable();

            beginCard("win", "Janela");
            rowLabel("Resolução da janela", nullptr, 240, ImGui::GetFrameHeight());
            ImGui::SetNextItemWidth(240);
            if (ImGui::BeginCombo("##res", tr(kResolutions[s.resolution].label)))
            {
                for (int i = 0; i < (int)kResolutions.size(); ++i)
                    if (ImGui::Selectable(tr(kResolutions[i].label), s.resolution == i)) s.resolution = i;
                ImGui::EndCombo();
            }
            rowEnd();
            if (s.resolution == (int)kResolutions.size() - 1)
            {
                separator();
                rowLabel("Largura e altura", nullptr, 240, ImGui::GetFrameHeight());
                ImGui::SetNextItemWidth(115);
                ImGui::InputInt("##cw", &s.customW, 0);
                ImGui::SameLine(0, 10);
                ImGui::SetNextItemWidth(115);
                ImGui::InputInt("##ch", &s.customH, 0);
                if (!ImGui::IsAnyItemActive())
                {
                    s.customW = std::clamp(s.customW, 320, 7680);
                    s.customH = std::clamp(s.customH, 240, 4320);
                }
                rowEnd();
            }
            separator();
            toggleRow("Tela cheia", nullptr, &s.fullscreen);
            separator();
            toggleRow("Widescreen 16:9", "Usa a opção 16:9 do próprio jogo", &s.widescreen);
            separator();
            rowLabel("Quadros por segundo", "30 é o original; acima de 60 exige mais do PC", 300, 34);
            static const char *hz[] = {"30", "60", "120", "Monitor"};
            static constexpr int kRates[] = {30, 60, 120, kMonitorRate};
            int idx = (int)(std::find(std::begin(kRates), std::end(kRates), s.tickRate) - std::begin(kRates));
            if (segmented("hz", hz, 4, &idx, 300)) s.tickRate = kRates[idx];
            rowEnd();
            endCard();

            beginCard("rend", "Imagem");
            rowLabel("Resolução interna", "Múltiplo da resolução do PS2", 300, 34);
            static const char *sc[] = {"1×", "2×", "3×", "4×", "5×", "6×"};
            static_assert(IM_ARRAYSIZE(sc) == kMaxInternalScale);
            int v = s.internalScale - 1;
            if (segmented("scale", sc, kMaxInternalScale, &v, 300)) s.internalScale = v + 1;
            rowEnd();
            separator();
            toggleRow("Priorizar os quadros por segundo", "Baixa a resolução interna nas cenas em que a placa não dá conta", &s.autoScale);
            separator();
            sliderRow("Gama", "Acima de 1 clareia as sombras", "gamma", &s.gamma, 0.8f, 1.6f, "%.2f");
            if (!native)
            {
                separator();
                rowLabel("Renderizador");
                rowValue(tr("módulo não encontrado"), kWarn);
            }
            endCard();

            if (!native) return;
            beginCard("fx", "Efeitos opcionais");
            rowLabel("Suavizar bordas", "SMAA deixa as bordas limpas sem borrar; FXAA é mais leve", 300, 34);
            static const char *aa[] = {"Desligado", "FXAA", "SMAA"};
            segmented("aa", aa, 3, &s.aa, 300);
            rowEnd();
            separator();
            toggleRow("Nitidez", "Realça detalhes e texturas sem criar halos", &s.sharpenOn);
            if (s.sharpenOn) sliderRow("Intensidade da nitidez", nullptr, "sharpen", &s.sharpen, 0.05f, 1.0f, "%.2f");
            separator();
            toggleRow("Oclusão de ambiente", "Sombra nos cantos e onde objetos se encostam", &s.aoOn);
            if (s.aoOn) sliderRow("Intensidade da oclusão", nullptr, "ao", &s.ao, 0.05f, 1.0f, "%.2f");
            separator();
            toggleRow("Sombras suaves", "Tira o serrilhado da sombra da lanterna", &s.softOn);
            if (s.softOn) sliderRow("Suavidade", nullptr, "soft", &s.soft, 0.05f, 1.0f, "%.2f");
            separator();
            toggleRow("Halo das luzes", "Brilho em volta do fogo, da lanterna e dos faróis", &s.bloomOn);
            if (s.bloomOn) sliderRow("Intensidade do halo", nullptr, "bloom", &s.bloom, 0.05f, 1.0f, "%.2f");
            separator();
            toggleRow("Reduzir granulado", "Menos chuvisco na imagem: cores e texturas mais limpas", &s.grainOn);
            if (s.grainOn) sliderRow("Granulado restante", "0 tira tudo", "grain", &s.grain, 0.0f, 0.95f, "%.2f");
            endCard();
        }

        // Xbox-layout name of the pad button that drives each action (the PS2 layout is fixed on a gamepad).
        const char *padButton(const std::string &id)
        {
            static const std::map<std::string, const char *> m = {
                {"cross", "A"}, {"circle", "B"}, {"square", "X"}, {"triangle", "Y"}, {"l1", "LB"}, {"r1", "RB"},
                {"l2", "LT"}, {"r2", "RT"}, {"l3", "Clique do analógico esq."}, {"r3", "Clique do analógico dir."},
                {"start", "Menu"}, {"select", "Ver"}, {"up", "Direcional ↑"}, {"down", "Direcional ↓"},
                {"left", "Direcional ←"}, {"right", "Direcional →"}, {"ls_up", "Analógico esq. ↑"},
                {"ls_down", "Analógico esq. ↓"}, {"ls_left", "Analógico esq. ←"}, {"ls_right", "Analógico esq. →"},
                {"rs_up", "Analógico dir. ↑"}, {"rs_down", "Analógico dir. ↓"}, {"rs_left", "Analógico dir. ←"},
                {"rs_right", "Analógico dir. →"}};
            const auto it = m.find(id);
            return it == m.end() ? "" : tr(it->second);
        }

        // The PS2 button and its name at the start of a row; the cursor is left for a control of controlW x controlH.
        void actionLabel(const Action &a, float controlW = 0, float controlH = 0)
        {
            const ImVec2 p = ImGui::GetCursorScreenPos();
            const float x = ImGui::GetCursorPosX(), y = ImGui::GetCursorPosY(), right = ImGui::GetContentRegionMax().x;
            g_row = {x, y, 46};
            const auto icon = g_icons.find(a.id);
            if (icon != g_icons.end())
            {
                ImGui::SetCursorPosY(y + 8);
                rlImGuiImageSize(&icon->second, 30, 30);
            }
            textAt(ImGui::GetWindowDrawList(), nullptr, kBody, {p.x + 44, p.y + (g_row.h - kBody) / 2}, kText, tr(a.label));
            ImGui::SetCursorPos({right - controlW, y + (g_row.h - controlH) / 2});
        }

        void pageGamepad()
        {
            const bool found = IsGamepadAvailable(0);
            beginCard("pad", nullptr);
            const ImVec2 p = ImGui::GetCursorScreenPos();
            rowLabel("");
            ImDrawList *dl = ImGui::GetWindowDrawList();
            dl->AddCircleFilled({p.x + 5, p.y + 24}, 4, F(found ? kOk : kDim));
            textAt(dl, nullptr, kBody, {p.x + 20, p.y + (48 - kBody) / 2}, found ? kText : kDim,
                   found ? GetGamepadName(0) : tr("Nenhum controle detectado. Conecte um por USB ou Bluetooth."));
            rowEnd();
            endCard();

            beginCard("padmap", "Botões equivalentes no padrão Xbox (ainda não editáveis)");
            for (size_t i = 0; i < kActions.size(); ++i)
            {
                if (i) separator();
                actionLabel(kActions[i]);
                rowValue(padButton(kActions[i].id));
            }
            endCard();
        }

        void pageControls(App &app, State &st)
        {
            static const char *dev[] = {"Teclado e mouse", "Controle"};
            segmented("device", dev, 2, &app.s.inputDevice, 360);
            ImGui::Dummy({0, 12});
            if (app.s.inputDevice == 1)
            {
                st.capAction = -1;
                pageGamepad();
                return;
            }
            if (st.capAction >= 0)
            {
                const int k = GetKeyPressed();
                if (k > 0)
                {
                    app.s.keys[kActions[st.capAction].id][st.capSlot] = k;
                    st.capAction = -1;
                }
                else if (ImGui::IsMouseClicked(0) && !ImGui::IsAnyItemHovered())
                    st.capAction = -1;
            }

            const char *group = "";
            bool open = false;
            for (int i = 0; i < (int)kActions.size(); ++i)
            {
                const Action &a = kActions[i];
                if (std::strcmp(a.group, "Câmera") == 0) continue;  // the mouse always drives the camera
                if (std::strcmp(group, a.group) != 0)
                {
                    if (open) endCard();
                    group = a.group;
                    beginCard(group, group);
                    open = true;  // EndChild is required even when BeginChild returned false (clipped)
                }
                else
                    separator();
                ImGui::PushID(i);
                const float keyW = 140, gap = 8;
                actionLabel(a, keyW * 2 + gap, ImGui::GetFrameHeight());
                for (int slot = 0; slot < 2; ++slot)
                {
                    const int code = app.s.keys[a.id][slot];
                    bool conflict = false;
                    if (code)
                        for (const auto &o : kActions)
                            for (int os = 0; os < 2; ++os)
                                if ((std::strcmp(o.id, a.id) != 0 || os != slot) && app.s.keys[o.id][os] == code) conflict = true;
                    const bool cap = st.capAction == i && st.capSlot == slot;
                    if (slot) ImGui::SameLine(0, gap);
                    ImGui::PushID(slot);
                    ImGui::PushStyleColor(ImGuiCol_Button, C(cap ? kAccentDim : kRaised));
                    ImGui::PushStyleColor(ImGuiCol_Text, C(conflict ? kWarn : (code || cap ? kText : kDim)));
                    // "###key": the id stays the same while the label changes
                    const std::string label = (cap ? std::string(tr("pressione…")) : App::keyName(code)) + "###key";
                    if (ImGui::Button(label.c_str(), {keyW, 0}))
                    {
                        st.capAction = i;
                        st.capSlot = slot;
                    }
                    ImGui::PopStyleColor(2);
                    if (conflict && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tr("Esta tecla também está em outra ação"));
                    if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) app.s.keys[a.id][slot] = 0;
                    ImGui::PopID();
                }
                rowEnd();
                ImGui::PopID();
            }
            if (open) endCard();
            beginCard("mouse", "Mouse");
            float sens = (float)app.s.mouseSens;
            sliderRow("Sensibilidade da câmera", "O mouse controla a câmera", "sens", &sens, 1, 100, "%.0f%%");
            app.s.mouseSens = std::clamp((int)std::lround(sens), 1, 100);
            endCard();
        }

        void pageMods(App &app)
        {
            if (app.mods.empty())
            {
                ImGui::PushStyleColor(ImGuiCol_Text, C(kDim));
                ImGui::TextUnformatted(tr("Nenhum mod encontrado em mods/."));
                ImGui::PopStyleColor();
            }
            for (auto &m : app.mods)
            {
                beginCard(m.id.c_str(), nullptr);
                ImGui::Dummy({0, 2});
                const float top = ImGui::GetCursorPosY(), right = ImGui::GetContentRegionMax().x;
                ImGui::PushFont(g_strong, 22);
                ImGui::TextUnformatted(m.name.c_str());
                ImGui::PopFont();
                ImGui::PushTextWrapPos(right - 90);
                ImGui::PushStyleColor(ImGuiCol_Text, C(kDim));
                if (!m.author.empty() || !m.version.empty())
                    ImGui::Text("%s%s%s", m.author.c_str(), (!m.author.empty() && !m.version.empty()) ? " · " : "", m.version.c_str());
                ImGui::PopStyleColor();
                ImGui::TextUnformatted(m.description.c_str());
                ImGui::PopTextWrapPos();
                ImGui::Dummy({0, 2});
                const float end = ImGui::GetCursorPosY();
                ImGui::SetCursorPos({right - 44, top + 2});
                bool on = m.enabled;
                if (toggle("t", &on)) app.setMod(m, on);
                ImGui::SetCursorPosY(end - ImGui::GetStyle().ItemSpacing.y);
                ImGui::Dummy({0, 0});
                endCard();
            }
        }

        void pageAbout()
        {
            ImGui::PushStyleColor(ImGuiCol_Text, C(kDim));
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 680);
            ImGui::TextUnformatted(tr("Launcher do Silent Hill Origins recompilado: o jogo do PS2 traduzido por recompilação estática para rodar de forma nativa, sem emulação."));
            ImGui::PopTextWrapPos();
            ImGui::PopStyleColor();
            ImGui::Dummy({0, 14});

            beginCard("ver", "Versão");
            rowLabel("Launcher");
            rowValue(kVersion, kText);
            separator();
            rowLabel("Jogo");
            rowValue("Silent Hill Origins · SLUS-21731 (NTSC-U)", kText);
            endCard();

            beginCard("credits", "Créditos");
            static const char *rows[][2] = {
                {"Ícones de controle", "Kenney Input Prompts (CC0) · kenney.nl"},
                {"Interface", "Dear ImGui · rlImGui"},
                {"Janela e entrada", "raylib"},
                {"Recompilador", "PS2Recomp"}};
            for (int i = 0; i < 4; ++i)
            {
                if (i) separator();
                rowLabel(rows[i][0]);
                rowValue(rows[i][1]);
            }
            endCard();
        }

        void pageAdvanced(App &app, State &st)
        {
            Settings &s = app.s;
            beginCard("adv", "Jogo");
            rowLabel("Idioma do jogo", "O português usa a tradução do projeto", 240, ImGui::GetFrameHeight());
            {
                static const char *codes[] = {"pt", "en", "fr", "de", "it", "es"};
                static const char *names[] = {"Português (Brasil)", "English", "Français", "Deutsch", "Italiano", "Español"};
                int cur = 0;
                for (int i = 0; i < 6; ++i)
                    if (s.language == codes[i]) cur = i;
                ImGui::SetNextItemWidth(240);
                if (ImGui::BeginCombo("##lang", names[cur]))
                {
                    for (int i = 0; i < 6; ++i)
                        if (ImGui::Selectable(names[i], cur == i)) s.language = codes[i];
                    ImGui::EndCombo();
                }
            }
            rowEnd();
            endCard();

            beginCard("disc", "Disco");
            if (!st.isoInit)
            {
                std::snprintf(st.isoBuf, sizeof st.isoBuf, "%s", s.iso.c_str());
                st.isoInit = true;
            }
            rowLabel("ISO", nullptr, ImGui::GetContentRegionAvail().x - 60, ImGui::GetFrameHeight());
            ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 120);
            if (ImGui::InputTextWithHint("##iso", tr("Caminho da ISO (ou arraste o arquivo para cá)"), st.isoBuf, sizeof st.isoBuf, ImGuiInputTextFlags_EnterReturnsTrue))
                onFileDropped(app, st, st.isoBuf);
            else if (ImGui::IsItemDeactivatedAfterEdit())
                s.iso = st.isoBuf;
            ImGui::SameLine(0, 8);
            if (ImGui::Button(tr("Procurar…"), {112, 0})) browseIso(app, st);
            rowEnd();
            separator();
            const bool ready = app.discReady();
            const std::string err = trMessage(app.extractError());
            const bool again = ready && !app.extracting && app.inspectIso(s.iso).exists;
            rowLabel("Arquivos extraídos", "recomp/disc", again ? 150.0f : 0.0f, again ? ImGui::GetFrameHeight() : 0.0f);
            if (again)
            {
                if (ImGui::Button(tr("Extrair de novo"), {150, 0})) app.startExtract();
                rowEnd();
            }
            else if (app.extracting) rowValue(tr("Extraindo…"));
            else if (ready) rowValue(tr("Prontos: a ISO não é mais necessária"));
            else rowValue(err.empty() ? tr("Escolha a ISO: ela é extraída automaticamente") : err.c_str(), err.empty() ? kDim : kWarn);
            endCard();

            beginCard("sys", "Diagnóstico");
            toggleRow("Mostrar FPS no terminal", "Desligado, só registra travadas", &s.showFps);
            separator();
            toggleRow("Modo depuração", "Painel de depuração do jogo", &s.debug);
            separator();
            rowLabel("Motor do jogo");
            rowValue(tr(app.runnerExists() ? "encontrado" : "não encontrado"), app.runnerExists() ? kDim : kWarn);
            separator();
            rowLabel("Pasta do projeto");
            rowValue(app.root.c_str());
            separator();
            rowLabel("Log da última execução", nullptr, 100, ImGui::GetFrameHeight());
            if (ImGui::Button(tr("Atualizar"), {100, 0}) || !st.logLoaded)
            {
                std::ifstream f(app.logPath());
                std::stringstream ss;
                ss << f.rdbuf();
                const std::string t = ss.str();
                st.logText = t.size() > 12000 ? "…" + t.substr(t.size() - 12000) : t;
                st.logLoaded = true;
            }
            rowEnd();
            ImGui::PushStyleColor(ImGuiCol_ChildBg, C(kBack));
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {14, 10});
            ImGui::BeginChild("logtext", {0, 190}, ImGuiChildFlags_AlwaysUseWindowPadding, ImGuiWindowFlags_HorizontalScrollbar);
            ImGui::PushStyleColor(ImGuiCol_Text, C(kDim));
            ImGui::TextUnformatted(st.logText.empty() ? tr("(sem log ainda — inicie o jogo)") : st.logText.c_str());
            ImGui::PopStyleColor();
            ImGui::EndChild();
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor();
            ImGui::Dummy({0, 6});
            endCard();

            beginCard("env", "Variáveis de ambiente");
            ImGui::Dummy({0, 4});
            for (const auto &kv : app.buildEnv())
            {
                ImGui::PushStyleColor(ImGuiCol_Text, C(kDim));
                ImGui::TextUnformatted(kv.first.c_str());
                ImGui::PopStyleColor();
                ImGui::SameLine(340);
                ImGui::TextUnformatted(kv.second.empty() ? tr("(vazio)") : kv.second.c_str());
            }
            ImGui::Dummy({0, 4});
            endCard();
        }
    }

    void loadIcons(const std::string &root)
    {
        const std::filesystem::path dir = std::filesystem::path(root) / "launcher" / "assets" / "icons";
        for (const auto &a : kActions)
        {
            const std::string p = (dir / (std::string(a.id) + ".png")).string();
            if (!FileExists(p.c_str())) continue;
            Texture2D t = LoadTexture(p.c_str());
            if (t.id == 0) continue;
            GenTextureMipmaps(&t);
            SetTextureFilter(t, TEXTURE_FILTER_TRILINEAR);
            g_icons[a.id] = t;
        }

        // Fog for the cover: smooth noise in the alpha of a white texture (mirrored, so it scrolls with no seam).
        const int n = 512;
        Image noise = GenImagePerlinNoise(n, n, 40, 90, 3.0f);
        Color *px = LoadImageColors(noise);
        UnloadImage(noise);
        for (int i = 0; i < n * n; ++i)
        {
            const float v = std::clamp((px[i].r / 255.0f - 0.25f) / 0.55f, 0.0f, 1.0f);
            px[i] = {255, 255, 255, (unsigned char)(255.0f * v * v * (3.0f - 2.0f * v))};
        }
        Image fog{px, n, n, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
        g_fog = LoadTextureFromImage(fog);
        SetTextureFilter(g_fog, TEXTURE_FILTER_BILINEAR);
        SetTextureWrap(g_fog, TEXTURE_WRAP_MIRROR_REPEAT);
        UnloadImageColors(px);
    }

    void onFileDropped(App &app, State &st, const std::string &path)
    {
        app.s.iso = path;
        app.status.clear();
        std::snprintf(st.isoBuf, sizeof st.isoBuf, "%s", path.c_str());
        st.isoInit = true;
        goTo(st, 0);
    }

    void applyTheme(ImFont *strong, ImFont *display)
    {
        ImGuiStyle &s = ImGui::GetStyle();
        s.FontSizeBase = kBody;
        s.WindowBorderSize = 0; s.WindowRounding = 0; s.FrameRounding = 7; s.ChildRounding = 8; s.PopupRounding = 8; s.GrabRounding = 7;
        s.FramePadding = {12, 7}; s.ItemSpacing = {10, 8}; s.WindowPadding = {0, 0};
        s.FrameBorderSize = 0; s.PopupBorderSize = 1; s.ScrollbarSize = 10; s.ScrollbarRounding = 8;
        ImVec4 *c = s.Colors;
        c[ImGuiCol_Text] = C(kText);
        c[ImGuiCol_TextDisabled] = C(kDim);
        c[ImGuiCol_WindowBg] = C(kBack);
        c[ImGuiCol_ChildBg] = C(kPanel);
        c[ImGuiCol_PopupBg] = C(kRaised);
        c[ImGuiCol_Border] = C(kEdge);
        c[ImGuiCol_FrameBg] = C(kRaised);
        c[ImGuiCol_FrameBgHovered] = C(kLine);
        c[ImGuiCol_FrameBgActive] = C(kLine);
        c[ImGuiCol_Button] = C(kRaised);
        c[ImGuiCol_ButtonHovered] = C(kSelected);
        c[ImGuiCol_ButtonActive] = C(kLine);
        c[ImGuiCol_Header] = C(kSelected);
        c[ImGuiCol_HeaderHovered] = C(kEdge);
        c[ImGuiCol_HeaderActive] = C(kSelected);
        c[ImGuiCol_Separator] = C(kLine);
        c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
        c[ImGuiCol_ScrollbarGrab] = C(kEdge);
        c[ImGuiCol_ScrollbarGrabHovered] = C(kSelected);
        c[ImGuiCol_ScrollbarGrabActive] = C(kSelected);
        c[ImGuiCol_TextSelectedBg] = C(kAccentDim);
        c[ImGuiCol_NavCursor] = C(kText);
        g_strong = strong;
        g_display = display;
    }

    namespace
    {
        void navIcon(ImDrawList *dl, int kind, ImVec2 c, ImU32 col)
        {
            const float t = 1.8f;
            switch (kind)
            {
            case 0:  // play
                dl->AddTriangleFilled({c.x - 5, c.y - 8}, {c.x - 5, c.y + 8}, {c.x + 8, c.y}, col);
                break;
            case 1:  // monitor
                dl->AddRect({c.x - 10, c.y - 8}, {c.x + 10, c.y + 5}, col, 3, 0, t);
                dl->AddLine({c.x - 5, c.y + 9}, {c.x + 5, c.y + 9}, col, t);
                break;
            case 2:  // gamepad
                dl->AddRect({c.x - 11, c.y - 6}, {c.x + 11, c.y + 6}, col, 6, 0, t);
                dl->AddLine({c.x - 6, c.y - 2}, {c.x - 6, c.y + 2}, col, t);
                dl->AddLine({c.x - 8, c.y}, {c.x - 4, c.y}, col, t);
                dl->AddCircleFilled({c.x + 5, c.y - 1.5f}, 1.8f, col);
                dl->AddCircleFilled({c.x + 8, c.y + 1.5f}, 1.8f, col);
                break;
            case 3:  // mods (blocks)
                dl->AddRect({c.x - 8, c.y - 8}, {c.x - 1, c.y - 1}, col, 2, 0, t);
                dl->AddRect({c.x + 1, c.y - 8}, {c.x + 8, c.y - 1}, col, 2, 0, t);
                dl->AddRect({c.x - 8, c.y + 1}, {c.x - 1, c.y + 8}, col, 2, 0, t);
                dl->AddRectFilled({c.x + 1, c.y + 1}, {c.x + 8, c.y + 8}, col, 2);
                break;
            case 5:  // info
                dl->AddCircle(c, 10, col, 0, t);
                dl->AddLine({c.x, c.y - 1}, {c.x, c.y + 5}, col, t);
                dl->AddCircleFilled({c.x, c.y - 5}, 1.5f, col);
                break;
            default:  // sliders
                for (int i = 0; i < 3; ++i)
                {
                    const float y = c.y - 7 + i * 7;
                    dl->AddLine({c.x - 10, y}, {c.x + 10, y}, col, t);
                    dl->AddCircleFilled({c.x - 4 + (i == 1 ? 8 : i * 2), y}, 3, col);
                }
            }
        }

        // A recognised ISO that is not extracted yet is extracted right away (once per ISO; an error waits for another
        // ISO or for the button on the play page), and the game starts afterwards if that was asked for.
        void updateExtraction(App &app)
        {
            static std::string autoTried;
            if (!app.extracting && !app.s.iso.empty() && app.s.iso != autoTried && !app.discReady() && app.inspectIso(app.s.iso).recognised)
            {
                autoTried = app.s.iso;
                app.save();
                app.startExtract();
            }
            if (g_launchAfterExtract && !app.extracting)
            {
                g_launchAfterExtract = false;
                if (app.extractError().empty() && app.discReady()) app.launch();
            }
        }

        void drawRail(App &app, State &st, float rail, float h)
        {
            ImDrawList *dl = ImGui::GetWindowDrawList();
            dl->AddRectFilled({0, 0}, {rail, h}, kRail);
            textAt(dl, g_display, 32, {28, 30}, kText, "Silent Hill");
            textAt(dl, g_display, 21, {29, 62}, kDim, "Origins");

            static const char *pages[] = {"Jogar", "Vídeo", "Controles", "Mods", "Avançado", "Sobre"};
            const float pad = 12, rw = rail - pad * 2, rh = 42;
            const auto itemY = [&](int i) { return 116.0f + i * (rh + 2) + (i >= 4 ? 16.0f : 0.0f); };
            const float py = anim(ImGui::GetID("navpill"), itemY(st.page), 14.0f);  // glides between items
            dl->AddRectFilled({pad, py}, {pad + rw, py + rh}, kRaised, 7);
            dl->AddRectFilled({0, py + 9}, {3, py + rh - 9}, kAccent, 2);
            for (int i = 0; i < 6; ++i)
            {
                ImGui::SetCursorPos({pad, itemY(i)});
                ImGui::PushID(i);
                const ImVec2 p = ImGui::GetCursorScreenPos();
                if (ImGui::InvisibleButton("n", {rw, rh})) goTo(st, i);
                const float a = anim(ImGui::GetID("sel"), st.page == i || ImGui::IsItemHovered() ? 1.0f : 0.0f, 18.0f);
                const ImU32 col = mix(kDim, kText, a);
                navIcon(dl, i, {p.x + 26, p.y + rh / 2}, col);
                textAt(dl, nullptr, kBody, {p.x + 52, p.y + (rh - kBody) / 2}, col, tr(pages[i]));
                ImGui::PopID();
            }
            if (st.page == 0) return;  // the play page has its own, larger button

            char label[32];
            const bool running = app.running();
            if (app.extracting) std::snprintf(label, sizeof label, tr("Extraindo %d%%"), int(app.extractProgress.load() * 100.0));
            else std::snprintf(label, sizeof label, "%s", tr(running ? "Encerrar" : "Jogar"));
            ImGui::SetCursorPos({pad, h - pad - 48});
            if (primaryButton("railplay", label, {rw, 48}, 22, running || app.extracting))
            {
                // whatever keeps the game from starting is explained on the play page
                if (running) app.stop();
                else if (app.extracting || !app.discReady() || !app.launch()) goTo(st, 0);
            }
        }
    }

    void draw(App &app, State &st, float w, float h)
    {
        st.pageT += (1.0f - st.pageT) * (1.0f - std::exp(-11.0f * ImGui::GetIO().DeltaTime));
        if (st.pageT > 0.995f) st.pageT = 1.0f;
        updateExtraction(app);
        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize({w, h});
        ImGui::Begin("root", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
        const float rail = 216;
        drawRail(app, st, rail, h);

        const int page = st.page;  // a click below may change it: this frame finishes the page it started
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, std::max(st.pageT, 0.02f));
        if (page == 0)
        {
            ImGui::SetCursorPos({rail, 0});
            ImGui::BeginChild("play", {w - rail, h}, ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
            pagePlay(app, st, w - rail, h);
            ImGui::EndChild();
            ImGui::PopStyleVar();
            ImGui::End();
            return;
        }

        static const char *titles[] = {"", "Vídeo", "Controles", "Mods", "Avançado", "Sobre"};
        static const char *subs[] = {
            "", "As mudanças valem na próxima vez que o jogo abrir.",
            "Clique em uma tecla e pressione a nova. O botão direito remove.",
            "Cada pasta em mods/ é um pacote.",
            "Disco, idioma do jogo e diagnóstico.", "Feito por Pedro Braga"};
        const bool pad = page == 2 && app.s.inputDevice == 1;
        const float x = rail + 40, head = 116, colW = std::min(w - x - 40, 900.0f);
        ImDrawList *dl = ImGui::GetWindowDrawList();
        textAt(dl, g_display, 46, {x, 28}, kText, tr(titles[page]));
        textAt(dl, nullptr, kBody, {x + 1, 78}, kDim, pad ? tr("O controle segue os botões do PS2.") : tr(subs[page]));
        if ((page == 2 && !pad) || page == 3)
        {
            const char *label = tr(page == 2 ? "Restaurar padrão" : "Recarregar");
            const float bw = ImGui::CalcTextSize(label).x + 36;
            ImGui::SetCursorPos({x + colW - bw, 40});
            if (ImGui::Button(label, {bw, 36}))
            {
                if (page == 2) app.resetKeys(); else app.scanMods();
            }
        }

        ImGui::SetCursorPos({x, head});
        ImGui::PushID(page);  // each page keeps its own scroll position
        ImGui::BeginChild("content", {colW + 22, h - head}, ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground);
        ImGui::BeginChild("col", {colW, 0}, ImGuiChildFlags_AutoResizeY, ImGuiWindowFlags_NoBackground);
        ImGui::Dummy({0, 0});
        switch (page)
        {
        case 1: pageVideo(app, st); break;
        case 2: pageControls(app, st); break;
        case 3: pageMods(app); break;
        case 4: pageAdvanced(app, st); break;
        default: pageAbout(); break;
        }
        ImGui::Dummy({0, 10});
        ImGui::EndChild();
        const float above = std::min(ImGui::GetScrollY() / 24.0f, 1.0f);
        const float below = std::min((ImGui::GetScrollMaxY() - ImGui::GetScrollY()) / 24.0f, 1.0f);
        ImGui::EndChild();
        ImGui::PopID();

        // the page fades out at the edges it scrolls under (a window of its own, so it is over the panels)
        ImGui::SetCursorPos({x, head});
        ImGui::BeginChild("fade", {colW, h - head}, ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoInputs);
        ImDrawList *over = ImGui::GetWindowDrawList();
        const ImU32 solid = kBack & ~IM_COL32_A_MASK;
        const auto tint = [&](float a) { return solid | (ImU32)(255 * std::clamp(a, 0.0f, 1.0f)) << IM_COL32_A_SHIFT; };
        over->AddRectFilledMultiColor({x, head}, {x + colW, head + 28}, tint(above), tint(above), solid, solid);
        over->AddRectFilledMultiColor({x, h - 56}, {x + colW, h}, solid, solid, tint(below), tint(below));
        ImGui::EndChild();
        ImGui::PopStyleVar();
        ImGui::End();
    }
}
