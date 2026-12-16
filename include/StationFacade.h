#pragma once
#include "StationMediator.h"
#include "CommandCenter.h"
#include "Logging.h"
#include <string>
#include <memory>
#include <vector>

class Handler;

class StationFacade {
private:
    StationMediator mediator_;
    std::vector<std::unique_ptr<Handler>> handlers_;
    Handler* first_ = nullptr;
    std::shared_ptr<LoggingProxy> logger_;

    void buildChain();

public:
    explicit StationFacade(CommandCenter& center,
        std::shared_ptr<LoggingProxy> logger = nullptr);
    ~StationFacade();

    LoggingProxy* getLogger() { return logger_.get(); }

    std::string activateModule(int target);
    std::string deactivateModule(int target);
    std::string moveModule(int target, int newIndex);
    std::string repairModule(int target);
    std::string distributeEnergy(int target, double amount);
    std::string startResearch(int target);
    std::string buildModule(const std::string& type, const std::string& name);
    std::string getStatus();
    std::string getStatus(int target);
    std::string listModules();

    std::string tick(int tickNum);
    std::string damageModule(int target, int amount);
    std::string setEnvironment(const std::string& name);

    void processInput(std::string& input);
};