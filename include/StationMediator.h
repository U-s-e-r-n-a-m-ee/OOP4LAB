#pragma once
#include "CommandCenter.h"
#include "Module.h"
#include "Logging.h"
#include <string>

class StationMediator {
private:
    CommandCenter& center_;
    StandardModuleFactory standardFactory_;
    ILogger* logger_ = nullptr;

    Module& resolveModule(int token);
    bool requestEnergy(Module& requester, double needed);
    std::string formatModule(const Module& module) const;

public:
    explicit StationMediator(CommandCenter& center, ILogger* logger = nullptr);

    std::string activateModule(int token);
    std::string deactivateModule(int token);
    std::string moveModule(int token, int newIndex);
    std::string repairModule(int token);
    std::string distributeEnergy(int token, double amount);
    std::string startResearch(int token);
    std::string buildModule(const std::string& type, const std::string& name);
    std::string getStatus();
    std::string getStatus(int token);
    std::string listModules();

    std::string tick(int tickNum);
    std::string damageModule(int target, int amount);
    std::string setEnvironment(const std::string& name);
};