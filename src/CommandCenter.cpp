#include "CommandCenter.h"
#include <ciso646>
#include <ostream>
#include <stdexcept>

CommandCenter::CommandCenter(int maxModules, double initialResources,
    std::shared_ptr<ILogger> logger)
    : station_(std::make_unique<Station>(maxModules)),
    resources_(initialResources),
    logger_(std::move(logger)) {
    if (initialResources < 0.0) {
        throw std::invalid_argument("Initial resources must be non-negative");
    }
}

Station& CommandCenter::getStation() { return *station_; }
const Station& CommandCenter::getStation() const { return *station_; }

void CommandCenter::setEnvironment(std::unique_ptr<Environment> env) {
    if (not env) throw std::invalid_argument("Environment must not be null");
    environment_ = std::make_unique<EnvironmentProxy>(std::move(env));
}

CommandCenter& CommandCenter::operator+=(double amount) {
    if (amount > 0.0) resources_ += amount;
    return *this;
}

double CommandCenter::getResources() const { return resources_; }

bool CommandCenter::consumeResources(double amount) {
    if (amount < 0.0) return false;
    if (resources_ + 1e-9 < amount) return false;
    resources_ -= amount;
    if (resources_ < 0.0) resources_ = 0.0;
    return true;
}

double CommandCenter::getConsumptionModifier() const {
    return environment_ ? environment_->getConsumptionModifier() : 1.0;
}

std::string CommandCenter::getEnvironmentName() const {
    return environment_ ? environment_->getName() : "None";
}

void CommandCenter::transferEnergy(int fromId, int toId) {
    try {
        Module& from = station_->findById(fromId);
        Module& to = station_->findById(toId);
        if (from.getCategory() == "Energy" and from.isActive()) {
            from >> to;
            std::cout << "Energy transferred from " << fromId << " to " << toId << "\n";
        }
        else {
            std::cout << "Source module cannot transfer energy.\n";
        }
    }
    catch (const std::exception& e) {
        std::cout << "Transfer error: " << e.what() << "\n";
    }
}

void CommandCenter::addModule(std::unique_ptr<Module> mod) {
    if (not mod) throw std::invalid_argument("Module must not be null");
    mod->subscribe(this);
    station_->addModule(std::move(mod));
}

void CommandCenter::onModuleEvent(const ModuleEvent& event) {
    std::string source = "STATION";
    try {
        Module& m = station_->findById(event.moduleId);
        source = "MODULE:" + m.getType();
    }
    catch (...) {}

    if (event.type == EventType::Destroyed) {
        if (logger_) {
            logger_->log(LogEvent::create("ALERT", source, "Module destroyed!"));
        }
        int oxygen = 0;
        for (auto& m : *station_) {
            if (m.getCategory() == "Residential" and m.isActive()
                and m.getState() != ModuleState::Destroyed) {
                oxygen += m.getCapacity().getValue();
            }
        }
        if (oxygen < 15 and logger_) {
            logger_->log(LogEvent::create("ALERT", "STATION",
                "Oxygen level below 15%"));
        }
        station_->markForRemoval(event.moduleId);
    }
    else if (event.type == EventType::Damaged) {
        if (logger_) {
            int durability = 0;
            int maxDurability = 0;
            try {
                Module& m = station_->findById(event.moduleId);
                durability = m.getDurability().getCurrent();
                maxDurability = m.getDurability().getMax();
            }
            catch (...) {}
            if (durability <= 20) {
                std::string msg = "Critical damage! Durability "
                    + std::to_string(durability) + "/" + std::to_string(maxDurability);
                logger_->log(LogEvent::create("ALERT", source, msg));
            }
            else {
                logger_->log(LogEvent::create("WARNING", source,
                    "Damaged by " + std::to_string(event.damage)));
            }
        }
    }
}

void CommandCenter::tick(int tickNum) {
    if (environment_) {
        for (auto& mod : *station_) {
            environment_->applyEffect(mod, tickNum);
            mod.generateEnergy(5.0);
        }
        station_->processPendingRemovals();
    }
}

void CommandCenter::processRemovals() {
    station_->processPendingRemovals();
}

std::ostream& operator<<(std::ostream& os, const CommandCenter& center) {
    os << "CommandCenter(energy=" << center.getResources()
        << ", environment=" << center.getEnvironmentName()
        << ", modules=" << center.getStation().size() << ")";
    return os;
}