#include "coordinate.h"

#include <functional>

Coordinate::Coordinate(int file, int rank) : file(file), rank(rank) {}

std::string Coordinate::getAlgebraic() {
    std::string algebraicCoordinate{""};
    char file = 'a' + this->getFile();
    char rank = '1' + this->getRank();

    return algebraicCoordinate + file + rank;
}

int Coordinate::getFile() const {
    return this->file;
}

int Coordinate::getRank() const {
    return this->rank;
}

Coordinate Coordinate::fromAlgebraic(std::string coord) {
    int file = static_cast<int>(coord[0] - 'a');
    int rank = static_cast<int>(coord[1] - '1');
    return Coordinate{file, rank};
}

bool Coordinate::operator==(Coordinate const& other) const = default;

std::vector<Coordinate> Coordinate::getBetween(Coordinate a, Coordinate b) {
    std::vector<Coordinate> coords;

    // check same file
    if (a.getFile() == b.getFile()) {
        int higher = a.getRank() > b.getRank() ? a.getRank() : b.getRank();
        int lower = a.getRank() < b.getRank() ? a.getRank() : b.getRank();

        for (lower = lower + 1; lower <= higher - 1; lower++) {
            coords.push_back(Coordinate{a.getFile(), lower});
        }
    }

    // check same rank
    else if (a.getRank() == b.getRank()) {
        int higher = a.getFile() > b.getFile() ? a.getFile() : b.getFile();
        int lower = a.getFile() < b.getFile() ? a.getFile() : b.getFile();

        for (lower = lower + 1; lower <= higher - 1; lower++) {
            coords.push_back(Coordinate{a.getFile(), lower});
        }
    }

    // check diagonal direction a1 to h8
    else if (a.getRank() - a.getFile() == b.getRank() - b.getFile()) {
        int higherFile = a.getFile() > b.getFile() ? a.getFile() : b.getFile();
        int file = a.getFile() < b.getFile() ? a.getFile() : b.getFile();
        int rank = a.getRank() < b.getRank() ? a.getRank() : b.getRank();
        file = file + 1;
        rank = rank + 1;
        while(file <= higherFile - 1) {
            coords.push_back(Coordinate{file, rank});
            file++;
            rank++;
        }
    }

    // check diagonal direction a8 to h1
    else if (a.getRank() + a.getFile() == b.getRank() + b.getFile()) {
        int higherFile = a.getFile() > b.getFile() ? a.getFile() : b.getFile();
        int file = a.getFile() < b.getFile() ? a.getFile() : b.getFile();
        int rank = a.getRank() > b.getRank() ? a.getRank() : b.getRank();
        file = file + 1;
        rank = rank - 1;
        while(file <= higherFile - 1) {
            coords.push_back(Coordinate{file, rank});
            file++;
            rank--;
        }
    }

    return coords;
}

std::optional<Coordinate> Coordinate::getNorth() {
    if (rank == 7)
        return std::nullopt;

    return Coordinate{file, rank + 1};
}

std::optional<Coordinate> Coordinate::getNorthEast() {
    if (rank == 7 || file == 7)
        return std::nullopt;

    return Coordinate{file + 1, rank + 1};
}

std::optional<Coordinate> Coordinate::getEast() {
    if (file == 7)
        return std::nullopt;

    return Coordinate{file + 1, rank};
}

std::optional<Coordinate> Coordinate::getSouthEast() {
    if (rank == 0 || file == 7)
        return std::nullopt;

    return Coordinate{file + 1, rank - 1};
}

std::optional<Coordinate> Coordinate::getSouth() {
    if (rank == 0)
        return std::nullopt;

    return Coordinate{file, rank - 1};
}

std::optional<Coordinate> Coordinate::getSouthWest() {
    if (rank == 0 || file == 0)
        return std::nullopt;

    return Coordinate{file - 1, rank - 1};
}

std::optional<Coordinate> Coordinate::getWest() {
    if (file == 0)
        return std::nullopt;

    return Coordinate{file - 1, rank};
}

std::optional<Coordinate> Coordinate::getNorthWest() {
    if (rank == 7 || file == 0)
        return std::nullopt;

    return Coordinate{file - 1, rank + 1};
}

char Coordinate::getFileChar() const {
    return 'a' + (char) file;
}

char Coordinate::getRankChar() const {
    return '1' + static_cast<char>(rank);
}