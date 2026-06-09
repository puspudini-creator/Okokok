// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //


if (g_LocalPlayer != 0){
if (Config.Cross) {
auto WeaponManagerComponent = localPlayer->WeaponManagerComponent;
if (WeaponManagerComponent) {                        
auto propSlot = WeaponManagerComponent->GetCurrentUsingPropSlot();                          
if ((int) propSlot.GetValue() >= 1 && (int) propSlot.GetValue() <= 3) {                               
auto CurrentWeaponReplicated = (ASTExtraShootWeapon *) WeaponManagerComponent->CurrentWeaponReplicated;                             
if (CurrentWeaponReplicated) {                                
auto ShootWeaponComponent = CurrentWeaponReplicated->ShootWeaponComponent;
if (ShootWeaponComponent) {
UShootWeaponEntity *ShootWeaponEntityComponent = ShootWeaponComponent->ShootWeaponEntityComponent;
if (ShootWeaponEntityComponent) {                                           
if (Config.Cross) {                                               
ShootWeaponEntityComponent->GameDeviationFactor = 0.0f;
            }                                                
           }
          }
         }
        }
       }
      }
     }     
     
           if (Config.XHitEffect)
            {
                               
                if (localPlayer->bIsWeaponFiring || localPlayer->bIsGunADS)
                {
                    auto myHUD = (ASurviveHUD*)localController->MyHUD;
                    if (!myHUD)
                        continue;

                    auto hitPerformPtr = &myHUD->HitPerform;
                    if (!hitPerformPtr)
                        continue;

                    uintptr_t hitPerformAddress =
                        *(uintptr_t*)(uintptr_t)hitPerformPtr;

                    if (!hitPerformAddress)
                        continue;

                    float maxImpact = 3999.0f;

                    *(float*)(hitPerformAddress + 0x10) = maxImpact;
                    *(float*)(hitPerformAddress + 0x50) = maxImpact;
                    *(float*)(hitPerformAddress + 0x90) = maxImpact;
                    *(float*)(hitPerformAddress + 0xD0) = maxImpact;

                    float time = fmodf(clock() * 0.001f, 6.28f);

                    float r = (sin(time) + 1.0f) * 0.5f;
                    float g = (sin(time + 2.0f) + 1.0f) * 0.5f;
                    float b = (sin(time + 4.0f) + 1.0f) * 0.5f;

                    FLinearColor rainbowColor(r, g, b, 1.0f);

                    myHUD->SetHitPerformColor(
                        EHitPerformColorType::EHitPerformColor_Head,
                        rainbowColor
                    );

                    myHUD->SetHitPerformColor(
                        EHitPerformColorType::EHitPerformColor_Body,
                        rainbowColor
                    );
                }
            }
    
            
if (Config.Magic) {
uintptr_t Mesh = *(uintptr_t *)((uintptr_t)localPlayer + 0x510);
if (Mesh != 0){
uintptr_t Skeletal = *(uintptr_t *)(Mesh + 0x980);
if (Skeletal != 0){
uintptr_t Asset = *(uintptr_t *)(Skeletal + 0x138);
if (Asset != 0){
uintptr_t ArraySkeletal = *(uintptr_t *)(Asset + 0x38);
if (ArraySkeletal != 0){
uintptr_t SkeletalBodySetup = *(uintptr_t *)(ArraySkeletal + sizeof(uintptr_t) * 14);
if (SkeletalBodySetup != 0){
uintptr_t BoxElems = *(uintptr_t *)(SkeletalBodySetup + 0x28 + 0x30);
if (BoxElems != 0){
*(float *)(BoxElems + 0x98) = 120.0f;
*(float *)(BoxElems + 0x9C) = 120.0f;
*(float *)(BoxElems + 0xA0) = 170.0f;
}}}}}}}            
            
                      
if (GetWorld() && g_LocalPlayer) {
    if (Config.Landing) 
    {
        // Feature ON hai
        int check = 0; // check ko declare karna zaroori hai
        auto Para = (uintptr_t)g_LocalPlayer + 0x46E8;
        Tools::PVM_ReadAddr((void*)(Para), &check, sizeof(check));
        
        if (check == 65794) {
            GetWorld()->PersistentLevel->WorldSettings->MinUndilatedFrameTime = 0.100f; // Fast Landing
        } else {
            GetWorld()->PersistentLevel->WorldSettings->MinUndilatedFrameTime = 0.0005f; // Normal
        }
    } 
    else 
    {
        // 2. Feature OFF hone par sab normal karna zaroori hai
        GetWorld()->PersistentLevel->WorldSettings->MinUndilatedFrameTime = 0.0005f;
    }
}

/*
if (Config.Landing && GetWorld() && localPlayer)
    {
        int check = 0;
        Tools::PVM_ReadAddr((void*)((uintptr_t)localPlayer + 0x46E8), &check, sizeof(check));
        GetWorld()->PersistentLevel->WorldSettings->MinUndilatedFrameTime = (check == 65794) ? 0.110f : 0.0005f;
    }  */   
    
// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //    
     
if (Config.HighRisk.IPad){
localPlayer->ThirdPersonCameraComponent->SetFieldOfView(Config.Ipads);
}  

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //    
