#include <iostream>
#include <vector>
#include <random>
#include <format>
#include <print>
#include <chrono>
#include <cmath>
#include <thread>

constexpr int windowWidth = 100;
constexpr int windowLength = 100;

class Vector2{
    public:
        double x_;
        double y_;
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

Vector2 randPositionVector(int width, int length);

constexpr double _vx = 150, _vy = 90; // Velocity for (x,y) axis

class Person {
    Vector2 position;
    double moveDir = rand() / static_cast<double>(RAND_MAX) * 2.0 * std::numbers::pi;
    bool isInfected;


    void onColide() {

    }

public:
    Person(Vector2 position, bool isInfected) : position(position), isInfected(isInfected) {}
    Person(Person&& p) : position(std::move(p.position)), isInfected(std::move(p.isInfected)) {}


    Vector2 getPosition() const { return position; }
    bool getIsInfected() const { return isInfected; }
    void setPosition(Vector2 position) { this->position = position; }
    
    void move(double dt) {
        position.x_ += std::cos(moveDir) * _vx * dt;
        position.y_ += std::sin(moveDir) * _vy * dt;
    }
    
};

std::vector<Person> peopleVec;

void update(double dt);
void update_I(double dt);

constexpr unsigned int numberOfPeople = 100;

bool isSomeoneHealthy = true;


int main() {
    srand(time(0));


    isSomeoneHealthy = true;
    for (int i = 0; i < numberOfPeople / 2; ++i) {
        peopleVec.emplace_back(randPositionVector(windowWidth, windowLength), false);
    }

    for (int i = 0; i < numberOfPeople / 2; ++i) {
        peopleVec.emplace_back(randPositionVector(windowWidth, windowLength), true);
    }

    // for (std::size_t i = 0; i < peopleVec.size(); ++i) {
    //     std::println("Person{} = {}, {}", i, peopleVec[i].getPosition(), peopleVec[i].getIsInfected());
    // }

    int i = 0;
    auto lastFrameTime = std::chrono::steady_clock::now(); 
    while((isSomeoneHealthy == true )&& i < 10) {
        auto curentFrameTime{std::chrono::steady_clock::now()};
        auto deltaTime = std::chrono::duration<double>(curentFrameTime - lastFrameTime).count();
        update_I(deltaTime);
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
        std::println("{}", deltaTime);
        std::println("Person0 position = {}", peopleVec[0].getPosition());

        lastFrameTime = curentFrameTime;
        ++i;        
    }
    

    return 0;
}

Vector2 randPositionVector(int width, int length) {
    return Vector2(rand() % width + 1, rand() % length + 1);
}

void update(double dt) {
    for(auto it = peopleVec.begin(); it != peopleVec.end(); ++it){
        it->move(dt);
    }
}

void update_I(double dt) {
    peopleVec[0].move(dt);
}