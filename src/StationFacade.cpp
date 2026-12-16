#include "StationFacade.h"
#include "Chain.h"
#include <iostream>
#include <sstream>

StationFacade::StationFacade(CommandCenter& center,
    std::shared_ptr<LoggingProxy> logger)
    : mediator_(center, logger.get()), logger_(std::move(logger)) {
    buildChain();
}

StationFacade::~StationFacade() = default;

void StationFacade::buildChain() {
    auto append = [this](std::unique_ptr<Handler> handler) {
        Handler* raw = handler.get();
        if (not handlers_.empty()) {
            handlers_.back()->setNext(raw);
        }
        else {
            first_ = raw;
        }
        handlers_.push_back(std::move(handler));
        };

    append(std::make_unique<SetLoggerHandler>(this));
    append(std::make_unique<SetFormatHandler>(this));
    append(std::make_unique<ListModulesHandler>(this));

    append(std::make_unique<ActivateHandler>(this));
    append(std::make_unique<DeactivateHandler>(this));
    append(std::make_unique<MoveHandler>(this));
    append(std::make_unique<RepairHandler>(this));
    append(std::make_unique<EnergyHandler>(this));
    append(std::make_unique<ResearchHandler>(this));
    append(std::make_unique<BuildHandler>(this));
    append(std::make_unique<StatusHandler>(this));
    append(std::make_unique<TickHandler>(this));
    append(std::make_unique<DamageHandler>(this));
    append(std::make_unique<EnvironmentHandler>(this));
    append(std::make_unique<HelpHandler>(this));
}

std::string StationFacade::activateModule(int target) { return mediator_.activateModule(target); }
std::string StationFacade::deactivateModule(int target) { return mediator_.deactivateModule(target); }
std::string StationFacade::moveModule(int t, int n) { return mediator_.moveModule(t, n); }
std::string StationFacade::repairModule(int target) { return mediator_.repairModule(target); }
std::string StationFacade::distributeEnergy(int t, double a) { return mediator_.distributeEnergy(t, a); }
std::string StationFacade::startResearch(int target) { return mediator_.startResearch(target); }
std::string StationFacade::buildModule(const std::string& t, const std::string& n) {
    return mediator_.buildModule(t, n);
}
std::string StationFacade::getStatus() { return mediator_.getStatus(); }
std::string StationFacade::getStatus(int target) { return mediator_.getStatus(target); }
std::string StationFacade::listModules() { return mediator_.listModules(); }
std::string StationFacade::tick(int n) { return mediator_.tick(n); }
std::string StationFacade::damageModule(int t, int a) { return mediator_.damageModule(t, a); }
std::string StationFacade::setEnvironment(const std::string& n) {
    return mediator_.setEnvironment(n);
}

void StationFacade::processInput(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    iss >> cmd;
    bool skipLog = (cmd == "set_logger" or cmd == "set_format");

    if (logger_ and not skipLog and not cmd.empty()) {
        logger_->log(LogEvent::create("INFO", "USER", input));
    }

    if (not first_ or not first_->handle(input)) {
        std::cout << "Unknown command. Type help.\n";
    }
}