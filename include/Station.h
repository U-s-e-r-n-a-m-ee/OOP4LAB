#pragma once
#include "Module.h"
#include <iosfwd>
#include <list>
#include <memory>
#include <vector>

class Station {
public:
    explicit Station(int maxModules);
    Station(const Station& other);
    Station& operator=(const Station& other);
    ~Station() = default;

    void addModule(std::unique_ptr<Module> module);
    void removeById(int id);
    Module& findById(int id);
    Module& getByIndex(int index);
    void markForRemoval(int id);
    void processPendingRemovals();
    void moveModule(int id, int newIndex);
    bool hasCapacity() const;
    int size() const;

    class Iterator {
    public:
        using inner_iterator = std::list<std::unique_ptr<Module>>::iterator;
        using iterator_category = std::forward_iterator_tag;
        using value_type = Module;
        using pointer = Module*;
        using reference = Module&;

        Iterator(inner_iterator it) : it_(it) {}
        reference operator*() const { return **it_; }
        pointer operator->() const { return it_->get(); }
        Iterator& operator++() { ++it_; return *this; }
        bool operator==(const Iterator& other) const { return it_ == other.it_; }
        bool operator!=(const Iterator& other) const { return it_ != other.it_; }

    private:
        inner_iterator it_;
    };

    class ConstIterator {
    public:
        using inner_iterator = std::list<std::unique_ptr<Module>>::const_iterator;
        using iterator_category = std::forward_iterator_tag;
        using value_type = Module;
        using pointer = const Module*;
        using reference = const Module&;

        ConstIterator(inner_iterator it) : it_(it) {}
        reference operator*() const { return **it_; }
        pointer operator->() const { return it_->get(); }
        ConstIterator& operator++() { ++it_; return *this; }
        bool operator==(const ConstIterator& other) const { return it_ == other.it_; }
        bool operator!=(const ConstIterator& other) const { return it_ != other.it_; }

    private:
        inner_iterator it_;
    };

    Iterator begin() { return Iterator(modules_.begin()); }
    Iterator end() { return Iterator(modules_.end()); }
    ConstIterator begin() const { return ConstIterator(modules_.cbegin()); }
    ConstIterator end()   const { return ConstIterator(modules_.cend()); }

private:
    int maxModules_;
    std::list<std::unique_ptr<Module>> modules_;
    std::vector<int> pendingRemovals_;
    void updatePositions();
};

std::ostream& operator<<(std::ostream& os, const Station& station);