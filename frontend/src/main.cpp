/*
 * Copyright (c) 2026 boxart-nx contributors
 * Distributed under the terms of the GNU General Public License v2
 */

#include <switch.h>
#include <borealis.hpp>
#include <cstdio>
#include "main_activity.hpp"

extern "C" {
void boxartBootLog(const char* message);
bool boxartStartupDirectoriesReady(void);
Result boxartStartupSocketResult(void);
Result boxartStartupRomfsResult(void);
}

static void LogResult(const char* name, Result result) {
    char line[128];
    std::snprintf(line, sizeof(line), "%s: %s (0x%08x)", name, R_SUCCEEDED(result) ? "ok" : "failed", (unsigned)result);
    boxartBootLog(line);
}

int main(int argc, char* argv[]) {
    boxartBootLog("startup: main entered");

    if (!boxartStartupDirectoriesReady()) {
        boxartBootLog("startup failed: config directories unavailable");
        return 1;
    }

    Result rc = boxartStartupSocketResult();
    LogResult("socket startup check", rc);
    if (R_FAILED(rc)) {
        brls::Logger::error("Failed to initialize socket service: {:#x}", rc);
        return 1;
    }

    rc = boxartStartupRomfsResult();
    LogResult("RomFS startup check", rc);
    if (R_FAILED(rc)) {
        brls::Logger::error("Failed to initialize RomFS: {:#x}", rc);
        return 1;
    }

    // Initialize NS service for application metadata access
    rc = nsInitialize();
    LogResult("nsInitialize", rc);
    if (R_FAILED(rc)) {
        brls::Logger::error("Failed to initialize ns service: {:#x}", rc);
        return 1;
    }

    // Set Borealis logging
    brls::Logger::setLogLevel(brls::LogLevel::LOG_INFO);

    // Initialize Borealis framework
    if (!brls::Application::init()) {
        brls::Logger::error("Unable to initialize Borealis");
        boxartBootLog("startup failed: brls::Application::init");
        nsExit();
        return 1;
    }
    boxartBootLog("startup: brls::Application::init complete");

    brls::Application::createWindow("boxart-nx");
    boxartBootLog("startup: createWindow complete");

    // Push Main Horizon OS Activity
    brls::Application::pushActivity(new BoxArt::MainActivity());
    boxartBootLog("startup: MainActivity pushed");

    // Main event loop
    while (brls::Application::mainLoop())
        ;

    // Clean exit
    nsExit();
    boxartBootLog("startup: clean exit");
    return 0;
}
