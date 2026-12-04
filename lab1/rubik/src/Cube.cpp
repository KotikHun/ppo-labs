#include "Cube.h"
#include <cstdlib>
#include <ctime>

using namespace std;

namespace {

constexpr int FACE_COUNT = 6;
constexpr int FACE_SIZE = 3;
constexpr int SCRAMBLE_MOVES = 25;

struct EdgeStrip {
    int face;
    int row;
    int col;
    int dRow;
    int dCol;
};

void readStrip(const Face faces[FACE_COUNT], const EdgeStrip& s, Color out[FACE_SIZE]) {
    for (int i = 0; i < FACE_SIZE; ++i) {
        out[i] = faces[s.face].getCell(s.row + i * s.dRow, s.col + i * s.dCol);
    }
}

void writeStrip(Face faces[FACE_COUNT], const EdgeStrip& s, const Color in[FACE_SIZE]) {
    for (int i = 0; i < FACE_SIZE; ++i) {
        faces[s.face].setCell(s.row + i * s.dRow, s.col + i * s.dCol, in[i]);
    }
}

void copyStrip(Face faces[FACE_COUNT], const EdgeStrip& dst, const EdgeStrip& src) {
    Color buf[FACE_SIZE];
    readStrip(faces, src, buf);
    writeStrip(faces, dst, buf);
}

void cycleFourEdges(Face faces[FACE_COUNT], const EdgeStrip s[4], bool clockwise) {
    Color saved[FACE_SIZE];
    readStrip(faces, s[0], saved);
    if (clockwise) {
        copyStrip(faces, s[0], s[3]);
        copyStrip(faces, s[3], s[2]);
        copyStrip(faces, s[2], s[1]);
        writeStrip(faces, s[1], saved);
        return;
    }
    copyStrip(faces, s[0], s[1]);
    copyStrip(faces, s[1], s[2]);
    copyStrip(faces, s[2], s[3]);
    writeStrip(faces, s[3], saved);
}

// Порядок циклов при повороте по часовой стрелке для граней 0..5 (U, D, L, R, F, B).
constexpr EdgeStrip ADJACENT_STRIPS[FACE_COUNT][4] = {
    { {4, 0, 0, 0, 1}, {2, 0, 0, 0, 1}, {5, 0, 0, 0, 1}, {3, 0, 0, 0, 1} }, // 0: U
    { {4, 2, 0, 0, 1}, {3, 2, 0, 0, 1}, {5, 2, 0, 0, 1}, {2, 2, 0, 0, 1} }, // 1: D
    { {0, 0, 0, 1, 0}, {4, 0, 0, 1, 0}, {1, 0, 0, 1, 0}, {5, 2, 2, -1, 0} }, // 2: L
    { {0, 0, 2, 1, 0}, {5, 2, 0, -1, 0}, {1, 0, 2, 1, 0}, {4, 0, 2, 1, 0} }, // 3: R
    { {0, 2, 0, 0, 1}, {3, 0, 0, 1, 0}, {1, 0, 2, 0, -1}, {2, 2, 2, -1, 0} }, // 4: F
    { {0, 0, 0, 0, 1}, {2, 0, 0, 1, 0}, {1, 2, 0, 0, 1}, {3, 2, 2, -1, 0} }  // 5: B
};

} // namespace

Cube::Cube() {
    faces[0] = Face(Color::White);    // U - верхняя
    faces[1] = Face(Color::Yellow);   // D - нижняя
    faces[2] = Face(Color::Orange);   // L - левая
    faces[3] = Face(Color::Red);      // R - правая
    faces[4] = Face(Color::Green);    // F - передняя
    faces[5] = Face(Color::Blue);     // B - задняя
}

Cube::Cube(const Cube& other) {
    for (int i = 0; i < FACE_COUNT; ++i) {
        faces[i] = other.faces[i];
    }
}

Cube& Cube::operator=(const Cube& other) {
    if (this == &other) {
        return *this;
    }
    for (int i = 0; i < FACE_COUNT; ++i) {
        faces[i] = other.faces[i];
    }
    return *this;
}

Cube::~Cube() {}

Face Cube::getFace(int index) const {
    return faces[index];
}

void Cube::setFace(int index, const Face& face) {
    faces[index] = face;
}

bool Cube::isSolved() const {
    for (int f = 0; f < FACE_COUNT; ++f) {
        if (!faces[f].isUniform()) {
            return false;
        }
    }
    return true;
}

void Cube::randomize() {
    *this = Cube();
    srand(static_cast<unsigned>(time(nullptr)));
    for (int i = 0; i < SCRAMBLE_MOVES; ++i) {
        int faceIndex = rand() % FACE_COUNT;
        bool clockwise = (rand() % 2 == 0);
        rotateFace(faceIndex, clockwise);
    }
}

void Cube::rotateFace(int faceIndex, bool clockwise) {
    if (faceIndex < 0 || faceIndex >= FACE_COUNT) {
        return;
    }
    if (clockwise) {
        faces[faceIndex].rotateClockwise();
    } else {
        faces[faceIndex].rotateCounterClockwise();
    }
    cycleFourEdges(faces, ADJACENT_STRIPS[faceIndex], clockwise);
}

void Cube::loadFromStream(istream& is) {
    for (int f = 0; f < FACE_COUNT; ++f) {
        is >> faces[f];
    }
}

void Cube::saveToStream(ostream& os) const {
    for (int f = 0; f < FACE_COUNT; ++f) {
        os << faces[f];
    }
}

bool Cube::operator==(const Cube& other) const {
    for (int f = 0; f < FACE_COUNT; ++f) {
        if (faces[f] != other.faces[f]) {
            return false;
        }
    }
    return true;
}

bool Cube::operator!=(const Cube& other) const {
    return !(*this == other);
}

ostream& operator<<(ostream& os, const Cube& c) {
    for (int f = 0; f < FACE_COUNT; ++f) {
        os << c.faces[f] << endl;
    }
    return os;
}

istream& operator>>(istream& is, Cube& c) {
    for (int f = 0; f < FACE_COUNT; ++f) {
        is >> c.faces[f];
    }
    return is;
}
