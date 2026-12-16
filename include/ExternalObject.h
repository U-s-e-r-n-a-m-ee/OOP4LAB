#pragma once
#include <string>

class CommandCenter;
class Station;

class ExternalObject {
protected:
    std::string type_;
    int strength_;
public:
    ExternalObject(std::string type, int strength) : type_(std::move(type)), strength_(strength) {}
    virtual ~ExternalObject() = default;
    virtual void interact(CommandCenter& center, Station& station) = 0;
};

class SolarStorm : public ExternalObject {
public:
    SolarStorm(int strength);
    void interact(CommandCenter& center, Station& station) override;
};

class MeteorShower : public ExternalObject {
public:
    MeteorShower(int strength);
    void interact(CommandCenter& center, Station& station) override;
};

class CargoContainer : public ExternalObject {
public:
    CargoContainer(int strength);
    void interact(CommandCenter& center, Station& station) override;
};

class SpaceAnomaly : public ExternalObject {
public:
    SpaceAnomaly(int strength);
    void interact(CommandCenter& center, Station& station) override;
};