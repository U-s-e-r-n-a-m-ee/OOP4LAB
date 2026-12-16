#include "Environment.h"

void ResidentialStrategy::apply(Module& module, int power) const {
    module.damage(power);
    if (module.getState() != ModuleState::Destroyed) {
        module.setState(ModuleState::Emergency);
    }
}

void EnergyStrategy::apply(Module& module, int power) const {
    module.damage(power * 2);
}

void ResearchStrategy::apply(Module& module, int power) const {
    module.damage(power / 2);
    module.deactivate();
}

void EarthOrbit::applyEffect(Module& module, int tick) {
    (void)module;
    (void)tick;
}

DeepSpace::DeepSpace() {
    resStrategy_ = std::make_unique<ResidentialStrategy>();
    engStrategy_ = std::make_unique<EnergyStrategy>();
    sciStrategy_ = std::make_unique<ResearchStrategy>();
}

void DeepSpace::applyEffect(Module& module, int tick) {
    if (tick % 2 == 0) return;
    if (module.getCategory() == "Residential") resStrategy_->apply(module, 10);
    else if (module.getCategory() == "Energy") engStrategy_->apply(module, 10);
    else if (module.getCategory() == "Research") sciStrategy_->apply(module, 10);
}

void AsteroidField::applyEffect(Module& module, int tick) {
    (void)tick;
    module.damage(5);
}

EnvironmentProxy::EnvironmentProxy(std::unique_ptr<Environment> env)
    : realEnvironment_(std::move(env)) {
    if (!realEnvironment_) throw std::invalid_argument("Environment must not be null");
}

std::string EnvironmentProxy::getName() const { return realEnvironment_->getName(); }
double EnvironmentProxy::getConsumptionModifier() const { return realEnvironment_->getConsumptionModifier(); }

bool EnvironmentProxy::canApplyEffect(const Module& module) const {
    if (realEnvironment_->getName() == "AsteroidField" && module.getCategory() == "Research") {
        return false;
    }
    return true;
}

void EnvironmentProxy::applyEffect(Module& module, int tick) {
    if (canApplyEffect(module)) {
        realEnvironment_->applyEffect(module, tick);
    }
}