#include <iostream>
#include <vector>
#include <random>
#include <format>
#include <print>

constexpr unsigned int numberOfPeople = 100;
constexpr int windowWidth = 100;
constexpr int windowLength = 100;

struct Vector2{
    int x_;
    int y_;
};

template <>
struct std::formatter<Vector2> {
    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }

    auto format(const Vector2& p, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "({}, {})", p.x_, p.y_);
    }
};

class Person {
    Vector2 position;
    bool isInfected;


public:
    Person(Vector2 position, bool isInfected) : position(position), isInfected(isInfected) {}
    Person(Person&& p) : position(std::move(p.position)), isInfected(std::move(p.isInfected)) {}


    Vector2 getPosition() const { return position; }
    void move() { 

    }
};

Vector2 randPositionVector(int width, int length) {
    return Vector2(rand() % width + 1, rand() % length + 1);
}

int main() {
    srand(time(0));
    std::vector<Person> peopleVec;
    
    
    for (int i = 0; i < numberOfPeople / 2; ++i) {
        peopleVec.emplace_back(randPositionVector(windowWidth, windowLength), false);
    }
    for (int i = 0; i < numberOfPeople / 2; ++i) {
        peopleVec.emplace_back(randPositionVector(windowWidth, windowLength), true);
    }
    
    for (std::size_t i = 0; i < peopleVec.size(); ++i) {
        std::println("Person{} = {}", i, peopleVec[i].getPosition());
    }

    // while(true) {}
    

    return 0;
}