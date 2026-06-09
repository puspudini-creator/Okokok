// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //
// Created By @PunisherAnsh
// UI Designed By @PunisherAnsh
// Channel: PunisherDeveloper
// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //

#define NEON_WHITE  IM_COL32(255, 255, 255, 255)
#define NEON_RED    IM_COL32(255, 30, 30, 255)
#define NEON_GREEN  IM_COL32(0, 255, 100, 255)
#define NEON_CYAN   IM_COL32(0, 255, 255, 255)

// ========================================================================== //

float h = abs(HeadPosSC.y - RootPosSC.y) * 1.25f; 
float w = h * 0.55f; 
float x = HeadPosSC.x - (w / 2);
float y = HeadPosSC.y - (h * 0.12f);

bool IsVisible = localController->LineOfSightTo(Player, {0, 0, 0}, true);
ImU32 DynamicStateColor = IsVisible ? NEON_GREEN : NEON_RED;

// ====================== PLAYER ESP FUNCTIONS ====================== //

if (Config.Linee) {
    float boxWidth = density / 1.6f;
    boxWidth -= std::min(((boxWidth / 2) / 100.0f) * Distance, boxWidth / 2); 
    float boxHeight = boxWidth * 0.15f;
    draw->AddLine({(float) glWidth / 2, 80}, {HeadPosSC.x, HeadPosSC.y - (boxHeight * 1.99f)} , DynamicStateColor, 0);
}
    
// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //

if (Config.Dbox) {
    float boxHeight = abs(HeadPosSC.y - RootPosSC.y);
    float boxWidth = boxHeight * 0.65f;
    Box4Line(draw, 0.5f, HeadPosSC.x - (boxWidth / 2), HeadPosSC.y, boxWidth, boxHeight, DynamicStateColor);
}

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //

if (Config.Skeletonn) {
    float boxWidth = 7.f - Distance * 0.03;
 
    draw->AddCircle({HeadPosSC.x, HeadPosSC.y}, boxWidth, DynamicStateColor, 0, 1);

    static std::vector<std::string> right_arm{"neck_01", "clavicle_r", "upperarm_r", "lowerarm_r", "hand_r", "item_r"};
    static std::vector<std::string> left_arm{"neck_01", "clavicle_l", "upperarm_l", "lowerarm_l", "hand_l", "item_l"};
    static std::vector<std::string> spine{"Head", "neck_01", "spine_03", "spine_02", "spine_01", "pelvis"};
    static std::vector<std::string> lower_right{"pelvis", "thigh_r", "calf_r", "foot_r"};
    static std::vector<std::string> lower_left{"pelvis", "thigh_l", "calf_l", "foot_l"};
    static std::vector<std::vector<std::string>> skeleton{right_arm, left_arm, spine, lower_right, lower_left};
    
    for (auto &boneStructure : skeleton) {
        std::string lastBone;
        for (std::string &currentBone : boneStructure) {
            if (!lastBone.empty()) {
                ImVec2 boneFrom, boneTo;
                if (W2S(Player->GetBonePos(lastBone.c_str(), {}), (FVector2D *) &boneFrom) && W2S(Player->GetBonePos(currentBone.c_str(), {}), (FVector2D *) &boneTo)) {
                    draw->AddLine(boneFrom, boneTo, DynamicStateColor, 1.0f);
                }
            }
            lastBone = currentBone;
        }
    }
}

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //

if (Config.Health) {
    int CurHP = (int) std::max(0, std::min((int) Player->Health, (int) Player->HealthMax));
    int MaxHP = (int) Player->HealthMax;

    long HPColor = IM_COL32(0, 255, 0, 200); 
    if (Player->Health == 0.0f && !Player->bDead) {
        HPColor = IM_COL32(255, 0, 0, 200); 
        CurHP = Player->NearDeathBreath;
        if (Player->NearDeatchComponent) {
            MaxHP = Player->NearDeatchComponent->BreathMax;
        }
    } 
    else {
        float hpPercent = (float)CurHP / (float)MaxHP;
        if (hpPercent > 0.60f) {
            HPColor = IM_COL32(0, 255, 0, 200);   // 60% se zyada -> Green
        } else if (hpPercent > 0.25f) {
            HPColor = IM_COL32(255, 255, 0, 200); // 25% se 60% -> Yellow
        } else {
            HPColor = IM_COL32(255, 0, 0, 200);   // 25% se kam -> Red
        }
    }

    float boxWidth = density / 6.0f;
    boxWidth -= std::min(((boxWidth / 2) / 700.0f) * Distance, boxWidth / 2);
    float boxHeight = boxWidth * 0.15f;

    ImVec2 vStart = {HeadPosSC.x - (boxWidth / 2), HeadPosSC.y - (boxHeight * 2.5f)};
    ImVec2 vEndFilled = {vStart.x + (CurHP * boxWidth / MaxHP), vStart.y + boxHeight};
    ImVec2 vEndRect = {vStart.x + boxWidth, vStart.y + boxHeight};
    
    draw->AddRectFilled(vStart, vEndRect, IM_COL32(0, 0, 0, 150), 9.0f);
    draw->AddRectFilled(vStart, vEndFilled, HPColor, 9.0f);
}

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //

if (Config.TeamID || Config.Name) {
    float boxWidth = density / 1.6f;
    boxWidth -= std::min(((boxWidth / 2) / 100.0f) * Distance, boxWidth / 2);
    float boxHeight = boxWidth * 0.13f;
    std::string s;       

    if (Config.TeamID) {
        s += std::to_string(Player->TeamID);
        s += " ";
    }

    if (Config.Name) {
        if (Player->bEnsure) {
            s += " AI ";
        } else {
            s += Player->PlayerName.ToString();
        }
    }
    
    auto textSize = ImGui::CalcTextSize2(s.c_str(), 0, ((float) density / 30.0f));
    draw->AddText(NULL, ((float) density / 26.0f), {HeadPosSC.x - (textSize.x / 2), HeadPosSC.y - (boxHeight * 2.7f)}, IM_COL32(255, 255, 255, 255), s.c_str());
}                            

if (Config.Distance) {
    std::string s;
    s += std::to_string((int)Distance);
    s += "m";
    auto textSize = ImGui::CalcTextSize2(s.c_str(), 0, ((float) density / 30.0f));
    draw->AddText(NULL, ((float) density / 22.0f), {RootPosSC.x - (textSize.x / 2), RootPosSC.y}, IM_COL32(255, 255, 255, 255), s.c_str());
}

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //

if (Config.Alert) {
    FVector MyPos, EnemyPos;  
    MyPos = (localPlayer->CurrentVehicle) ? localPlayer->CurrentVehicle->K2_GetActorLocation() : localPlayer->K2_GetActorLocation();
    EnemyPos = (Player->CurrentVehicle) ? Player->CurrentVehicle->K2_GetActorLocation() : Player->K2_GetActorLocation();
    bool IsVisible = localController->LineOfSightTo(Player, {0, 0, 0}, true);
    ImU32 AlertCol = IsVisible ? IM_COL32(255, 255, 255, 220) : IM_COL32(255, 30, 30, 180);
    float RotYaw = localController->PlayerCameraManager->CameraCache.POV.Rotation.Yaw;
    FVector forward = EnemyPos - MyPos;
    float angle = atan2f(forward.Y, forward.X) - DEG2RAD(RotYaw);
    float alertRadius = 180.0f; 
    ImVec2 center = ImVec2(glWidth / 2, glHeight / 2);  
    ImVec2 indicatorPos = {
        center.x + alertRadius * cosf(angle),
        center.y + alertRadius * sinf(angle)
    };

    float triangleSize = 12.0f;
    ImVec2 p1 = { indicatorPos.x + triangleSize * cosf(angle), indicatorPos.y + triangleSize * sinf(angle) };
    ImVec2 p2 = { indicatorPos.x + triangleSize * cosf(angle + 2.5f), indicatorPos.y + triangleSize * sinf(angle + 2.5f) };
    ImVec2 p3 = { indicatorPos.x + triangleSize * cosf(angle - 2.5f), indicatorPos.y + triangleSize * sinf(angle - 2.5f) };

    draw->AddTriangleFilled(p1, p2, p3, IM_COL32(0, 0, 0, 100)); // Shadow
    draw->AddTriangleFilled(p1, p2, p3, AlertCol);              // Main Color
    
    if (IsVisible) {
        draw->AddCircle(indicatorPos, triangleSize + 5.0f, IM_COL32(255, 255, 255, 50), 20, 2.0f);
    }

    std::string distTxt = std::to_string((int)Distance) + "m";
    ImVec2 txtSize = ImGui::CalcTextSize(distTxt.c_str());
    draw->AddText(NULL, 13.0f, {indicatorPos.x - (txtSize.x / 2), indicatorPos.y + 15.0f}, IM_COL32(255, 255, 255, 200), distTxt.c_str());
   }
 }
}

// ============================================================================================ //

if (Config.ShowVehicle) {
    if (Actors[i]->IsA(ASTExtraVehicleBase::StaticClass())) {
        auto Vehicle = (ASTExtraVehicleBase *)Actors[i];
        if (!Vehicle->Mesh || !Vehicle->VehicleCommon) continue;

        float Distance = Vehicle->GetDistanceTo(localPlayer) / 100.0f;
        if (Distance <= 400.0f) { 
            FVector2D vehiclePos;
            if (W2S(Vehicle->K2_GetActorLocation(), &vehiclePos)) {              
                std::string vName = GetVehicleName(Vehicle);
                std::string dStr = std::to_string((int)Distance) + "m";
                std::string fullInfo = vName + " | " + dStr;
                ImVec2 textSize = ImGui::CalcTextSize(fullInfo.c_str());
                float barWidth = std::max(textSize.x + 20.0f, 100.0f);               
                draw->AddRectFilled({vehiclePos.X - (barWidth/2), vehiclePos.Y - 45}, {vehiclePos.X + (barWidth/2), vehiclePos.Y - 22}, IM_COL32(20, 20, 20, 180), 5.0f);
                draw->AddText(NULL, 14.0f, {vehiclePos.X - (textSize.x/2), vehiclePos.Y - 42}, NEON_WHITE, fullInfo.c_str());
                float barHeight = 4.0f;
                float barY = vehiclePos.Y - 18.0f;
                float hpPct = std::clamp((float)Vehicle->VehicleCommon->HP / (float)Vehicle->VehicleCommon->HPMax, 0.0f, 1.0f);
                ImU32 hpCol = (hpPct > 0.5f) ? IM_COL32(255, 50, 50, 255) : IM_COL32(150, 0, 0, 255);              
                draw->AddRectFilled({vehiclePos.X - (barWidth/2), barY}, {vehiclePos.X + (barWidth/2), barY + barHeight}, IM_COL32(40, 40, 40, 150), 10.0f);
                draw->AddRectFilled({vehiclePos.X - (barWidth/2), barY}, {vehiclePos.X - (barWidth/2) + (barWidth * hpPct), barY + barHeight}, hpCol, 10.0f);
                float fuelY = barY + barHeight + 3.0f;
                float fuelPct = std::clamp((float)Vehicle->VehicleCommon->Fuel / (float)Vehicle->VehicleCommon->FuelMax, 0.0f, 1.0f);            
                draw->AddRectFilled({vehiclePos.X - (barWidth/2), fuelY}, {vehiclePos.X + (barWidth/2), fuelY + 2.0f}, IM_COL32(40, 40, 40, 150), 10.0f);
                draw->AddRectFilled({vehiclePos.X - (barWidth/2), fuelY}, {vehiclePos.X - (barWidth/2) + (barWidth * fuelPct), fuelY + 2.0f}, NEON_CYAN, 10.0f);
            }
        }
    }
}

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //                                     
           
bool anyGrenadeNear = false;
if (Config.Genn) { 
    if (Actor->IsA(ASTExtraGrenadeBase::StaticClass())) {
        auto Grenade = (ASTExtraGrenadeBase *) Actor;     
        if (Grenade && !IsObjectInvalid(Grenade) && Grenade->RootComponent) {                     
            float Distance = Grenade->GetDistanceTo(localPlayer) / 100.f;           
            if (Distance > 0.1f && Distance < 150.0f) {             
                if (Distance < 30.0f) anyGrenadeNear = true; 
                FVector2D grenadePos;
                if (W2S(Grenade->K2_GetActorLocation(), &grenadePos)) {
                    draw->AddCircle(ImVec2(grenadePos.X, grenadePos.Y), 12.0f, IM_COL32(255, 0, 0, 255), 0, 2.5f);                                 
                    std::string dLabel = std::to_string((int)Distance) + "m";
                    draw->AddText(NULL, 14.0f, {grenadePos.X - 8, grenadePos.Y - 30}, IM_COL32(255, 255, 255, 255), dLabel.c_str());
                }
            }
        }
    }
}

if (anyGrenadeNear) {
    ImU32 GlowCol = ((int)(ImGui::GetTime() * 4) % 2 == 0) ? IM_COL32(255, 30, 30, 255) : IM_COL32(255, 255, 255, 255);
    const char* warningMsg = "   GRENADE WARNING ! "; 
    ImVec2 tSize = ImGui::CalcTextSize(warningMsg);  
    float bWidth = tSize.x + 50.0f;
    ImVec2 bPos = ImVec2(glWidth / 2 - (bWidth / 2), 160);
    
    draw->AddRectFilled(bPos, {bPos.x + bWidth, bPos.y + 40}, IM_COL32(10, 10, 10, 240), 10.0f);
    draw->AddRect(bPos, {bPos.x + bWidth, bPos.y + 40}, GlowCol, 10.0f, 0, 1.5f);
    draw->AddText(NULL, 18.0f, {bPos.x + 12, bPos.y + 10}, GlowCol, ICON_FA_BOMB);
    draw->AddText(NULL, 17.0f, {bPos.x + 42, bPos.y + 11}, IM_COL32(255, 255, 255, 255), warningMsg);
}

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //                                                                                                                         


                                    if (Actors[i]->IsA(APickUpWrapperActor::StaticClass())) {
                                        auto PickUp = (APickUpWrapperActor *) Actors[i];
                                        if (Items[PickUp->DefineID.TypeSpecificID]) {
                                            auto RootComponent = PickUp->RootComponent;
                                            if (!RootComponent)
                                                continue;

                                            float Distance =
                                                    PickUp->GetDistanceTo(localPlayer) / 100.f;

                                            FVector2D itemPos;
                                            if (W2S(PickUp->K2_GetActorLocation(), &itemPos)) {
                                                std::string s;
                                                uint32_t tc = 0xFF000000;

                                                for (auto &category : items_data) {
                                                    for (auto &item : category["Items"]) {
                                                        if (item["itemId"] ==
                                                            PickUp->DefineID.TypeSpecificID) {
                                                            s = item["itemName"].get<std::string>();
                                                            tc = strtoul(
                                                                    item["itemTextColor"].get<std::string>().c_str(),
                                                                    0,
                                                                    16);
                                                            break;
                                                        }
                                                    }
                                                }

                                                s += " - ";
                                                s += std::to_string((int) Distance);
                                                s += "m";

                                                draw->AddText(NULL, ((float) density / 25.0f),
                                                              {itemPos.X, itemPos.Y},
                                                              tc, s.c_str());
                      }
                    }
                  }                                                                   
                }
              }          
// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //                 
                           
    g_LocalController = localController;
    g_LocalPlayer = localPlayer;
  
    if (totalEnemies > 0 || totalBots > 0) {
    char countStr[32];
    float countY = 70.0f; 
    float badgeW = 55.0f; 
    float badgeH = 28.0f;
    float spacing = 8.0f; 

    ImVec2 ePos = {centerX - badgeW - spacing, countY};   
    draw->AddRectFilled(ePos, {ePos.x + badgeW, ePos.y + badgeH}, IM_COL32(0, 0, 0, 140), 5.0f);    
    draw->AddLine({ePos.x, ePos.y}, {ePos.x, ePos.y + badgeH}, NEON_RED, 1.5f); 
    draw->AddLine({ePos.x + badgeW, ePos.y}, {ePos.x + badgeW, ePos.y + badgeH}, NEON_RED, 1.5f); 

    sprintf(countStr, "%d", totalEnemies);
    ImVec2 eSize = ImGui::CalcTextSize(countStr);
    draw->AddText(NULL, 18.0f, {ePos.x + (badgeW - eSize.x) / 2, ePos.y + (badgeH - eSize.y) / 2}, NEON_WHITE, countStr);
    
    ImVec2 bPos = {centerX + spacing, countY};
    draw->AddRectFilled(bPos, {bPos.x + badgeW, bPos.y + badgeH}, IM_COL32(0, 0, 0, 140), 5.0f);
    draw->AddLine({bPos.x, bPos.y}, {bPos.x, bPos.y + badgeH}, NEON_GREEN, 1.5f); 
    draw->AddLine({bPos.x + badgeW, bPos.y}, {bPos.x + badgeW, bPos.y + badgeH}, NEON_GREEN, 1.5f); 

    sprintf(countStr, "%d", totalBots);
    ImVec2 bSize = ImGui::CalcTextSize(countStr);
    draw->AddText(NULL, 18.0f, {bPos.x + (badgeW - bSize.x) / 2, bPos.y + (badgeH - bSize.y) / 2}, NEON_WHITE, countStr);
    }   
  }
}

// ====================== Customize Esp Ui End ========================== //
