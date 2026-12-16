#pragma once
#include <string>

class StationFacade;

class Handler {
protected:
    StationFacade* facade_;
    Handler* next_ = nullptr;

    bool passToNext(std::string& cmd) {
        return next_ ? next_->handle(cmd) : false;
    }

public:
    explicit Handler(StationFacade* facade) : facade_(facade) {}
    virtual ~Handler() = default;

    void setNext(Handler* next) { next_ = next; }
    virtual bool handle(std::string& cmd) = 0;
};

class ActivateHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class DeactivateHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class MoveHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class RepairHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class EnergyHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class ResearchHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class BuildHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class StatusHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class TickHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class DamageHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class EnvironmentHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class HelpHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class SetLoggerHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class SetFormatHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};

class ListModulesHandler : public Handler {
public:
    using Handler::Handler;
    bool handle(std::string& cmd) override;
};