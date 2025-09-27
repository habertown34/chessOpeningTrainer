#ifndef COORDINATE_H
#define COORDINATE_H

#include <cstddef>
#include <string>
#include <vector>
#include <optional>

class Coordinate
{
public:
    Coordinate(int file, int rank);
    std::string getAlgebraic();
    int getFile() const;
    int getRank() const;
    static Coordinate fromAlgebraic(std::string coord);
    bool operator==(Coordinate const& other) const;
    static std::vector<Coordinate> getBetween(Coordinate a, Coordinate b);
    std::optional<Coordinate> getNorth();
    std::optional<Coordinate> getNorthEast();
    std::optional<Coordinate> getEast();
    std::optional<Coordinate> getSouthEast();
    std::optional<Coordinate> getSouth();
    std::optional<Coordinate> getSouthWest();
    std::optional<Coordinate> getWest();
    std::optional<Coordinate> getNorthWest();
    char getFileChar() const;
    char getRankChar() const;

private:
    int file;
    int rank;
};

namespace std {
    template<>
    struct hash<Coordinate> {
        std::size_t operator()(const Coordinate& coord) const noexcept {
            return static_cast<std::size_t>(coord.getRank() << 3 | coord.getFile());
        }
    };
}

#endif // COORDINATE_H
