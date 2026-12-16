#include "ExternalObject.h"
#include "CommandCenter.h"
#include "Environment.h"
#include <iostream>

SolarStorm::SolarStorm(int strength) : ExternalObject("SolarStorm", strength) {}

void SolarStorm::interact(CommandCenter& center, Station& station) {
    ResidentialStrategy res;
    EnergyStrategy eng;
    ResearchStrategy sci;
    for (auto& mod : station) {
        if (mod.getCategory() == "Residential") res.apply(mod, strength_);
        else if (mod.getCategory() == "Energy") eng.apply(mod, strength_);
        else if (mod.getCategory() == "Research") sci.apply(mod, strength_);
    }
    center.processRemovals();
    std::cout << "SolarStorm damaged modules.\n";
}

MeteorShower::MeteorShower(int strength) : ExternalObject("MeteorShower", strength) {}

void MeteorShower::interact(CommandCenter& center, Station& station) {
    for (auto& mod : station) {
        mod.damage(strength_);
    }
    std::cout << "MeteorShower caused physical damage.\n";
    center.processRemovals();
}

CargoContainer::CargoContainer(int strength) : ExternalObject("CargoContainer", strength) {}

void CargoContainer::interact(CommandCenter& center, Station& station) {
    (void)station;
    center += strength_;
    std::cout << "CargoContainer delivered resources.\n";
}

SpaceAnomaly::SpaceAnomaly(int strength) : ExternalObject("SpaceAnomaly", strength) {}

void SpaceAnomaly::interact(CommandCenter& center, Station& station) {
    if (station.size() == 0) return;
    int targetIdx = strength_ % station.size();
    int i = 0;
    for (auto& mod : station) {
        if (i == targetIdx) {
            mod.repair(strength_ * 2);
            std::cout << "SpaceAnomaly repaired module " << mod.getId() << ".\n";
            break;
        }
        ++i;
    }
}