#include <switch.h>

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

static Result socket_result;
static Result romfs_result;
static bool directories_ready;
static int nxlink_sock = -1;

void boxartBootLog(const char* message)
{
    FILE* log = fopen("sdmc:/config/boxart-nx/boot.log", "a");
    if (!log)
        return;

    fprintf(log, "%s\n", message);
    fflush(log);
    fclose(log);
}

static bool ensure_directory(const char* path)
{
    if (mkdir(path, 0777) == 0)
        return true;

    if (errno != EEXIST)
        return false;

    struct stat status;
    return stat(path, &status) == 0 && S_ISDIR(status.st_mode);
}

static bool create_config_directories(void)
{
    bool config_ok = ensure_directory("sdmc:/config");
    bool app_ok = ensure_directory("sdmc:/config/boxart-nx");
    bool covers_ok = ensure_directory("sdmc:/config/boxart-nx/covers");
    bool import_ok = ensure_directory("sdmc:/config/boxart-nx/import");
    bool cache_ok = ensure_directory("sdmc:/config/boxart-nx/cache");

    boxartBootLog(config_ok ? "mkdir sdmc:/config: ok" : "mkdir sdmc:/config: failed");
    boxartBootLog(app_ok ? "mkdir sdmc:/config/boxart-nx: ok" : "mkdir sdmc:/config/boxart-nx: failed");
    boxartBootLog(covers_ok ? "mkdir sdmc:/config/boxart-nx/covers: ok" : "mkdir sdmc:/config/boxart-nx/covers: failed");
    boxartBootLog(import_ok ? "mkdir sdmc:/config/boxart-nx/import: ok" : "mkdir sdmc:/config/boxart-nx/import: failed");
    boxartBootLog(cache_ok ? "mkdir sdmc:/config/boxart-nx/cache: ok" : "mkdir sdmc:/config/boxart-nx/cache: failed");

    return config_ok && app_ok && covers_ok && import_ok && cache_ok;
}

static void log_result(const char* name, Result result)
{
    char line[128];
    snprintf(line, sizeof(line), "%s: %s (0x%08x)", name, R_SUCCEEDED(result) ? "ok" : "failed", (unsigned)result);
    boxartBootLog(line);
}

void userAppInit(void)
{
    appletLockExit();

    directories_ready = create_config_directories();
    boxartBootLog("startup: userAppInit");

    socket_result = socketInitializeDefault();
    log_result("socketInitializeDefault", socket_result);

    romfs_result = romfsInit();
    log_result("romfsInit", romfs_result);

#ifdef DEBUG
    nxlink_sock = nxlinkStdio();
#endif

    plInitialize(PlServiceType_User);
    setsysInitialize();
    setInitialize();
    psmInitialize();
    nifmInitialize(NifmServiceType_User);
    lblInitialize();
}

void userAppExit(void)
{
    lblExit();
    nifmExit();
    psmExit();
    setExit();
    setsysExit();
    plExit();

    if (R_SUCCEEDED(romfs_result))
        romfsExit();

    if (nxlink_sock != -1)
        close(nxlink_sock);

    if (R_SUCCEEDED(socket_result))
        socketExit();

    appletUnlockExit();
}

bool boxartStartupDirectoriesReady(void)
{
    return directories_ready;
}

Result boxartStartupSocketResult(void)
{
    return socket_result;
}

Result boxartStartupRomfsResult(void)
{
    return romfs_result;
}
