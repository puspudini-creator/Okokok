#include "Offset/LogsCleaner.h"

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //

int GetAndroidSdkVersion() {
char prop_value[PROP_VALUE_MAX];
__system_property_get(OBFUSCATE("ro.build.version.sdk"), prop_value);
return atoi(prop_value);
}

void *main_thread(void *) {
FixGameCrash();
while (!UE4) {
UE4 = Tools::GetBaseAddress("libUE4.so");
usleep(10000); 
}

while (!g_App) {        
g_App = *(android_app**)(UE4 + GNativeAndroidApp_Offset);    
usleep(10000);  
}

items_data = json::parse(ITEMS);
   
FName::GNames = GetGNames();
   while (!FName::GNames) {
   FName::GNames = GetGNames();
   sleep(1);
 }
UObject::GUObjectArray = (FUObjectArray *) (UE4 + GUObject_Offset);

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //

//---- EGL SETUP BY PUNISHER -----//
shadowhook_init(shadowhook_mode_t::SHADOWHOOK_MODE_UNIQUE, 0);
shadowhook_hook_func_addr((void*)(UE4 + EglSwap_Offset), (void*)_punisher, (void**)&orig_punisher);
shadowhook_hook_sym_name("/system/lib64/libandroid.so", "ANativeWindow_getWidth",(void *)_ANativeWindow_getWidth,(void **)&orig_ANativeWindow_getWidth);
shadowhook_hook_sym_name("/system/lib64/libandroid.so", "ANativeWindow_getHeight",(void *)_ANativeWindow_getHeight,(void **)&orig_ANativeWindow_getHeight);

if (GetAndroidSdkVersion() < 35) {
shadowhook_hook_sym_name("/system/lib64/libinput.so", "_ZN7android13InputConsumer21initializeMotionEventEPNS_11MotionEventEPKNS_12InputMessageE",(void *)onInputEvent,(void **)&orig_onInputEvent); //Android 15 & above
}
if (GetAndroidSdkVersion() > 34) {
shadowhook_hook_sym_name("/system/lib64/libinput.so", "_ZN7android12_GLOBAL__N_121initializeMotionEventERNS_11MotionEventERKNS_12InputMessageE",(void *)onInputEvent,(void **)&orig_onInputEvent); //Android 15
}
shadowhook_hook_func_addr((void*)(UE4 + ShortEvent_Offset), (void*)xPunisherBulletInner, (void**)&PunisherBulletInner);//BulletTrackSafe
return nullptr;
}

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //

__attribute__((constructor)) void _init() {
    pthread_t t;
    pthread_create(&t, nullptr, main_thread, nullptr); 
}