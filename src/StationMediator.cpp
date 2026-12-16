#include "StationMediator.h"
#include "Environment.h"
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {
    std::string toLower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
            });
        return s;
    }
}

StationMediator::StationMediator(CommandCenter& center, ILogger* logger)
    : center_(center), logger_(logger) {
}

Module& StationMediator::resolveModule(int token) {
    Station& station = center_.getStation();
    if (token >= 0 and token < station.size()) {
        return station.getByIndex(token);
    }
    return station.findById(token);
}

bool StationMediator::requestEnergy(Module& requester, double needed) {
    if (needed <= 0.0) return true;
    double available = 0.0;
    for (auto& mod : center_.getStation()) {
        if (&mod == &requester) continue;
        if (mod.getCategory() == "Energy" and mod.isActive() and
            mod.getState() != ModuleState::Destroyed) {
            available += mod.getStoredEnergy();
        }
    }
    if (available + 1e-9 < needed) return false;
    for (auto& mod : center_.getStation()) {
        if (needed <= 0.0) break;
        if (&mod == &requester) continue;
        if (mod.getCategory() == "Energy" and mod.isActive() and
            mod.getState() != ModuleState::Destroyed) {
            double take = std::min(mod.getStoredEnergy(), needed);
            if (take > 0.0 and mod.consumeStoredEnergy(take)) {
                requester.addStoredEnergy(take);
                needed -= take;
            }
        }
    }
    return needed <= 1e-9;
}

std::string StationMediator::activateModule(int token) {
    Module& m = resolveModule(token);
    if (m.getState() == ModuleState::Destroyed)
        throw std::runtime_error("Destroyed module cannot be activated");
    if (m.getDurability().getCurrent() <= 0)
        throw std::runtime_error("Module has zero durability");
    if (m.getState() == ModuleState::Emergency)
        throw std::runtime_error("Emergency module must be repaired before activation");
    if (m.isActive())
        throw std::runtime_error("Module is already active");
    m.activate();
    if (not m.isActive()) throw std::runtime_error("Activation failed");
    std::ostringstream oss;
    oss << "Module " << m.getId() << " activated.";
    return oss.str();
}

std::string StationMediator::deactivateModule(int token) {
    Module& m = resolveModule(token);
    if (not m.isActive()) throw std::runtime_error("Module is already inactive");
    m.deactivate();
    std::ostringstream oss;
    oss << "Module " << m.getId() << " deactivated.";
    return oss.str();
}

std::string StationMediator::moveModule(int token, int newIndex) {
    Module& m = resolveModule(token);
    int id = m.getId();
    int oldPos = m.getPosition();
    std::string modType = m.getType();
    Station& station = center_.getStation();

    if (newIndex < 0 or newIndex >= station.size())
        throw std::runtime_error("New position is out of range");
    if (oldPos == newIndex) {
        std::ostringstream oss;
        oss << "Module " << id << " already at position " << newIndex << ".";
        return oss.str();
    }
    station.moveModule(id, newIndex);
    if (logger_) {
        logger_->log(LogEvent::create("INFO", "STATION",
            "Module " + modType + " moved to position " + std::to_string(newIndex)));
    }
    std::ostringstream oss;
    oss << "Module " << id << " moved to position " << newIndex << ".";
    return oss.str();
}

std::string StationMediator::repairModule(int token) {
    Module& m = resolveModule(token);
    std::string modType = m.getType();
    if (m.getState() == ModuleState::Destroyed)
        throw std::runtime_error("Destroyed module cannot be repaired");
    int missing = m.getDurability().getMax() - m.getDurability().getCurrent();
    if (missing <= 0) throw std::runtime_error("Module is already fully repaired");
    double cost = static_cast<double>(missing);
    if (not center_.consumeResources(cost))
        throw std::runtime_error("Not enough energy/resources for repair");
    m.repair(missing);
    if (logger_) {
        logger_->log(LogEvent::create("INFO", "STATION",
            "Module " + modType + " repaired by " + std::to_string(missing)));
    }
    std::ostringstream oss;
    oss << "Module " << m.getId() << " repaired by " << missing
        << " durability, spent " << cost << ".";
    return oss.str();
}

std::string StationMediator::distributeEnergy(int token, double amount) {
    if (not std::isfinite(amount) or amount <= 0.0)
        throw std::runtime_error("Energy amount must be positive");
    Module& m = resolveModule(token);
    std::string modType = m.getType();
    if (m.getState() == ModuleState::Destroyed)
        throw std::runtime_error("Cannot allocate energy to destroyed module");
    if (not center_.consumeResources(amount))
        throw std::runtime_error("Not enough energy reserve");
    m.addStoredEnergy(amount);
    if (logger_) {
        logger_->log(LogEvent::create("INFO", "MODULE:" + modType,
            "Energy request " + std::to_string(amount)));
    }
    std::ostringstream oss;
    oss << "Distributed " << amount << " energy to module " << m.getId()
        << ". Reserve: " << center_.getResources() << ".";
    return oss.str();
}

std::string StationMediator::startResearch(int token) {
    Module& m = resolveModule(token);
    std::string modType = m.getType();
    if (m.getCategory() != "Research")
        throw std::runtime_error("Only Research modules can start research");
    if (m.getState() == ModuleState::Destroyed)
        throw std::runtime_error("Destroyed module cannot start research");
    if (not m.isActive())
        throw std::runtime_error("Research module must be active");
    double envModifier = center_.getConsumptionModifier();
    double cost = std::ceil(m.getConsumption().getValue() * envModifier);
    if (cost <= 0.0) cost = 0.0;
    double have = m.getStoredEnergy();
    if (have + 1e-9 < cost) {
        double need = cost - have;
        if (not requestEnergy(m, need))
            throw std::runtime_error("Not enough energy for research");
    }
    if (not m.consumeStoredEnergy(cost))
        throw std::runtime_error("Not enough energy for research");
    if (logger_) {
        std::ostringstream lmsg;
        lmsg << "Research started, efficiency "
            << static_cast<int>(m.getEfficiency()) << "%";
        logger_->log(LogEvent::create("INFO", "MODULE:" + modType, lmsg.str()));
    }
    std::ostringstream oss;
    oss << "Research started on module " << m.getId()
        << ". Spent " << cost << " energy (environment modifier "
        << envModifier << ").";
    return oss.str();
}

std::string StationMediator::buildModule(const std::string& type, const std::string& name) {
    if (name.empty()) throw std::runtime_error("Module name must not be empty");
    Station& station = center_.getStation();
    if (not station.hasCapacity())
        throw std::runtime_error("Station has no free module slot");
    const double buildCost = 20.0;
    if (center_.getResources() + 1e-9 < buildCost)
        throw std::runtime_error("Not enough energy/resources for construction");
    std::string t = toLower(type);
    if (not (t == "crew" or t == "crewcabin" or
        t == "medical" or t == "medicalcabin" or
        t == "solar" or t == "solarmodule" or
        t == "reactor" or t == "reactormodule" or
        t == "biology" or t == "biologylab" or
        t == "physics" or t == "physicslab"))
        throw std::runtime_error("Unsupported module type");
    if (not center_.consumeResources(buildCost))
        throw std::runtime_error("Not enough energy/resources for construction");

    std::unique_ptr<Module> mod;
    if (t == "crew" or t == "crewcabin")       mod = standardFactory_.createCrewCabin();
    else if (t == "medical" or t == "medicalcabin") mod = standardFactory_.createMedicalCabin();
    else if (t == "solar" or t == "solarmodule")    mod = standardFactory_.createSolarModule();
    else if (t == "reactor" or t == "reactormodule") mod = standardFactory_.createReactorModule();
    else if (t == "biology" or t == "biologylab")    mod = standardFactory_.createBiologyLab();
    else if (t == "physics" or t == "physicslab")    mod = standardFactory_.createPhysicsLab();

    mod->setName(name);
    std::string modType = mod->getType();
    int id = mod->getId();
    int index = station.size();
    center_.addModule(std::move(mod));

    if (logger_) {
        logger_->log(LogEvent::create("INFO", "STATION",
            "New module " + modType + " added at index " + std::to_string(index)));
    }
    std::ostringstream oss;
    oss << "Built module " << id << " (" << name << ") at position "
        << index << ". Spent " << buildCost << ".";
    return oss.str();
}

std::string StationMediator::formatModule(const Module& module) const {
    std::ostringstream oss;
    oss << "  pos=" << module.getPosition() << " " << module;
    return oss.str();
}

std::string StationMediator::getStatus() {
    Station& station = center_.getStation();
    int oxygen = 0, totalCurrent = 0, totalMax = 0;
    for (auto& mod : station) {
        totalCurrent += mod.getDurability().getCurrent();
        totalMax += mod.getDurability().getMax();
        if (mod.getCategory() == "Residential" and mod.isActive() and
            mod.getState() != ModuleState::Destroyed) {
            oxygen += mod.getCapacity().getValue();
        }
    }
    double safety = totalMax > 0
        ? 100.0 * static_cast<double>(totalCurrent) / static_cast<double>(totalMax)
        : 100.0;
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1);
    oss << "Station status:\n"
        << "  environment=" << center_.getEnvironmentName() << "\n"
        << "  energyReserve=" << center_.getResources() << "\n"
        << "  oxygen=" << oxygen << "\n"
        << "  safety=" << safety << "%\n"
        << "  modules=" << station.size() << "\n";
    for (auto& mod : station) {
        oss << formatModule(mod) << "\n";
    }
    return oss.str();
}

std::string StationMediator::getStatus(int token) {
    Module& m = resolveModule(token);
    std::ostringstream oss;
    oss << "Module status:\n" << formatModule(m) << "\n";
    return oss.str();
}

std::string StationMediator::listModules() {
    Station& station = center_.getStation();
    std::ostringstream oss;
    oss << "Modules: ";
    for (int i = 0; i < station.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << "[" << i << "] " << station.getByIndex(i);
    }
    std::string msg = oss.str();
    if (logger_) {
        logger_->log(LogEvent::create("INFO", "STATION", msg));
    }
    return msg;
}

std::string StationMediator::tick(int tickNum) {
    if (tickNum < 0) throw std::runtime_error("Tick number must be non-negative");
    center_.tick(tickNum);
    if (logger_) {
        logger_->log(LogEvent::create("INFO", "STATION",
            "Tick " + std::to_string(tickNum) + " processed (env="
            + center_.getEnvironmentName() + ")"));
    }
    std::ostringstream oss;
    oss << "Tick " << tickNum << " processed. Environment: "
        << center_.getEnvironmentName() << ".";
    return oss.str();
}

std::string StationMediator::damageModule(int token, int amount) {
    if (amount <= 0) throw std::runtime_error("Damage amount must be positive");
    Module& m = resolveModule(token);
    if (m.getState() == ModuleState::Destroyed)
        throw std::runtime_error("Destroyed module cannot be damaged");
    m.damage(amount);
    std::ostringstream oss;
    oss << "Module " << m.getId() << " damaged by " << amount << ".";
    return oss.str();
}

std::string StationMediator::setEnvironment(const std::string& name) {
    std::string t = toLower(name);
    if (t == "earth" or t == "earthorbit") {
        center_.setEnvironment(std::make_unique<EarthOrbit>());
    }
    else if (t == "deep" or t == "deepspace") {
        center_.setEnvironment(std::make_unique<DeepSpace>());
    }
    else if (t == "asteroid" or t == "asteroidfield") {
        center_.setEnvironment(std::make_unique<AsteroidField>());
    }
    else {
        throw std::runtime_error("Unsupported environment");
    }
    if (logger_) {
        logger_->log(LogEvent::create("INFO", "STATION",
            "Environment changed to " + center_.getEnvironmentName()));
    }
    std::ostringstream oss;
    oss << "Environment set to " << center_.getEnvironmentName() << ".";
    return oss.str();
}