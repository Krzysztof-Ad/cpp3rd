#ifndef TRAINS_H
#define TRAINS_H 1

#include <cstddef>
#include <ostream>

// WagonType – typ wyliczeniowy opisujący rodzaj wagonu;
enum class WagonType { FIRST_CLASS, SECOND_CLASS, SLEEPER, DINING };

inline std::ostream &operator<<(std::ostream &os, WagonType const &wagon_type) {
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

// WagonSeries – klasa reprezentująca serię wagonów, czyli ich typ i liczbę
// miejsc;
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

    constexpr bool operator==(WagonSeries const &) const = default;
};

inline std::ostream &operator<<(std::ostream &os,
                                WagonSeries const &wagon_series) {
    os << "[" << wagon_series.type() << ", miejsca: " << wagon_series.seats()
       << "]";
    return os;
}

inline constexpr WagonSeries STANDARD_FIRST_CLASS{WagonType::FIRST_CLASS};
inline constexpr WagonSeries STANDARD_SECOND_CLASS{WagonType::SECOND_CLASS};
inline constexpr WagonSeries STANDARD_SLEEPER{WagonType::SLEEPER};
inline constexpr WagonSeries STANDARD_DINING{WagonType::DINING};

// Wagon – klasa reprezentująca pojedynczy wagon o unikalnym numerze;
class Wagon {
private:
    using unique_id_t = size_t;

    static unique_id_t last_id;

    unique_id_t id;
    WagonSeries wagon_series;

public:
    Wagon() : id(0), wagon_series(WagonType::SLEEPER) {}

    Wagon(WagonSeries series) : id(++last_id), wagon_series(series) {}

    Wagon(Wagon const &other) = default;

    Wagon(Wagon &&other) noexcept
        : id(other.id), wagon_series(other.wagon_series) {
        other = Wagon();
    }

    Wagon &operator=(Wagon const &other) = default;
};

// Locomotive – klasa reprezentująca lokomotywę;
class Locomotive {};

// Train – klasa reprezentująca skład pociągu, czyli lokomotywę z
// doczepionymi wagonami;
class Train {};

// Depot – klasa reprezentująca zajezdnię;
class Depot {};

// Dispatcher – klasa reprezentująca dyżurnego ruchu, który zestawia składy
// z taboru zajezdni.
class Dispatcher {};

#endif