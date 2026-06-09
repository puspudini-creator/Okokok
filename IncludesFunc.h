#include <list>
#include <vector>
#include <string.h>
#include <pthread.h>
#include <thread>
#include <cstring>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include <cmath>
#include <algorithm>
#include <fcntl.h>
bool xxxxx = true;
bool Logo = true;
//#include <android/content/Intent.h>
#define IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE
#include "imgui/stb_image.h"
#include "Includes/LogoPIC.h"
#include "Includes/AIM1.h"
#include "Includes/AIM2.h"
#include "imgui/imgui.h"
#include "PunisherDeveloper/Icon.h"
#include "PunisherDeveloper/Iconcpp.h"
#include "imgui/backends/imgui_impl_android.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include <PunisherDeveloper/define.h>
#include "PunisherDeveloper/ImguiPP.h"
#include "PunisherDeveloper/Menu.h"
#include "PunisherDeveloper/fake_dlfcn.h"
#include "PunisherDeveloper/Includes.h"
#include "PunisherDeveloper/plthook.h"
#include "PunisherDeveloper/json.hpp"
#include "PunisherDeveloper/StrEnc.h"
#include "PunisherDeveloper/Spoof.h"
#include "PunisherDeveloper/Tools.h"
#include "PunisherDeveloper/obfuscate.h"
#include "PunisherDeveloper/Dobby/dobby.h"
#include "PunisherDeveloper/Items.h"
#include "PunisherDeveloper/Vector3.hpp"
#include "PunisherDeveloper/ElfImg.h"
#include "PunisherDeveloper/Rect.h"
#include "Substrate/SubstrateHook.h"
#include "PunisherDeveloper/JostFont.h"
#include "PunisherDeveloper/KittyMemory/MemoryPatch.h"
//#include "fontios.h"
#include "Includes/ScreenShot/screenshot.h"
#include "PunisherDeveloper/Font.h"
#include "base64/base64.h"
#include "Offset/SDK.hpp"
#include "Offset/Offsets.h"
//#include "Offset/AutoMagic.h"
#include "PunisherDeveloper/shadowhook/shadowhook.h"//

ImFont* exe_right;
ImFont* fuck1;
ImFont* basic = nullptr;
char extras[32];
#include <cstring>
#include <string.h>
float accent_color[4] = { 0.300f, 0.220f, 0.750f, 1.000f };
#include <curl/curl.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
using namespace SDK;

JavaVM *g_vm = nullptr;
jobject g_activity = nullptr;

using json = nlohmann::json;
int gScreenWidth;
int gScreenHeight;

// ======================================================================== //
#include <curl/curl.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/rsa.h>
#include <openssl/err.h>
#include <openssl/md5.h>
#include "PunisherDeveloper/SearchOW.h"
#include "PunisherDeveloper/UE4.h"

std::string g_auth, g_token;

bool Expiry = true;
std::string getDayName() {
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    const char* weekday[] = { "Sunday,", "Monday,", "Tuesday,", "Wednesday,", "Thursday,", "Friday,", "Saturday," };
    return weekday[timeinfo->tm_wday];
}

std::string getAMPM() {
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    return (timeinfo->tm_hour < 12) ? "AM " : "PM ";
}

static std::string EXP = "Key Expiry";

static std::string FLOTING_TEST = "";
static std::string MOD_STATUS = "";
static std::string MOD_NAME = "";
static std::string BHATIA_SLOT = "";
static std::string BHATIA_EXP = "";

static bool WantTextInputLast = false;
ProcMap g_Handle;

struct MemTrap_t {
  uintptr_t baseAddr;
  uintptr_t endAddr;
};

std::vector<MemTrap_t> MemTraps = std::vector<MemTrap_t>();

bool IsObjectInvalid(UObject *pObject) {
    if (pObject == 0)
        return true;

    for (auto &i : MemTraps) {
        if ((uintptr_t) pObject >= i.baseAddr && (uintptr_t) pObject <= i.endAddr) {
            return true;
        }
    }
    return false;
}

float recoilCompensationFactor = 1.2f;

bool take_screenshot_flag = false;
#define targetLibName OBFUSCATE("libanort.so")
bool initImGui = false;
int screenWidth = -1, glWidth, screenHeight = -1, glHeight;
float density = -1;
json items_data;
bool bValid = false;
bool HIDEESP = false;
bool PunisherRuntimeFps = false;

#define SLEEP_TIME 1000LL / 120LL
uintptr_t anort;
static char s[64];

bool VehicleSkin = true;
bool DeadBoxSkin = false;
bool Skin = false;
static int lastOutfitId = -1;
static int lastBackpackId = -1;
static int lastHelmetId = -1;
static int lastParachuteId = -1;
static void* lastWeaponPtr = nullptr;
static uintptr_t lastVehicle = 0;
static int lastSkinApplied = -1;
bool NeedRefreshBack = false;
bool bFoundAvatar = false;

ImVec2 logoPos = ImVec2(100, 100); 

static float isRed = 0.0f, isGreen = 0.01f, isBlue = 0.0f;
static float isRedV2 = 0.0f, isGreenV2 = 0.01f, isBlueV2 = 0.0f;

#include <map>
#include <cmath>
#include <algorithm>
#include "imgui/imgui_internal.h" 

namespace Design {
    // Premium Glassmorphism Theme (Dark Transparent Matte Blur Effect)
    const ImVec4 ColBg          = ImVec4(0.12f, 0.16f, 0.22f, 0.65f); // 65% Alpha Frosted Glass
    const ImVec4 ColBorder      = ImVec4(1.00f, 1.00f, 1.00f, 0.12f); // Subtle White Border
    
    // Smooth Premium White/Gray Accents matching your requested image
    const ImVec4 ColCyan        = ImVec4(1.00f, 1.00f, 1.00f, 0.95f); // Sharp White text/indicators
    const ImVec4 ColCyanGlow    = ImVec4(1.00f, 1.00f, 1.00f, 0.25f); // Muted Glow
    const ImVec4 ColCyanLow     = ImVec4(1.00f, 1.00f, 1.00f, 0.08f); // Soft glass panel fill
    const ImVec4 ColCyanBorder  = ImVec4(1.00f, 1.00f, 1.00f, 0.20f); // Bright subtle highlights
    
    const ImVec4 ColText        = ImVec4(0.95f, 0.96f, 0.98f, 1.00f); // Premium Light Gray Text
    const ImVec4 ColTextDim     = ImVec4(0.60f, 0.64f, 0.70f, 0.80f); // Muted layout headers

    struct AnimState {
        float value;
    };
    static std::map<ImGuiID, AnimState> s_Anim;
    
    float ImLerp(float a, float b, float t) { return a + (b - a) * t; }
    
    float GetAnim(ImGuiID id, float target, float speed) {
        auto& a = s_Anim[id];
        float dt = ImGui::GetIO().DeltaTime;
        if (dt > 0.05f) dt = 0.05f;        
        float dir = target - a.value;
        if (fabs(dir) < 0.001f) {
            a.value = target;
        } else {
            a.value += dir * (speed * dt);
        }       
        if (a.value < 0.0f) a.value = 0.0f;
        if (a.value > 1.0f) a.value = 1.0f;     
        return a.value;
    }
    
    ImVec4 LerpColor(ImVec4 a, ImVec4 b, float t) {
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;
        return ImVec4(
            a.x + (b.x - a.x) * t,
            a.y + (b.y - a.y) * t,
            a.z + (b.z - a.z) * t,
            a.w + (b.w - a.w) * t
        );
    }
}

namespace Components {
    using namespace Design;

    bool Toggle(const char* label, bool* v) {
        ImGuiWindow* w = ImGui::GetCurrentWindow();
        if (w->SkipItems) return false;
        ImGuiID id = w->GetID(label);
        float height = 20.0f;
        float width = 38.0f;
        ImVec2 pos = w->DC.CursorPos;
        ImVec2 avail = ImGui::GetContentRegionAvail();
        ImRect total_bb(pos, pos + ImVec2(avail.x, height + 8.0f));
        ImGui::ItemSize(total_bb);
        if (!ImGui::ItemAdd(total_bb, id)) return false;
        
        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);
        if (pressed) { *v = !(*v); ImGui::MarkItemEdited(id); }
        
        float t = GetAnim(id, *v ? 1.0f : 0.0f, 12.0f);
        w->DrawList->AddText(pos + ImVec2(0, 4), ImGui::GetColorU32(ColText), label);
        
        ImVec2 sw_pos = ImVec2(total_bb.Max.x - width - 5.0f, total_bb.Min.y + 4.0f);
        ImRect sw_bb(sw_pos, sw_pos + ImVec2(width, height));
        
        ImVec4 bg_inactive = ImVec4(1.0f, 1.00f, 1.00f, 0.06f);
        ImVec4 border_inactive = ImVec4(1.0f, 1.00f, 1.00f, 0.12f);
        ImVec4 bg_active = ImVec4(1.0f, 1.00f, 1.00f, 0.25f);
        ImVec4 border_active = ImVec4(1.0f, 1.00f, 1.00f, 0.40f);
        
        ImVec4 curr_bg = LerpColor(bg_inactive, bg_active, t);
        ImVec4 curr_border = LerpColor(border_inactive, border_active, t);
        
        w->DrawList->AddRectFilled(sw_bb.Min, sw_bb.Max, ImGui::GetColorU32(curr_bg), 6.0f);
        w->DrawList->AddRect(sw_bb.Min, sw_bb.Max, ImGui::GetColorU32(curr_border), 6.0f);
        
        float pad = 3.0f;
        float knob_r = (height - pad * 2) / 2.0f;       
        float knob_x_start = sw_bb.Min.x + pad + knob_r;
        float knob_x_end = sw_bb.Max.x - pad - knob_r;
        float curr_x = knob_x_start + (knob_x_end - knob_x_start) * t;
        
        ImVec2 knob_center(curr_x, sw_bb.Min.y + height / 2);
        w->DrawList->AddCircleFilled(knob_center, knob_r, ImGui::GetColorU32(ColCyan));
        
        if (t > 0.01f) {
            ImU32 shadow_col = ImGui::GetColorU32(ImVec4(ColCyan.x, ColCyan.y, ColCyan.z, 0.15f * t));
            w->DrawList->AddCircleFilled(knob_center, knob_r + 3.0f, shadow_col);
        }
        return pressed;
    }

    bool Slider(const char* label, float* v, float min, float max) {
        ImGuiWindow* w = ImGui::GetCurrentWindow();
        if (w->SkipItems) return false;
        ImGuiID id = w->GetID(label);
        ImVec2 pos = w->DC.CursorPos;
        float width = ImGui::GetContentRegionAvail().x;
        ImRect bb(pos, pos + ImVec2(width, 42));
        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, id)) return false;
        
        ImRect interact_bb(pos + ImVec2(0, 22), pos + ImVec2(width, 38));
        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(interact_bb, id, &hovered, &held);
        
        if (held) {
            float mouse = ImGui::GetIO().MousePos.x;
            float t = (mouse - interact_bb.Min.x) / width;
            if (t < 0.0f) t = 0.0f; if (t > 1.0f) t = 1.0f;
            *v = min + (max - min) * t;
            ImGui::MarkItemEdited(id);
        }
        
        float fraction = (*v - min) / (max - min);
        if (fraction < 0.0f) fraction = 0.0f;
        if (fraction > 1.0f) fraction = 1.0f;
        
        float anim_frac = GetAnim(id, fraction, 10.0f);
        w->DrawList->AddText(pos, ImGui::GetColorU32(ColText), label);
        
        char val[32]; sprintf(val, "%.0f", *v);
        ImVec2 val_sz = ImGui::CalcTextSize(val);
        
        w->DrawList->AddText(ImVec2(bb.Max.x - val_sz.x - 5.0f, pos.y), ImGui::GetColorU32(ColTextDim), val);
        
        float bar_y = interact_bb.Min.y + 4;
        float bar_h = 4.0f;
        
        w->DrawList->AddRectFilled(ImVec2(pos.x, bar_y), ImVec2(pos.x + width, bar_y + bar_h), ImGui::GetColorU32(ImVec4(1.0f, 1.0f, 1.0f, 0.08f)), 2.0f);
        
        if (anim_frac > 0.01f) {
            ImVec2 fill_end(pos.x + (width * anim_frac), bar_y + bar_h);
            w->DrawList->AddRectFilled(ImVec2(pos.x, bar_y), fill_end, ImGui::GetColorU32(ImVec4(1.0f, 1.0f, 1.0f, 0.40f)), 2.0f);        
            
            ImVec2 thumb_pos(fill_end.x, bar_y + bar_h / 2);
            w->DrawList->AddCircleFilled(thumb_pos, 6.0f, ImGui::GetColorU32(ColCyan));
            if (held || hovered) {
                w->DrawList->AddCircleFilled(thumb_pos, 10.0f, ImGui::GetColorU32(ColCyanGlow));
            }
        } else {
             ImVec2 thumb_pos(pos.x, bar_y + bar_h / 2);
             w->DrawList->AddCircleFilled(thumb_pos, 6.0f, ImGui::GetColorU32(ColCyan));
        }
        return pressed;
    }
}
