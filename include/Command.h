#pragma once
#include <string>
#include <utility>

class StationFacade;

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(StationFacade& facade) = 0;
};

class ActivateModuleCommand : public Command {
    int target_;
public:
    explicit ActivateModuleCommand(int target) : target_(target) {}
    void execute(StationFacade& facade) override;
};

class DeactivateModuleCommand : public Command {
    int target_;
public:
    explicit DeactivateModuleCommand(int target) : target_(target) {}
    void execute(StationFacade& facade) override;
};

class MoveModuleCommand : public Command {
    int target_;
    int newIndex_;
public:
    MoveModuleCommand(int target, int newIndex) : target_(target), newIndex_(newIndex) {}
    void execute(StationFacade& facade) override;
};

class RepairModuleCommand : public Command {
    int target_;
public:
    explicit RepairModuleCommand(int target) : target_(target) {}
    void execute(StationFacade& facade) override;
};

class DistributeEnergyCommand : public Command {
    int target_;
    double amount_;
public:
    DistributeEnergyCommand(int target, double amount) : target_(target), amount_(amount) {}
    void execute(StationFacade& facade) override;
};

class StartResearchCommand : public Command {
    int target_;
public:
    explicit StartResearchCommand(int target) : target_(target) {}
    void execute(StationFacade& facade) override;
};

class BuildModuleCommand : public Command {
    std::string type_;
    std::string name_;
public:
    BuildModuleCommand(std::string type, std::string name)
        : type_(std::move(type)), name_(std::move(name)) {
    }
    void execute(StationFacade& facade) override;
};

class StatusCommand : public Command {
    int target_;
public:
    explicit StatusCommand(int target = -1) : target_(target) {}
    void execute(StationFacade& facade) override;
};

class TickCommand : public Command {
    int tickNum_;
public:
    explicit TickCommand(int tickNum) : tickNum_(tickNum) {}
    void execute(StationFacade& facade) override;
};

class DamageCommand : public Command {
    int target_;
    int amount_;
public:
    DamageCommand(int target, int amount) : target_(target), amount_(amount) {}
    void execute(StationFacade& facade) override;
};

class EnvironmentCommand : public Command {
    std::string name_;
public:
    explicit EnvironmentCommand(std::string name) : name_(std::move(name)) {}
    void execute(StationFacade& facade) override;
};

class SetLoggerCommand : public Command {
    std::string type_;
    std::string arg_;
public:
    SetLoggerCommand(std::string type, std::string arg = "")
        : type_(std::move(type)), arg_(std::move(arg)) {
    }
    void execute(StationFacade& facade) override;
};

class SetFormatCommand : public Command {
    std::string type_;
public:
    explicit SetFormatCommand(std::string type) : type_(std::move(type)) {}
    void execute(StationFacade& facade) override;
};

class ListModulesCommand : public Command {
public:
    void execute(StationFacade& facade) override;
};