#ifndef TRAINS_H
#define TRAINS_H 1

#include <cstddef>
#include <ostream>

// WagonType – typ wyliczeniowy opisujący rodzaj wagonu;
enum class WagonType { FIRST_CLASS, SECOND_CLASS, SLEEPER, DINING };

inline std::ostream &operator<<(std::ostream &os, WagonType const &wagon_type) {
    switch (wagon_type) {
    case WagonType::FIRST_CLASS:
        os << "1 klasa";
        break;
    case WagonType::SECOND_CLASS:
        os << "2 klasa";
        break;
    case WagonType::SLEEPER:
        os << "sypialny";
        break;
    case WagonType::DINING:
        os << "restauracyjny";
        break;
    }
    return os;
}

// WagonSeries – klasa reprezentująca serię wagonów, czyli ich typ i liczbę
// miejsc;
class WagonSeries {
private:
    WagonType wagon_type;
    size_t available_seats;

public:
    static constexpr size_t STANDARD_FIRST_CLASS_SIZE = 54;
    static constexpr size_t STANDARD_SECOND_CLASS_SIZE = 80;
    static constexpr size_t STANDARD_SLEEPER_SIZE = 30;
    static constexpr size_t STANDARD_DINING_SIZE = 32;

private:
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
    }

public:
    WagonType type() const { return wagon_type; }

    size_t seats() const { return available_seats; }

    bool operator==(WagonSeries const &other) const {
        return wagon_type == other.wagon_type and
               available_seats == other.available_seats;
    }

    bool operator!=(WagonSeries const &other) const {
        return not((*this) == other);
    }

    constexpr WagonSeries(WagonType type, size_t seats)
        : wagon_type(type), available_seats(seats) {}

    constexpr WagonSeries(WagonType type)
        : wagon_type(type), available_seats(standard_wagon_size(type)) {}
};

inline std::ostream &operator<<(std::ostream &os,
                                WagonSeries const &wagon_series) {
    os << "[" << wagon_series.type() << ", miejsca: " << wagon_series.seats()
       << "]";
    return os;
}

static inline constexpr WagonSeries STANDARD_FIRST_CLASS{
    WagonType::FIRST_CLASS, WagonSeries::STANDARD_FIRST_CLASS_SIZE};
static inline constexpr WagonSeries STANDARD_SECOND_CLASS{
    WagonType::SECOND_CLASS, WagonSeries::STANDARD_SECOND_CLASS_SIZE};
static inline constexpr WagonSeries STANDARD_SLEEPER{
    WagonType::SLEEPER, WagonSeries::STANDARD_SLEEPER_SIZE};
static inline constexpr WagonSeries STANDARD_DINING{
    WagonType::DINING, WagonSeries::STANDARD_DINING_SIZE};

// Wagon – klasa reprezentująca pojedynczy wagon o unikalnym numerze;
class Wagon {};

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