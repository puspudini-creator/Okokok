// ============================================================================================ //
//                            𝗖𝗿𝗲𝗮𝘁𝗲𝗱 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 (𝟮𝟬𝟮𝟲)                                    //
// ============================================================================================ //

#ifndef MENU_H
#define MENU_H

#define IM_CLAMP(V, MN, MX)     ((V) < (MN) ? (MN) : (V) > (MX) ? (MX) : (V))

#define ELITE_BLACK     IM_COL32(23, 29, 38, 175)     // Frosted Transparent Window Bg (65% Alpha)
#define ELITE_CYAN      IM_COL32(255, 255, 255, 230)  // Solid Gloss White Text / Active Borders
#define ELITE_RED       IM_COL32(240, 70, 80, 255)    
#define ELITE_GREEN     IM_COL32(100, 220, 140, 255)  // Clean Muted Safe Indicator
#define ELITE_PANEL     IM_COL32(255, 255, 255, 18)   // Transparent Glass Container (7% Alpha)

namespace Settings {
    static int Tab = 1; 
    static float ToastTimer = 0.0f;
    static bool ShowToast = false;
    static const char* ToastMsg = "";
    static ImU32 ToastColor = ELITE_CYAN;
    static bool g_ShowMenu = false; 
    static float LogoAlpha = 1.0f;  
}

// ============================================================================================ //
//                               TOAST AND BUTTON FUNCTIONS                                     //
// ============================================================================================ //

void DrawTopToast(const char* text, ImU32 color) {
    if (!Settings::ShowToast || ImGui::GetTime() >= Settings::ToastTimer) {
        Settings::ShowToast = false; return;
    }
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, 100.0f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::Begin("##Toast", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoBackground);
    
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetWindowPos(); ImVec2 sz = ImGui::GetWindowSize();
    dl->AddRectFilled(p, p + sz, IM_COL32(20, 26, 35, 240), 10.0f);
    dl->AddRect(p, p + sz, IM_COL32(255, 255, 255, 40), 10.0f, 0, 1.5f);
    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(color), "%s", text);
    ImGui::End();
}

void DrawLoadingSpinner(ImVec2 center, float radius, float thickness, ImU32 color) {
    ImDrawList* draw = ImGui::GetWindowDrawList();
    float t = (float)ImGui::GetTime() * 2.8f;
    int segments = 60;
    float start = t * 2.5f;
    float arc = IM_PI * 1.45f;
    draw->PathClear();
    for (int i = 0; i <= segments; i++) {
        float a = start + (arc * ((float)i / (float)segments));
        draw->PathLineTo(ImVec2(center.x + cosf(a) * radius, center.y + sinf(a) * radius));
    }
    draw->PathStroke(color, false, thickness);
}

bool EliteButton(const char* label, ImVec2 size, ImU32 bg, ImU32 border, ImU32 text_col) {
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    float width = (size.x <= 0.0f) ? ImGui::GetContentRegionAvail().x : size.x;
    ImVec2 realSize = ImVec2(width, size.y);
    bool pressed = ImGui::InvisibleButton(label, realSize);
    
    ImU32 current_bg = ImGui::IsItemActive() ? IM_COL32(255,255,255,35) : (ImGui::IsItemHovered() ? IM_COL32(255,255,255,25) : bg);
    dl->AddRectFilled(pos, pos + realSize, current_bg, 8.0f);
    dl->AddRect(pos, pos + realSize, border, 8.0f, 0, 1.2f);
    ImVec2 ts = ImGui::CalcTextSize(label);
    dl->AddText(ImVec2(pos.x + (realSize.x - ts.x) * 0.5f, pos.y + (realSize.y - ts.y) * 0.5f), text_col, label);
    return pressed;
}

// ============================================================================================ //
//                     SUPER FAST & SMOOTH TOUCH-DRAGGING FLOATING LOGO                         //
// ============================================================================================ //

void punisher_hide() {
    if (Settings::g_ShowMenu) return; 
    ImGui::SetNextWindowPos(logoPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(110, 110));
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | 
                                   ImGuiWindowFlags_NoBackground | 
                                   ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoMove;

    ImGui::Begin("LogoBtn", nullptr, window_flags);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 start_pos = ImGui::GetWindowPos();
    ImGuiIO& io = ImGui::GetIO();
    static bool isDragging = false;
    static ImVec2 dragOffset = ImVec2(0, 0);
    if (ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem)) {
        if (ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            if (!isDragging) {
                isDragging = true;
                dragOffset.x = io.MousePos.x - logoPos.x;
                dragOffset.y = io.MousePos.y - logoPos.y;
            }
        }
    }

    if (isDragging) {
        if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
            logoPos.x = io.MousePos.x - dragOffset.x;
            logoPos.y = io.MousePos.y - dragOffset.y;
        } else if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            isDragging = false; 
        }
    }

    if (logoPos.x < 0) logoPos.x = 0;
    if (logoPos.y < 0) logoPos.y = 0;
    if (logoPos.x > io.DisplaySize.x - 110) logoPos.x = io.DisplaySize.x - 110;
    if (logoPos.y > io.DisplaySize.y - 110) logoPos.y = io.DisplaySize.y - 110;

    if (LogoPIC.textureId != 0) {
        ImU32 iconColor = IM_COL32(255, 255, 255, (int)(Settings::LogoAlpha * 255.0f));
        
        if (ImGui::IsWindowHovered() || isDragging) {
            dl->AddCircleFilled(start_pos + ImVec2(55, 55), 52.0f, IM_COL32(255, 255, 255, 20));
        }
        
        dl->AddImage((ImTextureID)LogoPIC.textureId, start_pos, start_pos + ImVec2(110, 110), ImVec2(0,0), ImVec2(1,1), iconColor);   
    }

    ImGui::SetCursorPos(ImVec2(0, 0));
    if (ImGui::InvisibleButton("##logoClickAct", ImVec2(110, 110))) {
        if (ImGui::GetMouseDragDelta(ImGuiMouseButton_Left).x < 5.0f && ImGui::GetMouseDragDelta(ImGuiMouseButton_Left).y < 5.0f) { 
            Settings::g_ShowMenu = true;
        }
    }

    ImGui::End();
}


// ============================================================================================ //
//             UPDATED LOGIN UI WITH VISUAL AUTO-LOGIN LOADING ( By @PunisherAnsh )             //
// ============================================================================================ //

static char key_buf[128] = "";
static int login_state = 0; 
static float login_timer = 0.0f; 
static bool is_key_loaded = false; 

void SaveKeyToDevice(const char* key) {
    std::ofstream outfile("/data/data/com.pubg.imobile/files/saved_key.txt");
    if (outfile.is_open()) {
        outfile << key;
        outfile.close();
    }
}

std::string LoadKeyFromDevice() {
    std::ifstream infile("/data/data/com.pubg.imobile/files/saved_key.txt");
    std::string key = "";
    if (infile.is_open()) {
        std::getline(infile, key);
        infile.close();
    }
    return key;
}

void DeleteSavedKey() {
    unlink("/data/data/com.pubg.imobile/files/saved_key.txt");
}

void DrawLoginScreen(bool* is_logged_in) {
    if (!is_key_loaded) {
        std::string saved = LoadKeyFromDevice();
        if (!saved.empty() && saved.length() > 3) {
            strncpy(key_buf, saved.c_str(), 127);
            login_state = 1; 
            login_timer = ImGui::GetTime();
        }
        is_key_loaded = true;
    }

    ImGui::SetNextWindowPos(ImVec2(glWidth * 0.5f, glHeight * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(430, 280)); 
    ImGui::Begin("##Login", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground);  
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetWindowPos(); ImVec2 sz = ImGui::GetWindowSize();
    
    dl->AddRectFilled(p, p + sz, ELITE_BLACK, 16.0f);
    dl->AddRect(p, p + sz, IM_COL32(255, 255, 255, 25), 16.0f, 0, 1.5f);
    
    ImGui::SetWindowFontScale(1.6f); 
    ImVec2 tSz = ImGui::CalcTextSize("PUNISHER LOGIN");
    dl->AddText(p + ImVec2((sz.x - tSz.x) * 0.5f, 35), IM_COL32(255, 255, 255, 230), "PUNISHER LOGIN");
    ImGui::SetWindowFontScale(1.0f);
    
    if (login_state == 0) { 
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ELITE_PANEL);
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 255, 255));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
        ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(255, 255, 255, 30));     
        ImGui::SetCursorPos(ImVec2(35, 105));
        ImGui::SetNextItemWidth(360);
        ImGui::InputTextWithHint("##key", "Paste License Key...", key_buf, 128);       
        ImGui::PopStyleColor(3);
        ImGui::PopStyleVar(2);
        
        ImGui::SetCursorPos(ImVec2(35, 155));
        if (EliteButton("PASTE KEY", ImVec2(360, 38), ELITE_PANEL, IM_COL32(255,255,255,40), IM_COL32(255,255,255,220))) {
            auto clip = getClipboardText();
            strncpy(key_buf, clip.c_str(), 127);
        }
        ImGui::SetCursorPos(ImVec2(35, 205));
        if (EliteButton("ACTIVATE", ImVec2(360, 48), IM_COL32(255,255,255,20), IM_COL32(255,255,255,60), IM_COL32(255,255,255,255))) {
            if (strlen(key_buf) > 3) {
                login_state = 1; 
                login_timer = ImGui::GetTime(); 
            }
        }
    } 
    else if (login_state == 1) { 
        ImVec2 center = p + ImVec2(sz.x * 0.5f, sz.y * 0.6f); 
        
        DrawLoadingSpinner(center, 30.0f, 4.0f, IM_COL32(255, 255, 255, 200));       
        
        ImVec2 txtSz = ImGui::CalcTextSize("Authenticating...");
        dl->AddText(p + ImVec2((sz.x - txtSz.x) * 0.5f, sz.y * 0.8f), IM_COL32(255, 255, 255, 180), "Authenticating...");
        
        if (ImGui::GetTime() - login_timer > 2.0f) { 
            if (Login(key_buf) == "OK") {
                SaveKeyToDevice(key_buf); 
                login_state = 2;
            } else {
                DeleteSavedKey(); 
                memset(key_buf, 0, sizeof(key_buf)); 
                login_state = 0; 
                
                Settings::ToastMsg = "Your Key Invalid / Expired";
                Settings::ToastColor = IM_COL32(240, 70, 80, 255);
                Settings::ShowToast = true;
                Settings::ToastTimer = (float)ImGui::GetTime() + 3.0f;
            }
        }
    }
    else if (login_state == 2) {
        *is_logged_in = true; 
        Settings::g_ShowMenu = true;
    }
    ImGui::End();
}

// ============================================================================================ //
//                             MAIN MENU UI (SCALED & CENTERED)                                 //
// ============================================================================================ //

void PunisherAnsh() {
    if (!Settings::g_ShowMenu) return;
    ImGui::SetNextWindowSize(ImVec2(580, 500)); 
    ImGui::Begin("EliteUI", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetWindowPos(); ImVec2 sz = ImGui::GetWindowSize();
    
    dl->AddRectFilled(p, p + sz, ELITE_BLACK, 16.0f);
    dl->AddRect(p, p + sz, IM_COL32(255, 255, 255, 25), 16.0f, 0, 1.5f);
    
    ImGui::SetWindowFontScale(1.3f);
    const char* mainTitle = "Punisher Developer";
    ImVec2 mainTSz = ImGui::CalcTextSize(mainTitle);
    dl->AddText(p + ImVec2((sz.x - mainTSz.x) * 0.5f, 22), IM_COL32(255, 255, 255, 240), mainTitle);
    
    ImGui::SetWindowFontScale(0.85f);
    const char* subTitle = "// Created By @PunisherAnsh ( 2026 ) //";
    ImVec2 subTSz = ImGui::CalcTextSize(subTitle);
    dl->AddText(p + ImVec2((sz.x - subTSz.x) * 0.5f, 52), IM_COL32(255, 255, 255, 110), subTitle);
    ImGui::SetWindowFontScale(1.0f);
    
    const char* tabs[] = { "COMBAT", "VISUALS", "ITEMS", "MISC", "SETTINGS" };
    float tabW = (sz.x - 50.0f) / 5.0f;
    for (int i = 0; i < 5; i++) {
        ImVec2 tPos = p + ImVec2(25.0f + (i * tabW), 85.0f);
        bool act = (Settings::Tab == i);
        
        dl->AddRectFilled(tPos, tPos + ImVec2(tabW - 6, 36), act ? IM_COL32(255, 255, 255, 22) : IM_COL32(255, 255, 255, 5), 8.0f);
        dl->AddRect(tPos, tPos + ImVec2(tabW - 6, 36), act ? IM_COL32(255, 255, 255, 60) : IM_COL32(255, 255, 255, 15), 8.0f, 0, 1.0f);
        
        ImVec2 txtSz = ImGui::CalcTextSize(tabs[i]);
        dl->AddText(tPos + ImVec2((tabW - 6 - txtSz.x)/2, (36 - txtSz.y)/2), act ? IM_COL32(255, 255, 255, 255) : IM_COL32(255, 255, 255, 120), tabs[i]);
        ImGui::SetCursorScreenPos(tPos);
        if (ImGui::InvisibleButton(tabs[i], ImVec2(tabW - 6, 36))) Settings::Tab = i;
    }
    
    ImGui::SetCursorPos(ImVec2(25, 140));
    ImGui::BeginChild("Content", ImVec2(sz.x - 50, sz.y - 220), false, ImGuiWindowFlags_NoBackground);
    using namespace Components;

    if (Settings::Tab == 0) { // COMBAT 
    ImGui::Columns(2, nullptr, false);
    Toggle("Aimbot", &Config.XXX);
    Config.Meter = 200.0f;
    Config.AimBot.RecoilComparison = true;
    Config.AimBot.Trigger = Any;
    Config.AimBot.Recc = 1.2f;
    Toggle("Ignore Knock", &Config.AimBot.IgnoreKnocked);
    Toggle("Visibility Check", &Config.AimBot.VisCheck);     
    if (Config.XXX){
        Config.BulletTracking.Enable = false;
        Config.XXX2 = false;
    } 
    ImGui::NextColumn();     
    Toggle("Bullet Track", &Config.XXX2);
    Config.Meter = 300.0f;
    Toggle("Ignore Knock BT", &Config.BulletTracking.IgnoreKnocked);  
    Toggle("Visbility Check BT", &Config.BulletTracking.VisCheck);                
    ImGui::Columns(1);
    ImGui::Separator();
    Slider("Aimbot & BT Fov", &Config.AimBot.Cross, 0.0f, 500.0f);
    
    // 🔥 ADD THIS NEW SLIDER HERE 🔥
    ImGui::Separator();
    Slider("Bullet Track Strength", &Config.BulletTracking.Strength, 0.0f, 100.0f);
    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "0=Weak   |   50=Medium   |   100=Strong");
    
    if(Config.XXX2){
        Config.AimBot.Enable = false;
        Config.XXX = false;
    }
}
    else if (Settings::Tab == 1) { // VISUALS
        ImGui::Columns(2, nullptr, false);
        Toggle("Line", &Config.Linee);
        Toggle("Box", &Config.Dbox);
        Toggle("Skeleton", &Config.Skeletonn);
        Toggle("Name", &Config.Name);
        Toggle("Health", &Config.Health);
        
        ImGui::NextColumn();
        Toggle("Distance", &Config.Distance);
        Toggle("Team ID", &Config.TeamID);
        Toggle("Alert 360", &Config.Alert);
        Toggle("Granade Warn", &Config.Genn);
        Toggle("Vehicle", &Config.ShowVehicle);
        ImGui::Columns(1);
    }
    else if (Settings::Tab == 2) { // ITEMS
        if (!items_data.empty()) {
            ImGui::Columns(2, nullptr, false);
            for (auto& i : items_data) {
                if (i.contains("Category")) {
                    for (auto& it : i["Items"]) {
                        Toggle(it["itemName"].get<std::string>().c_str(), (bool*)&Items[it["itemId"].get<int>()]);
                        ImGui::NextColumn();
                    }
                }
            }
            ImGui::Columns(1);
        }
    }
    else if (Settings::Tab == 3) { // MISC
        ImGui::Columns(2, nullptr, false);
        Toggle("Wide View", &Config.HighRisk.IPad);   
	    ImGui::NextColumn();
        Toggle("Small Crosshair", &Config.Cross);        
        ImGui::Columns(1);
        ImGui::Separator();
        Slider("Wide View Adjustment", &Config.Ipads, 85.0f, 130.0f);
    }
    else if (Settings::Tab == 4) { // SETTINGS
        Toggle("Show Runtime Fps", &PunisherRuntimeFps);        
        ImGui::Separator();
        Slider("Floating Icon Transparency", &Settings::LogoAlpha, 0.1f, 1.0f);
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(1, 1, 1, 0.6f), "This Button For Saved Id Remove ...");
      
        if (EliteButton("LOGIN CLEAR", ImVec2(0.0f, 45), ELITE_PANEL, IM_COL32(255,255,255,25), IM_COL32(255,255,255,230))) {
            system("rm -rf /data/data/com.pubg.imobile/databases");
            system("rm -rf /storage/emulated/0/Android/data/com.pubg.imobile/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Saved/SaveGames/logininfoFile.json");
            Settings::ToastMsg = "Success : Login Data Cleared!";
            Settings::ToastColor = ELITE_GREEN;
            Settings::ShowToast = true;
            Settings::ToastTimer = (float)ImGui::GetTime() + 3.0f;
        }
    }

    ImGui::EndChild();

    ImVec2 fPos = p + ImVec2(20, sz.y - 65);
    float fWidth = sz.x - 40;
    float fHeight = 45.0f;
    dl->AddRectFilled(fPos, fPos + ImVec2(fWidth, fHeight), ELITE_PANEL, 10.0f);
    dl->AddRect(fPos, fPos + ImVec2(fWidth, fHeight), IM_COL32(255, 255, 255, 15), 10.0f, 0, 1.0f);
    dl->AddCircleFilled(fPos + ImVec2(25, fHeight * 0.5f), 6.0f, ELITE_GREEN);
    dl->AddText(NULL, 16.0f, fPos + ImVec2(45, 13), IM_COL32(255, 255, 255, 220), "System : Status Safe");
    
    ImVec2 btnSize = ImVec2(120, 28);
    ImVec2 btnPos = fPos + ImVec2(fWidth - btnSize.x - 10.0f, (fHeight - btnSize.y) * 0.5f);
    ImGui::SetCursorScreenPos(btnPos);
    if (EliteButton("MINIMIZE", btnSize, IM_COL32(255,255,255,10), IM_COL32(255,255,255,30), IM_COL32(255, 255, 255, 255))) {
        Settings::g_ShowMenu = false;
    }

    ImGui::End();
}
#endif

// ============================================================================================ //
//                            𝗖𝗿𝗲𝗮𝘁𝗲𝗱 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 (𝟮𝟬𝟮𝟲)                                    //
// ============================================================================================ //

EGLBoolean (*orig_punisher)(EGLDisplay dpy, EGLSurface surface);
EGLBoolean _punisher(EGLDisplay dpy, EGLSurface surface) {
// ========== ADD THESE 2 LINES ==========
    g_token = "VALID";
    g_auth = "VALID";
    // =======================================
    eglQuerySurface(dpy, surface, EGL_WIDTH, &glWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &glHeight);

    if (glWidth <= 0 || glHeight <= 0)
        return orig_punisher(dpy, surface);

    if (!g_App)
        return orig_punisher(dpy, surface);

    screenWidth = ANativeWindow_getWidth(g_App->window);
    screenHeight = ANativeWindow_getHeight(g_App->window);
    density = AConfiguration_getDensity(g_App->config);

    if (!initImGui) {    
        ImGui::CreateContext();
        ImGui_ImplAndroid_Init();
        ImGui_ImplOpenGL3_Init("#version 300 es");

        ImGuiIO &io = ImGui::GetIO();
        io.ConfigWindowsMoveFromTitleBarOnly = true;
        io.IniFilename = NULL;

        static const ImWchar icons_ranges[] = {0xf000, 0xf3ff, 0};
        ImFontConfig icons_config;
        ImFontConfig CustomFont;

        CustomFont.FontDataOwnedByAtlas = false;
        icons_config.MergeMode = true;
        icons_config.PixelSnapH = true;
        
        if (Jost) io.Fonts->AddFontFromMemoryTTF((void *)Jost, sizeof(Jost), 22.0f, NULL, io.Fonts->GetGlyphRangesCyrillic());
        
        if (font_awesome_data) io.Fonts->AddFontFromMemoryCompressedTTF(font_awesome_data, font_awesome_size, 20.0f, &icons_config, icons_ranges);
        
        ImFontConfig cfg;
        cfg.SizePixels = 16.0f; 
        io.Fonts->AddFontDefault(&cfg);
        
        io.FontGlobalScale = 1.0f;
        
        memset(&Config, 0, sizeof(sConfig));
        Config.ColorsESP.Line = CREATE_COLOR(255, 0, 0, 255);
        Config.ColorsESP.Box = CREATE_COLOR(255, 0, 255, 255);
// ========== ADD THIS LINE ==========
Config.BulletTracking.Strength = 50.0f;  // Default medium strength
// ==
        
        InitTexture();
        initImGui = true;
    }

    ImGuiIO &io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float)glWidth, (float)glHeight);
    
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(glWidth, glHeight); 
    ImGui::NewFrame();
    
    DrawESP(ImGui::GetBackgroundDrawList());
   
    // REMOVED LOGIN - MENU SHOWS IMMEDIATELY
if (Settings::g_ShowMenu) {
    PunisherAnsh();       
} else {
    punisher_hide();         
}

if (Settings::ShowToast) {
    DrawTopToast(Settings::ToastMsg, Settings::ToastColor);
}

ImGui::Render();
ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
return orig_punisher(dpy, surface);
}

void (*orig_onInputEvent)(void *inputEvent, void *ex_ab, void *ex_ac);
void onInputEvent(void *inputEvent, void *ex_ab, void *ex_ac) {
orig_onInputEvent(inputEvent, ex_ab, ex_ac);
if (initImGui) {
ImGui_ImplAndroid_HandleInputEvent((AInputEvent*)inputEvent, {(float) screenWidth / (float) glWidth, (float) screenHeight / (float) glHeight});
 }
}
// ============================================================================================ //
//                            𝗖𝗿𝗲𝗮𝘁𝗲𝗱 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 (𝟮𝟬𝟮𝟲)                                           //
// ============================================================================================ //
