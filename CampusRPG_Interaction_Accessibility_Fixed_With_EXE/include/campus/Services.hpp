#pragma once

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <optional>
#include <queue>
#include <string>
#include <thread>
#include <vector>

namespace campus {

class AutoSaveService {
public:
    explicit AutoSaveService(std::chrono::seconds interval = std::chrono::seconds(20));
    ~AutoSaveService();

    AutoSaveService(const AutoSaveService&) = delete;
    AutoSaveService& operator=(const AutoSaveService&) = delete;

    void start();
    void stop();
    bool consumeSaveRequest();
    int secondsUntilNextSave() const noexcept;

private:
    void run();

    std::chrono::seconds interval_;
    std::thread worker_;
    std::atomic<bool> running_{false};
    std::atomic<bool> saveRequested_{false};
    std::atomic<std::int64_t> nextSaveUnix_{0};
    std::mutex mutex_;
    std::condition_variable cv_;
};

class TimedEventService {
public:
    TimedEventService();
    ~TimedEventService();

    TimedEventService(const TimedEventService&) = delete;
    TimedEventService& operator=(const TimedEventService&) = delete;

    void start();
    void stop();
    std::optional<std::string> tryPopEvent();

private:
    struct ScheduledEvent {
        std::chrono::steady_clock::time_point due;
        std::string name;
        std::uint64_t serial{0};
    };
    struct EventCompare {
        bool operator()(const ScheduledEvent& a, const ScheduledEvent& b) const {
            if (a.due == b.due) return a.serial > b.serial;
            return a.due > b.due;
        }
    };

    void run();
    void scheduleNextLocked();

    std::thread worker_;
    std::atomic<bool> running_{false};
    std::mutex mutex_;
    std::condition_variable cv_;
    std::priority_queue<ScheduledEvent, std::vector<ScheduledEvent>, EventCompare> schedule_;
    std::queue<std::string> ready_;
    std::uint64_t serial_{0};
    std::size_t eventIndex_{0};
};

} // namespace campus
