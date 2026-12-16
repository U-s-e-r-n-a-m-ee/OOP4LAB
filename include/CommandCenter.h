#pragma once
#include "Module.h"
#include "Station.h"
#include "Environment.h"
#include "Logging.h"
#include <memory>
#include <iostream>

class CommandCenter : public IObserver {
private:
    std::unique_ptr<Station> station_;
    std::unique_ptr<EnvironmentProxy> environment_;
    double resources_;
    std::shared_ptr<ILogger> logger_;

public:
    explicit CommandCenter(int maxModules, double initialResources = 100.0,
        std::shared_ptr<ILogger> logger = nullptr);

    Station& getStation();
    const Station& getStation() const;
    void setEnvironment(std::unique_ptr<Environment> env);
    CommandCenter& operator+=(double amount);
    double getResources() const;
    bool consumeResources(double amount);

    double getConsumptionModifier() const;
    std::string getEnvironmentName() const;

    void transferEnergy(int fromId, int toId);
    void addModule(std::unique_ptr<Module> mod);
    void onModuleEvent(const ModuleEvent& event) override;
    void tick(int tickNum);
    void processRemovals();
};

std::ostream& operator<<(std::ostream& os, const CommandCenter& center);