bool Aim;
bool Visual;
bool World;
//float FOVsize = 150;
float aimSpeed = 2.0f;
//float recoilCompensationFactor = 1.0;
//float Range = 150;
float carFlyZ;
float carSpeedX;
float Speed_Aim = 2.0f;
float SetCrosshair;
float Range = 500;
bool AimHead = false, AimBody = false;
int trackingType = 1;
//int scopeAndFire = 0;

enum EAim {
  Distance = 0,
  Croshhair = 1
};

enum EAimTarget {
    Head = 0,
    Chest = 1
};

enum EEsp {
  EspTop = 0,
  EspBelow = 1,
  EspNone = 3
  
};

enum ECount {
  Count =0,
  Countb = 1,
  Countc = 2
  
};

enum EAimTrigger {
    None = 0,
    Shooting = 1,
    Scoping = 2,
    Both = 3,
    Any = 4
};

std::map<int, bool> Items;
std::map<int, float *> ItemColors;

static float chestY = 25.0f;
bool BTBUTTON;

struct sConfig {
    bool LOGOBYPASS;
    bool Logo = true;
    bool LogoKmkl;
    bool Hassan;
    bool Bypass = true;
    bool ExtraProtection = true;
    bool Bypass1 = true;
    bool Magic;
    bool XHitEffect;
    bool Landing;
    bool ShowDamage;
    bool EnemyWepon;
    bool Carfly;
    bool CrazyCar;
    //bool IslandB;
    bool Ipad2;
    float Ipads;
    float Skill;
    float Skill1;
    bool XXX;
    bool XXX2;
    float Skill3;
    float Skill4;
    float Skill2;
    bool FPS;
    float Recc;
    float Line;
    float Prid;
    float Pridd;
    float Skeleton; 
    float Meter;
    float MeterAimbot;
    float RadarX;
    float RadarY;
    float Loot;
bool Antiban;
bool GRW4;
bool IgnoreKnocked;
bool VisCheck;
bool IgnoreBots;
bool Linee;
bool Radar;
bool Health;
bool Name;
bool Distance;
bool TeamID;
bool Weapon;
bool Malik;
bool Malik2;
bool Dbox;
bool LootBox;
bool Ping;
bool LootI;
bool NoBot;
bool Alert;
bool Air;
bool Warning;
bool Genn;
bool ShowVehicle;
bool VehicleFuel;
bool Small;
bool Cross;
bool Ipad;
bool Unlock;
bool Less;
bool Skeletonn;
bool Plane;
bool VehicleHealth;
bool info;
bool autowalljump;
bool autoall;
bool Fovb;
bool GameInfo;
bool bypasss;
bool BypassLogo;
bool SpawanByp;
    
    struct sESPMenu {
        bool Line;
        bool Wpon;
        bool Box;
        bool Skeleton;
        bool island;
        bool Health;
        bool ShowKnockedHealth;
        bool Name;
        bool Distance;
        bool TeamID;
        bool Weapon;
        bool Dbox;
        bool Radar;
        bool Offsc;
        bool Genn;
        
        bool NoBot;
        bool Loot;

        EEsp By;
        ECount Byy;
    };
    sESPMenu ESPMenu;


    struct sHighRisk {
        bool Shake;
        bool Recoil;
        bool Deleted = true;
        bool Instant;
        bool Ghost;
        bool Para;
        bool Cross;
        bool IPad;
        bool CrouchFlash;
        bool HitEffect;
    };
    sHighRisk HighRisk{0};
    struct sVehicleESP {
        bool ShowVehicle;
        bool ShowDistance;
    };
    sVehicleESP VehicleESP{0};
     struct sAimMenu {
        bool Enable;
       // EAimBy AimBy;
        EAimTarget Target;
        EAimTrigger Trigger;       
        bool RecoilComparison;
        float Recc;
        float Line;
        bool Prediction;
        float Cross;
        float Meter;
        float MeterBT;
        
        bool IgnoreKnocked;
        bool IgnoreBots;
        bool VisCheck;
        bool Crozn1;
        bool Crozn2;
        bool Crozn3;
        bool Pred;
    };
    sAimMenu SilentAim{0};
    sAimMenu AimBot{0};

        struct sWeaponAim {
        bool Enable;
        float Cross;
        EAimTarget Target;
        EAimTrigger Trigger;
        bool IgnoreKnocked;
        bool IgnoreBot;
        bool VisCheck;
        bool RecoilComparison;
        float Line;
        float Position;
        float Strength;

    };
    sWeaponAim BulletTracking{0};
    
    
    
       struct sOTHER {
        bool FPS;
    };
    sOTHER OTHER{0};

    struct sColorsESP {
        float *Text;
    float *Menucolour;
        float *Line;
        float *Box;
        float *Linebot1;
        float *Line1;
        float *Visline;
        float *Boxbot;
        float *Name;
        float *Distance;
        float *Skeleton;
         float *Skeletonbot;
         float *Skeletonnon;
         float *BotNn;
         float *BotNv;
         float *PotNn;
         float *PotNv;
         
         float *nonbot;
       //  float *Radar;
          float *Linebot;
        float *Count;
        float *Vehicle;
        float *Fov;
        float *ImColor;
        float *aimbot;
        
    };
    sColorsESP ColorsESP{0};
};

sConfig Config{0};
