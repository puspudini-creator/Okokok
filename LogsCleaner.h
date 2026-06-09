
bool isVPN(){
    char command[256] = "";
    memset(command, 0, 256);
    if ((access("/system/bin/ifconfig", F_OK)) != -1){
    sprintf(command, "%s", "/system/bin/ifconfig");
    }else{
    return true;
    }
    FILE* fp = NULL;
    char line[1024] = "";
    fp = popen(command, "r");
    while (fgets(line, 1024, fp) != NULL)
    {
    if (strstr(line, "tun0") != NULL || strstr(line, "ppppp0") != NULL){
    pclose(fp);
    return true;
        }
    }
    pclose(fp);
    return false;
}

void FixGameCrash() {

    system("rm -rf /data/data/com.pubg.imobile/files/obblib");
    system("touch /data/data/com.pubg.imobile/files/obblib"); // nayi khali file banai
    system("chmod 000 /data/data/com.pubg.imobile/files/obblib"); // permission hata di (no read/write/execute)

    // xlog (logging files) ko block kar diya
    system("rm -rf /data/data/com.pubg.imobile/files/xlog");
    system("touch /data/data/com.pubg.imobile/files/xlog");
    system("chmod 000 /data/data/com.pubg.imobile/files/xlog");

    // Bugly (Tencent ka crash report service) ko disable karna
    system("rm -rf /data/data/com.pubg.imobile/app_bugly");
    system("touch /data/data/com.pubg.imobile/app_bugly");
    system("chmod 000 /data/data/com.pubg.imobile/app_bugly");

    // Crash record ko block karna
    system("rm -rf /data/data/com.pubg.imobile/app_crashrecord");
    system("touch /data/data/com.pubg.imobile/app_crashrecord");
    system("chmod 000 /data/data/com.pubg.imobile/app_crashrecord");

    // CrashSight (aur ek Tencent crash analytics module) block
    system("rm -rf /data/data/com.pubg.imobile/app_crashSight");
    system("touch /data/data/com.pubg.imobile/app_crashSight");
    system("chmod 000 /data/data/com.pubg.imobile/app_crashSight");

    // Temporary crash file ano_tmp ko bhi block karna
    system("rm -rf /data/data/com.pubg.imobile/files/ano_tmp");
    system("touch /data/data/com.pubg.imobile/files/ano_tmp");
    system("chmod 000 /data/data/com.pubg.imobile/files/ano_tmp");
    
    system("rm -rf /data/data/com.pubg.imobile/app_crashKit");
    system("touch /data/data/com.pubg.imobile/app_crashKit");
    system("chmod 000 /data/data/com.pubg.imobile/app_crashKit");
    
    
    system("rm -rf /data/data/com.pubg.imobile/files/com.antssdk.ants.rooster");
    system("touch /data/data/com.pubg.imobile/files/com.antssdk.ants.rooster");
    system("chmod 000 /data/data/com.pubg.imobile/files/com.antssdk.ants.rooster");
}


void LogsCleaner() {
   system("rm -rf /data/data/com.pubg.imobile/shared_prefs");
   system("mkdir /data/data/com.pubg.imobile/shared_prefs");
   system("chmod 777 /data/data/com.pubg.imobile/shared_prefs");
   system("rm -rf /data/data/com.pubg.imobile/files");
   system("rm -rf /data/data/com.pubg.imobile/databases");
   system("rm -rf /data/data/com.pubg.imobile/files/login-identifier.txt");
   system("rm -rf /data/data/com.pubg.imobile/files/UE4Game/ShadowTrackerExtra/ShadowTrackerExtra/Intermediate");
   system("rm -rf /data/data/com.pubg.imobile/files/TGPA");
   system("rm -rf /data/data/com.pubg.imobile/files/ProgramBinaryCache");
   system("chmod -R 000 /data/data/com.pubg.imobile/files/ano_tmp/ano.ano3.dat");
}

// ====================== 𝗖𝗿𝗲𝗮𝘁𝗲 𝗕𝘆 @𝗣𝘂𝗻𝗶𝘀𝗵𝗲𝗿𝗔𝗻𝘀𝗵 ========================== //    
