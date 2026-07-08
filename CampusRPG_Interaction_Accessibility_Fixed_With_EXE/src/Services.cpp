#include "campus/Services.hpp"

#include <algorithm>
#include <ctime>

namespace campus {
namespace {
std::int64_t nowUnix() {
    return static_cast<std::int64_t>(std::time(nullptr));
}
}

AutoSaveService::AutoSaveService(std::chrono::seconds interval)
    : interval_(std::max(interval, std::chrono::seconds(5))) {}

AutoSaveService::~AutoSaveService() { stop(); }

void AutoSaveService::start() {
    bool expected = false;
    if (!running_.compare_exchange_strong(expected, true)) return;
    saveRequested_ = false;
    nextSaveUnix_ = nowUnix() + interval_.count();
    worker_ = std::thread(&AutoSaveService::run, this);
}

void AutoSaveService::stop() {
    if (!running_.exchange(false)) return;
    cv_.notify_all();
    if (worker_.joinable()) worker_.join();
}

bool AutoSaveService::consumeSaveRequest() {
    return saveRequested_.exchange(false);
}

int AutoSaveService::secondsUntilNextSave() const noexcept {
    return std::max(0, static_cast<int>(nextSaveUnix_.load() - nowUnix()));
}

void AutoSaveService::run() {
    std::unique_lock<std::mutex> lock(mutex_);
    while (running_) {
        const bool stopped = cv_.wait_for(lock, interval_, [this] { return !running_.load(); });
        if (stopped || !running_) break;
        saveRequested_ = true;
        nextSaveUnix_ = nowUnix() + interval_.count();
    }
}

TimedEventService::TimedEventService() = default;
TimedEventService::~TimedEventService() { stop(); }

void TimedEventService::start() {
    bool expected = false;
    if (!running_.compare_exchange_strong(expected, true)) return;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        while (!schedule_.empty()) schedule_.pop();
        while (!ready_.empty()) ready_.pop();
        serial_ = 0;
        eventIndex_ = 0;
        scheduleNextLocked();
    }
    worker_ = std::thread(&TimedEventService::run, this);
}

void TimedEventService::stop() {
    if (!running_.exchange(false)) return;
    cv_.notify_all();
    if (worker_.joinable()) worker_.join();
}

std::optional<std::string> TimedEventService::tryPopEvent() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (ready_.empty()) return std::nullopt;
    std::string event = std::move(ready_.front());
    ready_.pop();
    return event;
}

void TimedEventService::scheduleNextLocked() {
    static const std::vector<std::string> events{"rain", "club_fair", "pop_quiz", "lost_wallet"};
    static const int delays[]{18, 24, 21, 27};
    const std::size_t index = eventIndex_ % events.size();
    schedule_.push({std::chrono::steady_clock::now() + std::chrono::seconds(delays[index]), events[index], serial_++});
    ++eventIndex_;
}

void TimedEventService::run() {
    std::unique_lock<std::mutex> lock(mutex_);
    while (running_) {
        if (schedule_.empty()) {
            scheduleNextLocked();
            continue;
        }
        const auto due = schedule_.top().due;
        if (cv_.wait_until(lock, due, [this] { return !running_.load(); })) break;
        if (!running_) break;
        const auto now = std::chrono::steady_clock::now();
        while (!schedule_.empty() && schedule_.top().due <= now) {
            ready_.push(schedule_.top().name);
            schedule_.pop();
            scheduleNextLocked();
        }
    }
}

} // namespace campus
