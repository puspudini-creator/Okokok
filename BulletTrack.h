
FRotator ToRotator(FVector local, FVector target) {
    FVector rotation = UKismetMathLibrary::Subtract_VectorVector(local, target);

    float hyp = sqrt(rotation.X * rotation.X + rotation.Y * rotation.Y);

    FRotator newViewAngle = {0};
    newViewAngle.Pitch = -atan(rotation.Z / hyp) * (180.f / (float) 3.14159265358979323846);
    newViewAngle.Yaw = atan(rotation.Y / rotation.X) * (180.f / (float) 3.14159265358979323846);
    newViewAngle.Roll = (float) 0.f;

    if (rotation.X >= 0.f)
        newViewAngle.Yaw += 180.0f;

    return newViewAngle;
}

FVector Subtract(FVector Src, FVector Dst) {
    FVector Result;
    Result.X = Src.X - Dst.X;
    Result.Y = Src.Y - Dst.Y;
    Result.Z = Src.Z - Dst.Z;
    return Result;
}


FRotator ToRotator180(FVector local, FVector target) {
    FVector rotation = Subtract(local, target);

    FRotator newViewAngle = {0};

    float hyp = sqrt(rotation.X * rotation.X + rotation.Y * rotation.Y);

    newViewAngle.Pitch = -atan(rotation.Z / hyp) * (180.f / (float) 3.14159265358979323846);
    newViewAngle.Yaw = atan(rotation.Y / rotation.X) * (180.f / (float) 3.14159265358979323846);
    newViewAngle.Roll = (float) 0.f;

    if (rotation.X >= 0.f)
        newViewAngle.Yaw += 180.0f;

    return newViewAngle;
}


auto GetTargetBySpine() {
    ASTExtraPlayerCharacter *result = 0;
    float max = std::numeric_limits<float>::infinity();
    auto Actors = getActors();
    auto localPlayer = g_LocalPlayer;
    auto localController = g_LocalController;

    if (localPlayer)
    {
        for (auto Actor : Actors)
        {
            if (isObjectInvalid(Actor))
                continue;

            if (Actor->IsA(ASTExtraPlayerCharacter::StaticClass()))
            {
                auto Player = (ASTExtraPlayerCharacter *)Actor;
                
                float Distance = localPlayer->GetDistanceTo(Player) / 100.0f;
                if (Distance > Config.Meter)
                    continue;
       
                    if (Player->PlayerKey == localPlayer->PlayerKey)
                    continue;
     
                    if (Player->TeamID == localPlayer->TeamID)
                    continue;
             
                    if (Player->bDead)
                    continue;
                
                if (Config.BulletTracking.IgnoreKnocked) {
                    if (Player->Health == 0.0f)
                        continue;
                }

                if (Config.BulletTracking.VisCheck) {
                    if (!localController->LineOfSightTo(Player, {0, 0, 0}, true))
                        continue;
                }

                
       
                // --- Modification Start ---
                // Head ki jagah Spine_02 use karenge FOV check ke liye 
                // Taaki selection center-mass (body) par rahe
                FVector TargetBonePos = Player->GetBonePos("spine_02", {}); 
                FVector2D BoneSc;

                if (W2S(TargetBonePos, &BoneSc))
                {
                    // Screen ke center se bone ki doori nikalne ke liye
                    FVector2D screenCenter = FVector2D((float)(glWidth / 2), (float)(glHeight / 2));
                    
                    // Agar point FOV ke andar hai
                    if (isInsideFOVs((int)BoneSc.X, (int)BoneSc.Y)) 
                    {
                        float dist = FVector2D::Distance(screenCenter, BoneSc);

                        // Sabse nazdeek wala target (Crosshair ke pass) select karega
                        if (dist < max) {
                            max = dist;
                            result = Player;
                        }
                    }
                }
                // --- Modification End ---
            }
        }
    }

    return result;
}


#include <vector>
#include <string>
#include <algorithm>

float Random[11] = {0.9f, 1.0f, 1.1f, 1.2f, 1.3f, 1.4f, 1.5f, 1.6f, 1.7f, 1.9f, 2.0f};

// Helper: Convert strength (0-100) to smoothing value
// Higher strength = lower smoothing (faster lock)
float GetStrengthSmoothing(float strength) {
    if (strength <= 0.0f) return 20.0f;      // Very smooth, barely noticeable
    if (strength >= 100.0f) return 0.8f;     // Very snappy
    // Map: 0->20, 100->0.8
    return 20.0f - ((strength / 100.0f) * 19.2f);
}

void (*PunisherBulletInner)(uintptr_t Weapon, FVector StartLoc, FRotator StartRot, int ShootID);
void xPunisherBulletInner(uintptr_t Weapon, FVector StartLoc, FRotator StartRot, int ShootID){
    if (!Config.BulletTracking.Enable) {
        return PunisherBulletInner(Weapon, StartLoc, StartRot, ShootID);
    }

    auto Target = GetTargetBySpine();
    if (!Target) {
        return PunisherBulletInner(Weapon, StartLoc, StartRot, ShootID);
    }

    // ========== GET STRENGTH VALUE ==========
    float strength = Config.BulletTracking.Strength;
    if (strength < 0.0f) strength = 0.0f;
    if (strength > 100.0f) strength = 100.0f;

    // If strength is very low, barely track (looks legit)
    if (strength <= 5.0f) {
        return PunisherBulletInner(Weapon, StartLoc, StartRot, ShootID);
    }

    std::vector<std::string> targetBones = { 
        "spine_03", 
        "spine_02", 
        "pelvis", 
        "upperarm_l", 
        "upperarm_r" 
    };

    int boneIndex = ShootID % targetBones.size(); 
    FVector targetAimPos = Target->GetBonePos(targetBones[boneIndex].c_str(), {});

    auto WeaponManagerComponent = g_LocalPlayer->WeaponManagerComponent;
    if (!WeaponManagerComponent) {
        return PunisherBulletInner(Weapon, StartLoc, StartRot, ShootID);
    }

    auto CurrentWeaponReplicated = (ASTExtraShootWeapon*)WeaponManagerComponent->CurrentWeaponReplicated;
    if (!CurrentWeaponReplicated) {
        return PunisherBulletInner(Weapon, StartLoc, StartRot, ShootID);
    }

    float distance = g_LocalPlayer->GetDistanceTo(Target);
    float BulletFireSpeed = CurrentWeaponReplicated->GetBulletFireSpeedFromEntity();

    if (BulletFireSpeed < 1.0f) BulletFireSpeed = 1.0f;

    float timeToTravel = distance / BulletFireSpeed;

    FVector LinearVelocity = Target->CurrentVehicle
        ? Target->CurrentVehicle->ReplicatedMovement.LinearVelocity
        : Target->GetVelocity();

    // Prediction accuracy scales with strength
    float predictionFactor = 0.6f + (strength / 100.0f) * 0.4f;
    FVector Velocity = UKismetMathLibrary::Multiply_VectorFloat(LinearVelocity, timeToTravel * predictionFactor);
    targetAimPos.X += Velocity.X;
    targetAimPos.Y += Velocity.Y;
    targetAimPos.Z += Velocity.Z;

    // ========== STRENGTH-BASED SMOOTHING ==========
    float baseSmoothing = GetStrengthSmoothing(strength);
    
    static int index = 0;
    index = GetIndex(index, 11);
    float randomSmoothing = Random[index];
    
    float finalSmoothing = baseSmoothing * randomSmoothing;
    if (finalSmoothing < 0.5f) finalSmoothing = 0.5f;
    if (finalSmoothing > 20.0f) finalSmoothing = 20.0f;

    FRotator gunRotation = StartRot;
    FRotator aimRotation = ToRotator(StartLoc, targetAimPos);

    aimRotation.Pitch -= gunRotation.Pitch;
    aimRotation.Yaw -= gunRotation.Yaw;
    aimRotation.Roll = 0.0f;

    clampAngles(aimRotation);

    // Clamp for stability
    aimRotation.Pitch = std::max(-89.0f, std::min(89.0f, aimRotation.Pitch));
    aimRotation.Yaw   = std::max(-180.0f, std::min(180.0f, aimRotation.Yaw));

    // Apply smoothing
    gunRotation.Pitch += aimRotation.Pitch / finalSmoothing;
    gunRotation.Yaw += aimRotation.Yaw / finalSmoothing;
    gunRotation.Roll = 0.0f;

    return PunisherBulletInner(Weapon, StartLoc, gunRotation, ShootID);
}