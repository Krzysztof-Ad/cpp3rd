#ifndef TRAINS_H
#define TRAINS_H 1

#include <compare>
#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <list>
#include <ostream>
#include <string>
#include <string_view>
#include <utility>

// WagonType - enum type describing wagon type
enum class WagonType { FIRST_CLASS, SECOND_CLASS, SLEEPER, DINING };

inline std::ostream &operator<<(std::ostream &os, const WagonType &wagon_type) {
    switch (wagon_type) {
    case WagonType::FIRST_CLASS:
        return os << "1 klasa";
    case WagonType::SECOND_CLASS:
        return os << "2 klasa";
    case WagonType::SLEEPER:
        return os << "sypialny";
    case WagonType::DINING:
        return os << "restauracyjny";
    }
    return os;
}

// WagonSeries - class representing wagon series,
// their type and available seats
class WagonSeries {
private:
    WagonType wagon_type;
    size_t available_seats;

    static constexpr size_t STANDARD_FIRST_CLASS_SIZE = 54;
    static constexpr size_t STANDARD_SECOND_CLASS_SIZE = 80;
    static constexpr size_t STANDARD_SLEEPER_SIZE = 30;
    static constexpr size_t STANDARD_DINING_SIZE = 32;

    static constexpr size_t standard_wagon_size(WagonType wagon_type) {
        switch (wagon_type) {
        case WagonType::FIRST_CLASS:
            return STANDARD_FIRST_CLASS_SIZE;
        case WagonType::SECOND_CLASS:
            return STANDARD_SECOND_CLASS_SIZE;
        case WagonType::SLEEPER:
            return STANDARD_SLEEPER_SIZE;
        case WagonType::DINING:
            return STANDARD_DINING_SIZE;
        }
        return 0;
    }

public:
    explicit constexpr WagonSeries(WagonType type, size_t seats)
        : wagon_type(type), available_seats(seats) {}

    constexpr WagonSeries(WagonType type)
        : wagon_type(type), available_seats(standard_wagon_size(type)) {}

    constexpr WagonType type() const { return wagon_type; }

    constexpr size_t seats() const { return available_seats; }

    constexpr bool operator==(const WagonSeries &) const = default;
};

inline std::ostream &operator<<(std::ostream &os,
                                const WagonSeries &wagon_series) {
    return os << "[" << wagon_series.type()
              << ", miejsca: " << wagon_series.seats() << "]";
}

inline constexpr WagonSeries STANDARD_FIRST_CLASS{WagonType::FIRST_CLASS};
inline constexpr WagonSeries STANDARD_SECOND_CLASS{WagonType::SECOND_CLASS};
inline constexpr WagonSeries STANDARD_SLEEPER{WagonType::SLEEPER};
inline constexpr WagonSeries STANDARD_DINING{WagonType::DINING};

// Wagon - class representing single wagon with unique id
class Wagon {
public:
    using unique_id_t = size_t;

private:
    constinit inline static unique_id_t last_id = 0;
    constinit inline static unique_id_t wagons_in_use = 0;

    unique_id_t id;
    WagonSeries wagon_series;

    void swap(Wagon &other) noexcept {
        std::swap(id, other.id);
        std::swap(wagon_series, other.wagon_series);
    }

public:
    Wagon() : id(0), wagon_series(WagonType::SLEEPER) {}

    ~Wagon() {
        if (*this) {
            wagons_in_use--;
        }
    }

    explicit Wagon(const WagonSeries &series)
        : id(++last_id), wagon_series(series) {
        wagons_in_use++;
    }

    Wagon(const Wagon &other)
        : id(other ? ++last_id : 0), wagon_series(other.wagon_series) {
        if (*this) {
            wagons_in_use++;
        }
    }

    Wagon(Wagon &&other) noexcept : Wagon() { swap(other); }

    Wagon &operator=(const Wagon &other) {
        // Copying into an empty wagon creates a new wagon with a new ID;
        // Copying into an existing wagon preserves its ID
        if (not other or not *this) {
            Wagon wagon(other);
            swap(wagon);
        }
        else {
            wagon_series = other.wagon_series;
        }

        return *this;
    }

    Wagon &operator=(Wagon &&other) noexcept {
        if (this == &other) {
            return *this;
        }

        // Temporary wagon takes ownership of the old wagon ensuring
        // its destruction correctly updates number of wagons in service
        Wagon empty_wagon;
        swap(empty_wagon);
        swap(other);

        return *this;
    }

    unique_id_t number() const { return id; }

    WagonSeries series() const { return wagon_series; }

    operator WagonSeries() const { return series(); }

    explicit operator bool() const { return id != 0; }

    auto operator<=>(const Wagon &other) const { return id <=> other.id; }

    bool operator==(const Wagon &other) const { return id == other.id; }

    static inline size_t in_service() { return wagons_in_use; }

    static inline size_t ever_built() { return last_id; }
};

inline std::ostream &operator<<(std::ostream &os, const Wagon &wagon) {
    if (not wagon) {
        return os << "Wagon pusty";
    }
    return os << "Wagon nr " << wagon.number() << ' ' << wagon.series();
}

// Locomotive - class representing a locomotive
class Locomotive {
private:
    std::string name;
    size_t capacity;

    void swap(Locomotive &other) noexcept {
        std::swap(name, other.name);
        std::swap(capacity, other.capacity);
    }

public:
    Locomotive() : name(), capacity() {}

    explicit Locomotive(std::string designation, const size_t max_wagons)
        : name(std::move(designation)), capacity(max_wagons) {
        if (name.empty()) {
            name = "?";
        }
    }

    Locomotive(Locomotive &&other) noexcept : Locomotive() { swap(other); }

    Locomotive &operator=(Locomotive &&other) noexcept {
        if (this == &other) {
            return *this;
        }

        Locomotive empty_locomotive;
        swap(empty_locomotive);
        swap(other);

        return *this;
    }

    std::string_view designation() const { return name; }

    size_t max_wagons() const { return capacity; }

    explicit operator bool() const { return not name.empty(); }
};

inline std::ostream &operator<<(std::ostream &os,
                                const Locomotive &locomotive) {
    if (not locomotive) {
        return os << "brak lokomotywy";
    }
    return os << locomotive.designation()
              << " (uciąg: " << locomotive.max_wagons() << ")";
}

// Train - class representing train - a locomotive with
// attached wagons
class Train {
private:
    Locomotive head;
    std::list<Wagon> wagons;

    size_t total_seats = 0;

    void swap(Train &other) noexcept {
        std::swap(head, other.head);
        std::swap(wagons, other.wagons);
        std::swap(total_seats, other.total_seats);
    }

public:
    Train() = default;

    explicit Train(Locomotive &&new_head,
                   std::initializer_list<Wagon> wagon_list = {})
        : head(std::move(new_head)) {

        // Initializer list elements are const so wagons must be copied;
        // Empty wagons and wagons exceeding capacity are skipped
        for (const auto &wagon : wagon_list) {
            (*this) += wagon;
        }
    }

    Train(Train &&other) noexcept : Train() { swap(other); }

    Train &operator=(Train &&other) noexcept {
        if (this == &other) {
            return *this;
        }

        Train empty_train;
        swap(empty_train);
        swap(other);

        return *this;
    }

    Train &operator+=(const Wagon &wagon) {
        if (wagon and size() < capacity()) {
            const size_t wagon_seats = wagon.series().seats();
            wagons.emplace_back(wagon);
            total_seats += wagon_seats;
        }
        return *this;
    }

    Train &operator+=(Wagon &&wagon) {
        if (wagon and size() < capacity()) {
            const size_t wagon_seats = wagon.series().seats();
            wagons.emplace_back(std::move(wagon));
            total_seats += wagon_seats;
        }
        return *this;
    }

    const Wagon &operator[](size_t index) const {
        auto it = wagons.begin();
        std::advance(it, index);

        return *it;
    }

    size_t size() const { return wagons.size(); }

    size_t capacity() const { return head.max_wagons(); }

    size_t seats() const { return total_seats; }

    const Locomotive &locomotive() const { return head; }

    explicit operator bool() const { return static_cast<bool>(head); }

    friend inline std::ostream &operator<<(std::ostream &os,
                                           const Train &train) {
        os << "Skład: " << train.locomotive();
        for (auto &wagon : train.wagons) {
            os << '\n' << '\t' << wagon;
        }
        return os;
    }
};

// Depot - class representing a depot
class Depot {
private:
    std::list<Wagon> wagon_list;
    std::list<Locomotive> locomotive_list;
public:
    Depot() = default;

    Depot(const Depot &other) = delete;
    Depot &operator=(const Depot &other) = delete;

    size_t wagons() const { return wagon_list.size(); }
    size_t locomotives() const { return locomotive_list.size(); }

    size_t wagons(WagonSeries series) const {
        size_t series_count = 0;
        for (const auto &wagon : wagon_list) {
            if (wagon.series() == series) { series_count++; }
        }
        return series_count;
    }

    Depot &operator+=(Wagon &&wagon) {
        if (wagon) {
            wagon_list.emplace_back(std::move(wagon));
        }
        return *this;
    }

    Depot &operator+=(Locomotive &&locomotive) {
        if (locomotive) {
            locomotive_list.emplace_back(std::move(locomotive));
        }
        return *this;
    }

    Locomotive release_locomotive() {
        if (locomotive_list.empty()) {
            return Locomotive{};
        }

        Locomotive locomotive = std::move(locomotive_list.front());
        locomotive_list.pop_front();

        return locomotive;
    }

    Wagon release_wagon(WagonSeries series) {
        auto it = wagon_list.begin();
        // Release the earliest matching wagon while preserving the order
        // of all remaining wagons
        while (it != wagon_list.end()) {
            if (it->series() == series) {
                Wagon wagon = std::move(*it);
                wagon_list.erase(it);
                return wagon;
            }
            ++it;
        }

        return Wagon{};
    }
};

// Returns the shared depot initialized on the first use
inline Depot &main_depot() {
    static Depot depot;
    static bool initialized = false;

    if (!initialized) {
        depot += Locomotive("EU07-001", 8);
        depot += Locomotive("EP09-020", 12);

        depot += Wagon(STANDARD_FIRST_CLASS);

        depot += Wagon(STANDARD_SECOND_CLASS);
        depot += Wagon(STANDARD_SECOND_CLASS);
        depot += Wagon(STANDARD_SECOND_CLASS);
        depot += Wagon(STANDARD_SECOND_CLASS);

        depot += Wagon(STANDARD_SLEEPER);
        depot += Wagon(STANDARD_SLEEPER);

        depot += Wagon(STANDARD_DINING);

        initialized = true;
    }

    return depot;
}

// Dispatcher - class representing a dispatcher, who
// assembles trains from a depot
class Dispatcher {
private:
    Depot &depot = main_depot();
public:
    Dispatcher() = default;

    explicit Dispatcher(Depot &depot) : depot(depot) {}

    Dispatcher(const Dispatcher &other) = default;
    Dispatcher &operator=(const Dispatcher &other) = delete;

    const Depot &yard() const {
        return depot;
    }

    Train assemble(const WagonSeries series, const size_t num_wagons) const {
        Locomotive locomotive = depot.release_locomotive();
        if (not locomotive) {
            return Train{};
        }

        auto train = Train(std::move(locomotive));

        while (train.size() < num_wagons && train.size() < train.capacity()) {
            Wagon wagon = depot.release_wagon(series);

            if (not wagon) {
                break;
            }

            train += std::move(wagon);
        }

        return train;
    }
};

#endif