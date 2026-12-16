#pragma once
#include "Station.h"
#include <string>
#include <memory>

class IInteractionStrategy {
public:
    virtual ~IInteractionStrategy() = default;
    virtual void apply(Module& module, int power) const = 0;
};

class ResidentialStrategy : public IInteractionStrategy {
public:
    void apply(Module& module, int power) const override;
};

class EnergyStrategy : public IInteractionStrategy {
public:
    void apply(Module& module, int power) const override;
};

class ResearchStrategy : public IInteractionStrategy {
public:
    void apply(Module& module, int power) const override;
};

class Environment {
public:
    virtual ~Environment() = default;
    virtual std::string getName() const = 0;
    virtual double getConsumptionModifier() const = 0;
    virtual void applyEffect(Module& module, int tick) = 0;
};

class EarthOrbit : public Environment {
public:
    std::string getName() const override { return "EarthOrbit"; }
    double getConsumptionModifier() const override { return 1.0; }
    void applyEffect(Module& module, int tick) override;
};

class DeepSpace : public Environment {
private:
    std::unique_ptr<IInteractionStrategy> resStrategy_;
    std::unique_ptr<IInteractionStrategy> engStrategy_;
    std::unique_ptr<IInteractionStrategy> sciStrategy_;
public:
    DeepSpace();
    std::string getName() const override { return "DeepSpace"; }
    double getConsumptionModifier() const override { return 1.5; }
    void applyEffect(Module& module, int tick) override;
};

class AsteroidField : public Environment {
public:
    std::string getName() const override { return "AsteroidField"; }
    double getConsumptionModifier() const override { return 1.2; }
    void applyEffect(Module& module, int tick) override;
};

class EnvironmentProxy : public Environment {
private:
    std::unique_ptr<Environment> realEnvironment_;
public:
    explicit EnvironmentProxy(std::unique_ptr<Environment> env);
    std::string getName() const override;
    double getConsumptionModifier() const override;
    void applyEffect(Module& module, int tick) override;
    bool canApplyEffect(const Module& module) const;
};