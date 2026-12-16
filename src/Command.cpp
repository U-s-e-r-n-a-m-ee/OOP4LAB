#include "Command.h"
#include "StationFacade.h"
#include "Logging.h"
#include <iostream>
#include <exception>

namespace {
    template <typename Fn>
    void runCommand(Fn&& fn) {
        try {
            std::cout << fn() << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

void ActivateModuleCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.activateModule(target_); });
}

void DeactivateModuleCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.deactivateModule(target_); });
}

void MoveModuleCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.moveModule(target_, newIndex_); });
}

void RepairModuleCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.repairModule(target_); });
}

void DistributeEnergyCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.distributeEnergy(target_, amount_); });
}

void StartResearchCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.startResearch(target_); });
}

void BuildModuleCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.buildModule(type_, name_); });
}

void StatusCommand::execute(StationFacade& facade) {
    runCommand([&] {
        return target_ < 0 ? facade.getStatus() : facade.getStatus(target_);
        });
}

void TickCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.tick(tickNum_); });
}

void DamageCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.damageModule(target_, amount_); });
}

void EnvironmentCommand::execute(StationFacade& facade) {
    runCommand([&] { return facade.setEnvironment(name_); });
}

void SetLoggerCommand::execute(StationFacade& facade) {
    try {
        LoggingProxy* proxy = facade.getLogger();
        if (not proxy) {
            std::cerr << "Error: logging not configured\n";
            return;
        }
        proxy->setLoggerFromString(type_, arg_);
        std::cerr << "Logger: " << type_;
        if (not arg_.empty()) std::cerr << " -> " << arg_;
        std::cerr << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

void SetFormatCommand::execute(StationFacade& facade) {
    try {
        LoggingProxy* proxy = facade.getLogger();
        if (not proxy) {
            std::cerr << "Error: logging not configured\n";
            return;
        }
        proxy->setFormatterFromString(type_);
        std::cerr << "Format: " << type_ << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

void ListModulesCommand::execute(StationFacade& facade) {
    try {
        facade.listModules();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}