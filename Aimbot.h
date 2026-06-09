
void NekoHook(FRotator &angles) {
    if (angles.Pitch > 180)
        angles.Pitch -= 360;
    if (angles.Pitch < -180)
        angles.Pitch += 360;

    if (angles.Pitch < -75.f)
        angles.Pitch = -75.f;
    else if (angles.Pitch > 75.f)
        angles.Pitch = 75.f;

    while (angles.Yaw < -180.0f)
        angles.Yaw += 360.0f;
    while (angles.Yaw > 180.0f)
        angles.Yaw -= 360.0f;
}
void NekoHook(float *angles) {
    if (angles[0] > 180)
        angles[0] -= 360;
    if (angles[0] < -180)
        angles[0] += 360;

    if (angles[0] < -75.f)
        angles[0] = -75.f;
    else if (angles[0] > 75.f)
        angles[0] = 75.f;

    while (angles[1] < -180.0f)
        angles[1] += 360.0f;
    while (angles[1] > 180.0f)
        angles[1] -= 360.0f;
}

void NekoHook(FVector2D angles) {
    if (angles.X > 180)
        angles.X -= 360;
    if (angles.X < -180)
        angles.X += 360;

    if (angles.X < -75.f)
        angles.X = -75.f;
    else if (angles.X > 75.f)
        angles.X = 75.f;

    while (angles.Y < -180.0f)
        angles.Y += 360.0f;
    while (angles.Y > 180.0f)
        angles.Y -= 360.0f;
}

void DrawBorderString(ImFont* pFont, float FontSize, const std::string& Text, float X, float Y, ImColor Color, ImColor Color3 ,bool Center)
{
    ImVec2 TextSize = pFont->CalcTextSizeA(FontSize, FLT_MAX, 0.0f, Text.c_str());
    ImGui::GetBackgroundDrawList()->AddText(pFont, FontSize, ImVec2((X - TextSize.x / 2.0f) + 1.0f, Y + 1.0f), Color3, Text.c_str());
    ImGui::GetBackgroundDrawList()->AddText(pFont, FontSize, ImVec2((X - TextSize.x / 2.0f) - 1.0f, Y - 1.0f), Color3, Text.c_str());
    ImGui::GetBackgroundDrawList()->AddText(pFont, FontSize, ImVec2((X - TextSize.x / 2.0f) + 1.0f, Y - 1.0f), Color3, Text.c_str());
    ImGui::GetBackgroundDrawList()->AddText(pFont, FontSize, ImVec2((X - TextSize.x / 2.0f) - 1.0f, Y + 1.0f), Color3, Text.c_str());
    ImGui::GetBackgroundDrawList()->AddText(pFont, FontSize, ImVec2(X - TextSize.x / 2.0f, Y), Color, Text.c_str());
}

static int algorithm = 0;

void slvdr_fov(ImDrawList* draw, ImVec2 center, float radius, ImU32 col, float gapDeg = 18.0f, float thickness = 1.8f) {

    const float gapRad = gapDeg * (IM_PI / 180.0f);
    const float tickLen = 6.0f;

    draw->PathArcTo(center, radius,
        IM_PI * 0.5f + gapRad,
        IM_PI * 1.5f - gapRad, 60);
    draw->PathStroke(col, false, thickness);

    draw->PathArcTo(center, radius,
        IM_PI * 1.5f + gapRad,
        IM_PI * 2.5f - gapRad, 60);
    draw->PathStroke(col, false, thickness);

    const float angles[] = {
        IM_PI * 0.5f + gapRad,
        IM_PI * 1.5f - gapRad,
        IM_PI * 1.5f + gapRad,
        IM_PI * 2.5f - gapRad,
    };
    for (float a : angles) {
        ImVec2 inner = { center.x + (radius - tickLen) * cosf(a),
                         center.y + (radius - tickLen) * sinf(a) };
        ImVec2 outer = { center.x + (radius + tickLen) * cosf(a),
                         center.y + (radius + tickLen) * sinf(a) };
        draw->AddLine(inner, outer, col, 1.5f);
    }

    draw->AddCircleFilled(center, 2.5f, col, 12);
}


void DrawESP(ImDrawList *draw) {

//ImGui::PushFontShadow(0xFF000000);
if (!g_token.empty() && !g_auth.empty() && g_token == g_auth) {
    
if (PunisherRuntimeFps) { static ImVec2 fpsPos = ImVec2(875.0f, 65.0f); char fpsText[64]; sprintf(fpsText, "FPS METER : %.0f", ImGui::GetIO().Framerate); float fontSize = ((float) density / 24.0f); ImFont* font = ImGui::GetFont(); ImVec2 textSize = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, fpsText);ImVec2 padding = ImVec2(18.0f, 10.0f);ImVec2 boxSize = ImVec2(textSize.x + padding.x * 2.0f + 4.0f, textSize.y + padding.y * 2.0f + 4.0f); ImGui::SetNextWindowPos(fpsPos, ImGuiCond_Always); ImGui::SetNextWindowSize(boxSize, ImGuiCond_Always); ImGui::SetNextWindowBgAlpha(0.0f); ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoBackground; ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0)); ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f); ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f); ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(0, 0, 0, 0)); ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 0)); if (ImGui::Begin("##FPS_METER_FLOAT", nullptr, flags)) { ImDrawList* draw = ImGui::GetWindowDrawList(); ImVec2 winPos = ImGui::GetWindowPos(); ImVec2 boxStart = ImVec2(winPos.x + 2.0f, winPos.y + 2.0f); ImVec2 boxEnd = ImVec2(winPos.x + boxSize.x - 2.0f, winPos.y + boxSize.y - 2.0f); ImGui::SetCursorScreenPos(winPos); ImGui::InvisibleButton("##fps_drag_btn", boxSize); if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) { fpsPos.x += ImGui::GetIO().MouseDelta.x; fpsPos.y += ImGui::GetIO().MouseDelta.y; } draw->AddRectFilled(boxStart,boxEnd,IM_COL32(20, 20, 20, 70),(boxSize.y - 4.0f) / 2.0f); draw->AddText(font,fontSize,ImVec2(winPos.x + padding.x + 2.0f, winPos.y + padding.y + 1.0f),IM_COL32(235, 235, 235, 255),fpsText); } ImGui::End(); ImGui::PopStyleColor(2); ImGui::PopStyleVar(3); }   
  
const float boxWidth = 38.0f;
const float boxHeight = 33.0f; // 80-47 = 33 
const float centerX = glWidth / 2.0f;
const float boxTop = 47.0f;

    auto Actors = getActors();

    int totalEnemies = 0, totalBots = 0;

    ASTExtraPlayerCharacter *localPlayer = 0;
    ASTExtraPlayerController *localController = 0;


    
std::string datePart; // Declare outside so it's accessible
if (Expiry) {
std::string dayName = getDayName();
std::string ampm = getAMPM();
datePart = dayName + " " + EXP + " " + ampm;
draw->AddText(NULL, ((float) density / 19.0f), {(float) glWidth / 150  + glWidth / 34.9f, 680}, IM_COL32(0, 255, 255, 255), datePart.c_str());
}   
           

if(Config.AimBot.Enable){
slvdr_fov(draw, ImVec2(glWidth / 2, glHeight / 2), Config.AimBot.Cross * 0.5f, IM_COL32(255, 255, 255, 200), 18.0f, 1.8f);
}

if(Config.BulletTracking.Enable){
slvdr_fov(draw, ImVec2(glWidth / 2, glHeight / 2), Config.AimBot.Cross * 0.5f, IM_COL32(255, 255, 255, 200), 18.0f, 1.8f);
}

 
    for (int i = 0; i < Actors.size(); i++) {
        auto Actor = Actors[i];
        if (isObjectInvalid(Actor))
            continue;

        if (Actor->IsA(ASTExtraPlayerController::StaticClass())) {
            localController = (ASTExtraPlayerController *) Actor;
            break;
        }
    }


 
 
    if (localController) {
        for (int i = 0; i < Actors.size(); i++) {
            auto Actor = Actors[i];
            if (isObjectInvalid(Actor))
                continue;

              if (Actor->IsA(ASTExtraPlayerCharacter::StaticClass())) {
                if (((ASTExtraPlayerCharacter *) Actor)->PlayerKey == localController->PlayerKey) {
                    localPlayer = (ASTExtraPlayerCharacter *) Actor;
                    break;
                }
            }
        }

        if (localPlayer) {
            if (localPlayer->PartHitComponent) {
                auto ConfigCollisionDistSqAngles = localPlayer->PartHitComponent->ConfigCollisionDistSqAngles;
                for (int j = 0; j < ConfigCollisionDistSqAngles.Num(); j++) {
                    ConfigCollisionDistSqAngles[j].Angle = 180.0f;
                }
                localPlayer->PartHitComponent->ConfigCollisionDistSqAngles = ConfigCollisionDistSqAngles;
            }

    
			
			
			 if (Config.AimBot.Enable)
    {
        ASTExtraPlayerCharacter *Target = GetTargetForAimBot();
            if (Target) {
                if (g_LocalPlayer->bIsWeaponFiring) {
                //auto target 
                auto IsVisible = [&](const char* bone) {
                    return g_LocalController->LineOfSightTo(g_LocalController->PlayerCameraManager,Target->GetBonePos(bone, {}),true);
                };
                auto BonePos = [&](const char* bone) {
                    return Target->GetBonePos(bone, {});
                };
                FVector targetAimPos;
                if (IsVisible("Head")) {
                    targetAimPos = BonePos("Head");
                } else if (IsVisible("hand_r")) {
                    targetAimPos = BonePos("hand_r");
                } else if (IsVisible("hand_l")) {
                    targetAimPos = BonePos("hand_l");
                } else if (IsVisible("foot_r")) {
                    targetAimPos = BonePos("foot_r");
                } else if (IsVisible("foot_l")) {
                    targetAimPos = BonePos("foot_l");
                } else {
                    return;
                }
                auto WeaponManagerComponent = g_LocalPlayer->WeaponManagerComponent;
                    if (WeaponManagerComponent) {
                    auto propSlot = WeaponManagerComponent->GetCurrentUsingPropSlot();
                        if ((int) propSlot.GetValue() >= 1 && (int) propSlot.GetValue() <= 3) {
                        auto CurrentWeaponReplicated = (ASTExtraShootWeapon *) WeaponManagerComponent->CurrentWeaponReplicated;
                            if (CurrentWeaponReplicated) {
                            auto ShootWeaponComponent = CurrentWeaponReplicated->ShootWeaponComponent;
                                if (ShootWeaponComponent) {
                                UShootWeaponEntity *ShootWeaponEntityComponent = ShootWeaponComponent->ShootWeaponEntityComponent;
                                    if (ShootWeaponEntityComponent) {
                                    ASTExtraVehicleBase *CurrentVehicle = Target->CurrentVehicle;
                                        if (CurrentVehicle) {
                                            FVector LinearVelocity = CurrentVehicle->ReplicatedMovement.LinearVelocity;
                                            float dist = g_LocalPlayer->GetDistanceTo(Target);
                                            auto timeToTravel = dist / ShootWeaponEntityComponent->BulletRange;
                                            targetAimPos = UKismetMathLibrary::Add_VectorVector(targetAimPos, UKismetMathLibrary::Multiply_VectorFloat(LinearVelocity, timeToTravel));
                                        } else {
                                            FVector Velocity = Target->GetVelocity();
                                            float dist = g_LocalPlayer->GetDistanceTo(Target);
                                            auto timeToTravel = dist / ShootWeaponEntityComponent->BulletRange;
                                            targetAimPos = UKismetMathLibrary::Add_VectorVector(targetAimPos, UKismetMathLibrary::Multiply_VectorFloat(Velocity, timeToTravel));
                                        }  
                                            if (g_LocalPlayer->bIsWeaponFiring) {
                                                float dist = g_LocalPlayer->GetDistanceTo(Target) / 100.f;
                                                targetAimPos.Z -= dist * 1.1;
                                            }
                                            auto CamMgr = g_LocalController->PlayerCameraManager;
                                            FVector camLoc = CamMgr->CameraCache.POV.Location;
                                            FRotator camRot = CamMgr->CameraCache.POV.Rotation;
                                            FRotator targetRot = UKismetMathLibrary::FindLookAtRotation(camLoc, targetAimPos);
                                            FRotator delta;
                                            delta.Yaw   = targetRot.Yaw - camRot.Yaw;
                                            delta.Pitch = targetRot.Pitch - camRot.Pitch;
                                            delta.Roll  = 0.f;
                                            // Normalize
                                            if (delta.Yaw > 180.f)  delta.Yaw -= 360.f;
                                            if (delta.Yaw < -180.f) delta.Yaw += 360.f;
                                            if (delta.Pitch > 180.f)  delta.Pitch -= 360.f;
                                            if (delta.Pitch < -180.f) delta.Pitch += 360.f;
                                            // ===== Deadzone =====
                                            if (fabsf(delta.Pitch) < 0.05f && fabsf(delta.Yaw) < 0.05f) return;
                                            // ===== Smooth =====
                                            float smooth = std::max(1.0f, Speed_Aim);
                                            if (!std::isfinite(delta.Pitch) || !std::isfinite(delta.Yaw)) return;
                                            g_LocalController->AddYawInput(delta.Yaw / smooth);
                                            g_LocalController->AddPitchInput(delta.Pitch / smooth);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }  

            FVector ViewPosY{0, 0, 0};
                        if (localPlayer) {
                        ViewPosY = localPlayer->GetBonePos("Head", {});
                        ViewPosY.Z += 360.f;
                         } 
            
                
                     for (int i = 0; i < Actors.size(); i++) {
                auto Actor = Actors[i];
                if (isObjectInvalid(Actor))
                    continue;
                                
 
                            if (Actor->IsA(ASTExtraPlayerCharacter::StaticClass())) {
                            auto Player = (ASTExtraPlayerCharacter *) Actor;                    
                            if (isObjectInvalid(Actor))
                            continue;
                             if (!localController->LineOfSightTo(Player, {0, 0, 0}, true)) {
                            }
                            

                        float Distance = localPlayer->GetDistanceTo(Player) / 100.0f;
                    if (Distance > 500.0f)
                         continue;

                    if (Player->PlayerKey == localController->PlayerKey)
                         continue;

                    if (Player->TeamID == localController->TeamID)
                         continue;

                    if (Player->bDead)
                         continue;
                                
                    if (!Player->RootComponent)
                         continue;                          
                   
                        int Colorhealth;
                        int healthOutline;
                        int radarcolor;
                        int ColorEspAlert;
                        int alertcol;
                        if (Player->bEnsure)
                           {
                            totalBots++;
                            }
                        else 
                            {
                            totalEnemies++;
                                 }
                        
                        
                    if (Config.NoBot)
                    if (Player->bEnsure)
                        continue;                  


                                                           
                     auto HeadPos = Player->GetBonePos("Head", {});
                        ImVec2 HeadPosSC;
                    
                 FVector ViewPosY{0, 0, 0}; 
                 if (localPlayer) {                   
                 ViewPosY = localPlayer->GetBonePos("Head", {});
                 ViewPosY.Z += 10.f;
                 }
                 
                   
                        auto upper_r = Player->GetBonePos("upperarm_r", {});
                        ImVec2 upper_rPoSC;
                        auto lowerarm_r = Player->GetBonePos("lowerarm_r", {});
                        ImVec2 lowerarm_rPoSC;
                        auto hand_r = Player->GetBonePos("hand_r", {});
                        ImVec2 hand_rPoSC;
                        auto upper_l = Player->GetBonePos("upperarm_l", {});
                        ImVec2 upper_lPoSC;
                        auto lowerarm_l = Player->GetBonePos("lowerarm_l", {});
                        ImVec2 lowerarm_lSC;
                        auto hand_l = Player->GetBonePos("hand_l", {});
                        ImVec2 hand_lPoSC;
                        auto thigh_l = Player->GetBonePos("thigh_l", {});
                        ImVec2 thigh_lPoSC;
                        auto calf_l = Player->GetBonePos("calf_l", {});
                        ImVec2 calf_lPoSC;
                        auto foot_l = Player->GetBonePos("foot_l", {});
                        ImVec2 foot_lPoSC;
                        auto thigh_r = Player->GetBonePos("thigh_r", {});
                        ImVec2 thigh_rPoSC;
                        auto calf_r = Player->GetBonePos("calf_r", {});
                        ImVec2 calf_rPoSC;
                        auto foot_r = Player->GetBonePos("foot_r", {});
                        ImVec2 foot_rPoSC;
                        auto neck_01 = Player->GetBonePos("neck_01", {});
                        ImVec2 neck_01PoSC;
                        auto pelvis = Player->GetBonePos("pelvis", {});
                        ImVec2 pelvisPoSC;
                        auto RootPos = Player->GetBonePos("Root", {});
                        ImVec2 RootPosSC;
                        if (W2S(HeadPos, (FVector2D *) &HeadPosSC) &&
                            W2S(upper_r, (FVector2D *) &upper_rPoSC) &&
                            W2S(upper_l, (FVector2D *) &upper_lPoSC) &&
                            W2S(lowerarm_r, (FVector2D *) &lowerarm_rPoSC) &&
                            W2S(hand_r, (FVector2D *) &hand_rPoSC) &&
                            W2S(lowerarm_l, (FVector2D *) &lowerarm_lSC) &&
                            W2S(hand_l, (FVector2D *) &hand_lPoSC) &&
                            W2S(thigh_l, (FVector2D *) &thigh_lPoSC) &&
                            W2S(calf_l, (FVector2D *) &calf_lPoSC) &&
                            W2S(foot_l, (FVector2D *) &foot_lPoSC) &&
                            W2S(thigh_r, (FVector2D *) &thigh_rPoSC) &&
                            W2S(calf_r, (FVector2D *) &calf_rPoSC) &&
                            W2S(foot_r, (FVector2D *) &foot_rPoSC) &&
                            W2S(neck_01, (FVector2D *) &neck_01PoSC) &&
                            W2S(pelvis, (FVector2D *) &pelvisPoSC) &&
                            W2S(RootPos, (FVector2D *) &RootPosSC)) {
