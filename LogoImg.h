
if (Config.XXX2){
ImGui::SetNextWindowPos(ImVec2(900, 100), ImGuiCond_FirstUseEver);
ImGui::SetNextWindowSize(ImVec2(300, 300), ImGuiCond_FirstUseEver); 
static int clicked = 0;
ImGui::PushStyleColor(ImGuiCol_Button, {0,0,0,0});
ImGui::PushStyleColor(ImGuiCol_ButtonHovered, {0,0,0,0});
ImGui::PushStyleColor(ImGuiCol_ButtonActive, {0,0,0,0});
ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
ImGui::SetNextWindowSize(ImVec2((float) glWidth * 0.1f, (float) glHeight * 0.2f), ImGuiCond_Once);
if (ImGui::Begin("##AIM-IMAGE", &Config.XXX2, 
ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings
//ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse
)){
if (Config.BulletTracking.Enable) {
if (ImGui::ImageButton((ImTextureID)AIM1.textureId, ImVec2(100, 100))) {Config.BulletTracking.Enable = !Config.BulletTracking.Enable;}
}else{
if (ImGui::ImageButton((ImTextureID)AIM2.textureId, ImVec2(100, 100))) {Config.BulletTracking.Enable = !Config.BulletTracking.Enable;}
}

ImGui::PopStyleColor(3);
ImGui::PopStyleVar(1);}
 }

if (Config.XXX){
ImGui::SetNextWindowPos(ImVec2(900, 100), ImGuiCond_FirstUseEver);
ImGui::SetNextWindowSize(ImVec2(300, 300), ImGuiCond_FirstUseEver); 
static int clicked = 0;
ImGui::PushStyleColor(ImGuiCol_Button, {0,0,0,0});
ImGui::PushStyleColor(ImGuiCol_ButtonHovered, {0,0,0,0});
ImGui::PushStyleColor(ImGuiCol_ButtonActive, {0,0,0,0});
ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
ImGui::SetNextWindowSize(ImVec2((float) glWidth * 0.1f, (float) glHeight * 0.2f), ImGuiCond_Once);
if (ImGui::Begin("##AIM-IMAGE", &Config.XXX, 
ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings
//ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse
)){
if (Config.AimBot.Enable) {
if (ImGui::ImageButton((ImTextureID)AIM1.textureId, ImVec2(100, 100))) {Config.AimBot.Enable = !Config.AimBot.Enable;}
}else{
if (ImGui::ImageButton((ImTextureID)AIM2.textureId, ImVec2(100, 100))) {Config.AimBot.Enable = !Config.AimBot.Enable;}
}

ImGui::PopStyleColor(3);
ImGui::PopStyleVar(1);}
 }
}
