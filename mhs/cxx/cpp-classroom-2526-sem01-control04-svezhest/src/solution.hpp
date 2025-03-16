#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <ostream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace control_04 {

template <typename... Args> class Event;

template <typename... Args> class Subscriber;

template <typename... Args> class Observable;

namespace details {
inline size_t &getNextIdStorage() noexcept {
    static size_t next_id = 1;
    return next_id;
}

inline size_t getNextEventId() noexcept { return getNextIdStorage()++; }

inline void resetEventIds() noexcept { getNextIdStorage() = 1; }
} // namespace details

inline void resetIds() noexcept { details::resetEventIds(); }

template <typename... Args> class Event {
  public:
    template <typename... Ts>
    explicit constexpr Event(
        size_t id, const std::array<std::string, sizeof...(Args)> &keys,
        Ts &&...args) noexcept(std::
                                   is_nothrow_constructible_v<
                                       std::tuple<Args...>, Ts &&...>)
        : id_(id), keys_(keys), data_(std::forward<Ts>(args)...) {}

    [[nodiscard]] size_t getId() const noexcept { return id_; }

    template <size_t I>
    [[nodiscard]] constexpr const auto &get() const noexcept {
        return std::get<I>(data_);
    }

    [[nodiscard]] const std::string &getKey(size_t index) const noexcept {
        return keys_[index];
    }

  private:
    size_t id_;
    std::array<std::string, sizeof...(Args)> keys_;
    std::tuple<Args...> data_;
};

template <typename... Args> class Subscriber {
  public:
    virtual ~Subscriber() = default;
    virtual void onNotify(const Event<Args...> &event) noexcept = 0;
};

template <typename Arg0, typename... Args>
class SimpleLogger : public Subscriber<Arg0, Args...> {
  public:
    explicit SimpleLogger(std::ostream &os) noexcept : os_(os) {}

    void onNotify(const Event<Arg0, Args...> &event) noexcept override {
        os_ << event.template get<0>() << '\n';
    }

  private:
    std::ostream &os_;
};

template <typename Arg0, typename... Args>
class IdTaggedLogger : public Subscriber<Arg0, Args...> {
  public:
    explicit IdTaggedLogger(std::ostream &os) noexcept : os_(os) {}

    void onNotify(const Event<Arg0, Args...> &event) noexcept override {
        os_ << event.getId() << "$$$" << event.template get<0>() << '\n';
    }

  private:
    std::ostream &os_;
};

template <typename... Args> class FullLogger : public Subscriber<Args...> {
  public:
    explicit FullLogger(std::ostream &os) noexcept : os_(os) {}

    void onNotify(const Event<Args...> &event) noexcept override {
        printEvent(event, std::index_sequence_for<Args...>{});
    }

  private:
    template <std::size_t... Is>
    void printEvent(const Event<Args...> &event,
                    std::index_sequence<Is...>) noexcept {
        ((os_ << (Is == 0 ? "" : "$$$") << event.template get<Is>()), ...);
        os_ << '\n';
    }

    std::ostream &os_;
};

template <typename... Args> class TskvLogger : public Subscriber<Args...> {
  public:
    explicit TskvLogger(std::ostream &os) noexcept : os_(os) {}

    void onNotify(const Event<Args...> &event) noexcept override {
        printEvent(event, std::index_sequence_for<Args...>{});
    }

  private:
    template <std::size_t... Is>
    void printEvent(const Event<Args...> &event,
                    std::index_sequence<Is...>) noexcept {
        ((os_ << event.getKey(Is) << "=" << event.template get<Is>()
              << (Is + 1 < sizeof...(Args) ? "\t" : "")),
         ...);
        os_ << '\n';
    }

    std::ostream &os_;
};

template <typename... Args> class Observable {
  public:
    using EventType = Event<Args...>;
    using KeysSetType = std::array<std::string, sizeof...(Args)>;

    Observable() = default;

    explicit Observable(KeysSetType keys) : keys_(std::move(keys)) {}

    void addSubscriber(Subscriber<Args...> *subscriber) noexcept {
        subscribers_.push_back(subscriber);
    }

    void removeSubscriber(Subscriber<Args...> *subscriber) noexcept {
        subscribers_.erase(
            std::remove(subscribers_.begin(), subscribers_.end(), subscriber),
            subscribers_.end());
    }

    template <typename... Ts>
    void notify(Ts &&...args) noexcept(
        std::is_nothrow_constructible_v<EventType, size_t, KeysSetType, Ts &&...>) {
        EventType event(details::getNextEventId(), keys_,
                        std::forward<Ts>(args)...);
        for (auto *subscriber : subscribers_) {
            subscriber->onNotify(event);
        }
    }

  private:
    std::vector<Subscriber<Args...> *> subscribers_;
    KeysSetType keys_;
};

} // namespace control_04
