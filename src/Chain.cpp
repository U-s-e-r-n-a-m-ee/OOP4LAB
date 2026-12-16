#include "Chain.h"
#include "StationFacade.h"
#include "Command.h"
#include <sstream>
#include <iostream>
#include <cctype>

namespace {
    std::string trim(const std::string& s) {
        size_t begin = 0;
        while (begin < s.size() && std::isspace(static_cast<unsigned char>(s[begin]))) ++begin;
        size_t end = s.size();
        while (end > begin && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
        return s.substr(begin, end - begin);
    }

    bool hasExtra(std::istringstream& iss) {
        std::string extra;
        return static_cast<bool>(iss >> extra);
    }
}

bool ActivateHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "activate") return passToNext(input);

    int target;
    if (not (iss >> target) or hasExtra(iss)) {
        std::cout << "Error: usage: activate <id|index>\n";
        return true;
    }

    ActivateModuleCommand command(target);
    command.execute(*facade_);
    return true;
}

bool DeactivateHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "deactivate") return passToNext(input);

    int target;
    if (not (iss >> target) or hasExtra(iss)) {
        std::cout << "Error: usage: deactivate <id|index>\n";
        return true;
    }

    DeactivateModuleCommand command(target);
    command.execute(*facade_);
    return true;
}

bool MoveHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "move") return passToNext(input);

    int target, newIndex;
    if (not (iss >> target >> newIndex) or hasExtra(iss)) {
        std::cout << "Error: usage: move <id|index> <new-index>\n";
        return true;
    }

    MoveModuleCommand command(target, newIndex);
    command.execute(*facade_);
    return true;
}

bool RepairHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "repair") return passToNext(input);

    int target;
    if (not (iss >> target) or hasExtra(iss)) {
        std::cout << "Error: usage: repair <id|index>\n";
        return true;
    }

    RepairModuleCommand command(target);
    command.execute(*facade_);
    return true;
}

bool EnergyHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "energy") return passToNext(input);

    int target;
    double amount;
    if (not (iss >> target >> amount) or hasExtra(iss)) {
        std::cout << "Error: usage: energy <id|index> <amount>\n";
        return true;
    }

    DistributeEnergyCommand command(target, amount);
    command.execute(*facade_);
    return true;
}

bool ResearchHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "research") return passToNext(input);

    int target;
    if (not (iss >> target) or hasExtra(iss)) {
        std::cout << "Error: usage: research <id|index>\n";
        return true;
    }

    StartResearchCommand command(target);
    command.execute(*facade_);
    return true;
}

bool BuildHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "build") return passToNext(input);

    std::string type;
    if (not (iss >> type)) {
        std::cout << "Error: usage: build <type> \"name\"\n";
        return true;
    }

    std::string rest;
    std::getline(iss, rest);
    rest = trim(rest);

    if (rest.size() < 3 or rest.front() != '"' or rest.back() != '"') {
        std::cout << "Error: usage: build <type> \"name\"\n";
        return true;
    }

    std::string name = rest.substr(1, rest.size() - 2);
    if (name.empty()) {
        std::cout << "Error: module name must not be empty\n";
        return true;
    }

    BuildModuleCommand command(type, name);
    command.execute(*facade_);
    return true;
}

bool StatusHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "status") return passToNext(input);

    std::string rest;
    std::getline(iss, rest);
    rest = trim(rest);

    int target = -1;
    if (not rest.empty()) {
        std::istringstream arg(rest);
        std::string extra;
        if (not (arg >> target) or (arg >> extra)) {
            std::cout << "Error: usage: status [id|index]\n";
            return true;
        }
    }

    StatusCommand command(target);
    command.execute(*facade_);
    return true;
}

bool TickHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "tick") return passToNext(input);

    std::string rest;
    std::getline(iss, rest);
    rest = trim(rest);

    int n = 1;
    if (not rest.empty()) {
        std::istringstream arg(rest);
        std::string extra;
        if (not (arg >> n) or (arg >> extra)) {
            std::cout << "Error: usage: tick [number]\n";
            return true;
        }
    }

    TickCommand command(n);
    command.execute(*facade_);
    return true;
}

bool DamageHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "damage") return passToNext(input);

    int target, amount;
    if (not (iss >> target >> amount) or hasExtra(iss)) {
        std::cout << "Error: usage: damage <id|index> <amount>\n";
        return true;
    }

    DamageCommand command(target, amount);
    command.execute(*facade_);
    return true;
}

bool EnvironmentHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "env") return passToNext(input);

    std::string name;
    if (not (iss >> name) or hasExtra(iss)) {
        std::cout << "Error: usage: env <earth|deep|asteroid>\n";
        return true;
    }

    EnvironmentCommand command(name);
    command.execute(*facade_);
    return true;
}

bool HelpHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "help") return passToNext(input);

    if (hasExtra(iss)) {
        std::cout << "Error: usage: help\n";
        return true;
    }

    std::cout << "Available commands:\n"
        << "  build <type> \"name\"   build module; types: crew, medical, solar, reactor, biology, physics\n"
        << "  activate <id|index>    activate module\n"
        << "  deactivate <id|index>  deactivate module\n"
        << "  move <id|index> <new-index> move module preserving its ID\n"
        << "  repair <id|index>      repair module for missing durability cost\n"
        << "  energy <id|index> <amount> distribute energy from station reserve\n"
        << "  research <id|index>    start research on active Research module\n"
        << "  status [id|index]      show station or module status\n"
        << "  tick [number]          process environment tick (default 1)\n"
        << "  damage <id|index> <amount> damage module for demo/repair scenario\n"
        << "  env <earth|deep|asteroid> change environment\n"
        << "  set_logger <console|file|null> [filename] switch logger\n"
        << "  set_format <text|json|csv>  switch format\n"
        << "  list_modules               list modules with state\n"
        << "  help                   show this help\n"
        << "  Rule: Repair module can be activated directly; "
        "Emergency must be repaired first; Destroyed cannot be activated.\n"
        << "Resolver: if numeric token is a valid position index, it is treated as index; otherwise as module ID.\n";
    return true;
}

bool SetLoggerHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "set_logger") return passToNext(input);

    std::string type;
    if (not (iss >> type)) {
        std::cout << "Error: usage: set_logger <console|file|null> [filename]\n";
        return true;
    }

    std::string arg;
    if (type == "file") {
        if (not (iss >> arg)) {
            std::cout << "Error: set_logger file requires a filename\n";
            return true;
        }
    }

    std::string extra;
    if (iss >> extra) {
        std::cout << "Error: too many arguments\n";
        return true;
    }

    SetLoggerCommand command(type, arg);
    command.execute(*facade_);
    return true;
}

bool SetFormatHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "set_format") return passToNext(input);

    std::string type;
    if (not (iss >> type)) {
        std::cout << "Error: usage: set_format <text|json|csv>\n";
        return true;
    }

    std::string extra;
    if (iss >> extra) {
        std::cout << "Error: too many arguments\n";
        return true;
    }

    SetFormatCommand command(type);
    command.execute(*facade_);
    return true;
}

bool ListModulesHandler::handle(std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    if (not (iss >> cmd)) return false;
    if (cmd != "list_modules") return passToNext(input);

    if (hasExtra(iss)) {
        std::cout << "Error: usage: list_modules\n";
        return true;
    }

    ListModulesCommand command;
    command.execute(*facade_);
    return true;
}