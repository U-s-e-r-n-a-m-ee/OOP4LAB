#include "Station.h"
#include <ostream>
#include <stdexcept>
#include <algorithm>
#include <iterator>

Station::Station(int maxModules) : maxModules_(maxModules) {
    if (maxModules_ <= 0) throw std::invalid_argument("Max modules must be positive");
}

Station::Station(const Station& other) : maxModules_(other.maxModules_) {
    for (const auto& module : other.modules_) {
        modules_.push_back(module->clone());
    }
}

Station& Station::operator=(const Station& other) {
    if (this != &other) {
        Station tmp(other);
        std::swap(maxModules_, tmp.maxModules_);
        modules_.swap(tmp.modules_);
    }
    return *this;
}

void Station::addModule(std::unique_ptr<Module> module) {
    if (not module) throw std::invalid_argument("Module must not be null");
    if (static_cast<int>(modules_.size()) >= maxModules_) {
        throw std::length_error("Station module limit reached");
    }
    module->setPosition(static_cast<int>(modules_.size()));
    modules_.push_back(std::move(module));
}

void Station::removeById(int id) {
    auto it = std::find_if(modules_.begin(), modules_.end(), [id](const auto& m) {
        return m->getId() == id;
        });
    if (it != modules_.end()) {
        modules_.erase(it);
        updatePositions();
    }
}

Module& Station::findById(int id) {
    for (auto& m : modules_) {
        if (m->getId() == id) return *m;
    }
    throw std::out_of_range("Module not found by id");
}

Module& Station::getByIndex(int index) {
    if (index < 0 or index >= size()) {
        throw std::out_of_range("Module index out of range");
    }
    auto it = modules_.begin();
    std::advance(it, index);
    return **it;
}

void Station::markForRemoval(int id) {
    pendingRemovals_.push_back(id);
}

void Station::processPendingRemovals() {
    for (int id : pendingRemovals_) {
        removeById(id);
    }
    pendingRemovals_.clear();
}

void Station::moveModule(int id, int newIndex) {
    if (newIndex < 0 or newIndex >= size()) {
        throw std::out_of_range("New module position out of range");
    }

    auto it = std::find_if(modules_.begin(), modules_.end(), [id](const auto& m) {
        return m->getId() == id;
        });
    if (it == modules_.end()) {
        throw std::out_of_range("Module not found by id");
    }

    int oldIndex = static_cast<int>(std::distance(modules_.begin(), it));
    if (oldIndex == newIndex) return;

    auto targetIt = modules_.begin();
    std::advance(targetIt, newIndex);

    if (newIndex < oldIndex) {
        modules_.splice(targetIt, modules_, it);
    }
    else {
        auto after = targetIt;
        ++after;
        modules_.splice(after, modules_, it);
    }

    updatePositions();
}

bool Station::hasCapacity() const {
    return static_cast<int>(modules_.size()) < maxModules_;
}

int Station::size() const { return static_cast<int>(modules_.size()); }

void Station::updatePositions() {
    int pos = 0;
    for (auto& m : modules_) {
        m->setPosition(pos++);
    }
}

std::ostream& operator<<(std::ostream& os, const Station& station) {
    os << "Station[" << station.size() << "]: ";
    bool first = true;
    for (const auto& m : station) {
        if (not first) os << ", ";
        os << m;
        first = false;
    }
    return os;
}